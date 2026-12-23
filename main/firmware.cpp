#include <algorithm>
#include <cstring>
#include "app.h"
#include "esp_app_desc.h"
#include "esp_crt_bundle.h"
#include "esp_heap_caps.h"
#include "esp_http_client.h"
#include "esp_log.h"
#include "esp_ota_ops.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "keys.h"
#include "mbedtls/sha256.h"

using namespace kopplo;

namespace {

#if CONFIG_KOPPLO_BOARD_M5STACK_TAB5
constexpr const char *BOARD = "m5stack_tab5";           // as in boards/, the updates are named so
#else
constexpr const char *BOARD = "";
#endif
constexpr int64_t SECOND = 1000000;
constexpr size_t PIECE = 4096;
#ifdef KOPPLO_TEST_UPDATES                             // installs what it finds, loses the connection now and then, and decides sooner
constexpr int64_t TRIAL = 40 * SECOND;
constexpr uint32_t CUT_EVERY = 900000;
#else
constexpr int64_t TRIAL = 120 * SECOND;
constexpr uint32_t CUT_EVERY = 0;
#endif

struct Job {
  FirmwareFile file;
  std::shared_ptr<std::atomic<int>> percent;
  std::function<void(std::string)> done;
};

// Writes to the half of the storage that is not running. Until the very end the hub knows nothing of it, so a power cut
// or a lost connection leaves the hub as it was.
class Writer {
 public:
  explicit Writer(const FirmwareFile &f) : file_(f) { mbedtls_sha256_init(&sum_); mbedtls_sha256_starts(&sum_, 0); }
  ~Writer() { mbedtls_sha256_free(&sum_); if (open_) esp_ota_abort(ota_); }
  uint32_t have() const { return have_; }

  bool begin(std::string &err) {
    part_ = esp_ota_get_next_update_partition(nullptr);
    if (!part_ || file_.size > part_->size) { err = "There is no room for it"; return false; }
    // Erased bit by bit while it is written, so that the hub never stands still for long.
    const esp_err_t e = esp_ota_begin(part_, OTA_WITH_SEQUENTIAL_WRITES, &ota_);
    open_ = e == ESP_OK;
    if (e == ESP_ERR_OTA_ROLLBACK_INVALID_STATE) err = "The hub was updated just now. Try again in a few minutes";
    else if (!open_) err = "It could not be saved";
    return open_;
  }
  bool write(const uint8_t *p, size_t n, std::string &err) {
    if (have_ + n > file_.size) { err = "The download was damaged"; return false; }
    if (esp_ota_write(ota_, p, n) != ESP_OK) { err = have_ ? "It could not be saved" : "The download was damaged"; return false; }
    mbedtls_sha256_update(&sum_, p, n);
    have_ += n;
    return true;
  }
  bool finish(std::string &err) {
    uint8_t sum[32];
    mbedtls_sha256_finish(&sum_, sum);
    if (have_ != file_.size || memcmp(sum, file_.sha256.data(), 32) != 0) { err = "The download was damaged"; return false; }
    open_ = false;
    if (esp_ota_end(ota_) != ESP_OK) { err = "The download was damaged"; return false; }      // reads it all back from the storage
    esp_app_desc_t d;
    if (esp_ota_get_partition_description(part_, &d) != ESP_OK || strcmp(d.project_name, esp_app_get_description()->project_name) != 0 || file_.version != d.version) {
      err = "The download was damaged";
      return false;
    }
    if (esp_ota_set_boot_partition(part_) != ESP_OK) { err = "It could not be saved"; return false; }
    return true;
  }

 private:
  const FirmwareFile &file_;
  const esp_partition_t *part_{nullptr};
  esp_ota_handle_t ota_{0};
  mbedtls_sha256_context sum_;
  uint32_t have_{0};
  bool open_{false};
};

// One connection: goes on where the last one stopped. false with an empty `err`: worth another try.
bool fetch(const Job &job, Writer &w, uint8_t *piece, std::string &err) {
  esp_http_client_config_t cfg = {};
  cfg.url = job.file.url.c_str();
  cfg.timeout_ms = 15000;
  cfg.crt_bundle_attach = esp_crt_bundle_attach;
  cfg.disable_auto_redirect = true;
  cfg.buffer_size = 2048;
  cfg.user_agent = "KopploOS";
  esp_http_client_handle_t c = esp_http_client_init(&cfg);
  if (!c) return false;
  if (w.have()) esp_http_client_set_header(c, "Range", ("bytes=" + std::to_string(w.have()) + "-").c_str());
  bool whole = false;
  const uint32_t from = w.have();
  if (esp_http_client_open(c, 0) == ESP_OK && esp_http_client_fetch_headers(c) >= 0) {
    const int status = esp_http_client_get_status_code(c);
    uint32_t skip = status == 200 ? w.have() : 0;      // it does not know Range: from the beginning again
    if (status == 200 || (status == 206 && w.have())) {
      for (;;) {
        const int n = esp_http_client_read(c, (char *) piece, PIECE);
        if (n <= 0) break;
        const uint32_t known = std::min<uint32_t>(skip, n);
        skip -= known;
        if ((uint32_t) n > known && !w.write(piece + known, n - known, err)) break;
        job.percent->store((int) ((uint64_t) w.have() * 100 / job.file.size));
        if (w.have() == job.file.size) { whole = true; break; }
        if (CUT_EVERY && w.have() - from > CUT_EVERY) { ESP_LOGW("firmware", "test: cut off at %u", (unsigned) w.have()); break; }
        vTaskDelay(1);                                 // everything else in the hub goes first
      }
    } else if (status == 404 || status == 416) {
      err = "Could not download it";
    }
  }
  esp_http_client_cleanup(c);
  return whole;
}

void write_task(void *arg) {
  std::unique_ptr<Job> job(static_cast<Job *>(arg));
  std::string err;
  {
    Writer w(job->file);
    auto *piece = static_cast<uint8_t *>(heap_caps_malloc(PIECE, MALLOC_CAP_INTERNAL | MALLOC_CAP_8BIT));
    if (!piece) err = "There is no room for it";
    bool whole = false;
    if (err.empty() && w.begin(err)) {
      int without = 0;                                 // tries that brought nothing
      while (err.empty() && !whole && without < 6) {
        const uint32_t before = w.have();
        if (network_online()) whole = fetch(*job, w, piece, err);
        if (whole || !err.empty()) break;
        without = w.have() > before ? 0 : without + 1;
        vTaskDelay(pdMS_TO_TICKS(2000 << std::min(without, 4)));
      }
      if (err.empty() && !whole) err = "Could not download it";
      if (err.empty()) w.finish(err);
    }
    heap_caps_free(piece);
  }
  job->done(err);
  job.reset();
  vTaskDelete(nullptr);
}

bool on_trial = false;
Core *hub = nullptr;

}  // namespace

void firmware_start(Core &core) {
  hub = &core;
  Firmware &f = core.firmware;
  f.board = BOARD;
  f.version = esp_app_get_description()->version;
#ifdef KOPPLO_TEST_UPDATES
  f.place = KOPPLO_TEST_PLACE;
#endif
  const esp_partition_t *next = esp_ota_get_next_update_partition(nullptr);
  f.room = next ? next->size : 0;
  esp_ota_img_states_t state;
  on_trial = esp_ota_get_state_partition(esp_ota_get_running_partition(), &state) == ESP_OK && state == ESP_OTA_IMG_PENDING_VERIFY;
  const esp_partition_t *bad = esp_ota_get_last_invalid_partition();
  esp_app_desc_t d;
  if (bad && esp_ota_get_partition_description(bad, &d) == ESP_OK) f.went_back = d.version;
  ESP_LOGI("firmware", "running %s from %s%s%s", f.version.c_str(), esp_ota_get_running_partition()->label, on_trial ? ", on trial" : "",
           f.went_back.empty() ? "" : (", came back from " + f.went_back).c_str());
  f.write = [](const FirmwareFile &file, std::shared_ptr<std::atomic<int>> percent, std::function<void(std::string)> done) {
    auto *job = new Job{file, std::move(percent), std::move(done)};
    if (xTaskCreate(write_task, "firmware", 8192, job, 2, nullptr) == pdPASS) return;
    job->done("There is no room for it");
    delete job;
  };
}

// The first two minutes decide, and it has to find the network again: a hub nobody can reach cannot be updated either.
// A restart before that, whatever the reason, also brings back the old version; the bootloader sees to it.
void firmware_check(bool well) {
#ifdef KOPPLO_TEST_UPDATES
#if KOPPLO_TEST_CRASH
  if (esp_timer_get_time() > 15 * SECOND) abort();
#endif
  static bool tried = false;
  Firmware &f = hub->firmware;
  if (!on_trial && !tried && f.newer()) {
    std::string err;
    tried = true;
    if (f.found() == f.went_back) ESP_LOGW("firmware", "test: %s: %s", f.found().c_str(), f.error().c_str());
    else if (!hub->updates.install({Firmware::ID}, false, err)) ESP_LOGE("firmware", "test: %s", err.c_str());
  }
#endif
  if (!on_trial) return;
  const int64_t now = esp_timer_get_time();
  if (well && now > TRIAL) {
    on_trial = false;
    esp_ota_mark_app_valid_cancel_rollback();
    ESP_LOGI("firmware", "this version does well and is kept");
  } else if (now > 900 * SECOND) {
    on_trial = false;
    ESP_LOGE("firmware", "no network with this version, going back to the one before");
    if (esp_ota_check_rollback_is_possible()) esp_ota_mark_app_invalid_rollback_and_reboot();
    esp_ota_mark_app_valid_cancel_rollback();
  }
}
