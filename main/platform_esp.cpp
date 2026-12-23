#include <algorithm>
#include <cstring>
#include <ctime>
#include <memory>
#include "app.h"
#include "esp_crt_bundle.h"
#include "esp_heap_caps.h"
#include "esp_http_client.h"
#include "esp_littlefs.h"
#include "esp_log.h"
#include "esp_random.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/queue.h"
#include "freertos/task.h"
#include "keys.h"
#include "mbedtls/chachapoly.h"
#include "mbedtls/ecp.h"
#include "mbedtls/md.h"
#include "mbedtls/pk.h"
#include "mbedtls/pkcs5.h"
#include "mbedtls/sha256.h"

#if CONFIG_ESP_HOSTED_HOST_FEAT_BT
#include "eh_host_feat_bt_mcu.h"
#endif
using namespace kopplo;

extern const char digests[] asm("_binary_digests_txt_start");   // one line for each package in the firmware

namespace {

struct Job { HttpRequest req; HttpDone done; };

// One request at a time: each https connection costs about 40 KB while it is open.
void http_task(void *arg) {
  auto queue = static_cast<QueueHandle_t>(arg);
  for (;;) {
    Job *raw;
    xQueueReceive(queue, &raw, portMAX_DELAY);
    std::unique_ptr<Job> job(raw);
    HttpResponse res;
    // Packages start before the Wi-Fi does. Better a late answer than an error.
    for (int i = 0; i < 100 && !network_online(); i++) vTaskDelay(pdMS_TO_TICKS(200));
    esp_http_client_config_t cfg = {};
    cfg.url = job->req.url.c_str();
    cfg.timeout_ms = (int) job->req.timeout_ms;
    cfg.crt_bundle_attach = esp_crt_bundle_attach;
    cfg.disable_auto_redirect = true;                  // the core only checked this address
    cfg.buffer_size = 2048;
    cfg.buffer_size_tx = 2048;
    cfg.user_agent = "KopploOS";
    esp_http_client_handle_t c = esp_http_client_init(&cfg);
    if (!c) {
      res.error = "invalid address";
    } else {
      static const struct { const char *name; esp_http_client_method_t m; } methods[] = {
          {"GET", HTTP_METHOD_GET}, {"POST", HTTP_METHOD_POST}, {"PUT", HTTP_METHOD_PUT}, {"PATCH", HTTP_METHOD_PATCH}, {"DELETE", HTTP_METHOD_DELETE}};
      for (auto &m : methods) if (job->req.method == m.name) esp_http_client_set_method(c, m.m);
      for (auto &h : job->req.headers) esp_http_client_set_header(c, h.first.c_str(), h.second.c_str());
      const int64_t give_up = esp_timer_get_time() + (int64_t) job->req.timeout_ms * 1000;
      const std::string &body = job->req.body;
      esp_err_t e = esp_http_client_open(c, (int) body.size());
      if (e == ESP_OK && !body.empty() && esp_http_client_write(c, body.data(), (int) body.size()) != (int) body.size()) e = ESP_FAIL;
      if (e == ESP_OK && esp_http_client_fetch_headers(c) < 0) e = ESP_FAIL;
      if (e == ESP_OK) {
        char buf[1024];
        int n;
        while ((n = esp_http_client_read(c, buf, sizeof(buf))) > 0) {
          if (res.body.size() + n > job->req.max_body) { res.error = "the answer is too large"; break; }
          if (esp_timer_get_time() > give_up) { res.error = "the answer took too long"; break; }
          res.body.append(buf, n);
        }
        // Simple devices give no length and just hang up at the end.
        const bool open_ended = !esp_http_client_is_chunked_response(c) && esp_http_client_get_content_length(c) <= 0;
        if (open_ended ? n == -ESP_ERR_HTTP_EAGAIN : n < 0 || (res.error.empty() && !esp_http_client_is_complete_data_received(c))) res.error = "the connection was lost";
        if (res.error.empty()) res.status = esp_http_client_get_status_code(c); else res.body.clear();
      } else {
        res.error = "no connection";
      }
      esp_http_client_cleanup(c);
    }
    job->done(std::move(res));
  }
}

struct ModbusJob { ModbusRequest req; ModbusDone done; };
void modbus_task(void *arg) {
  auto queue = static_cast<QueueHandle_t>(arg);
  static ModbusTcp client([] { return (uint32_t) (esp_timer_get_time() / 1000); }, [](uint32_t ms) { vTaskDelay(pdMS_TO_TICKS(ms)); });
  for (;;) {
    ModbusJob *raw;
    if (xQueueReceive(queue, &raw, pdMS_TO_TICKS(30000)) != pdTRUE) { client.close_idle(); continue; }
    if (!raw) { client.close_all(); vTaskSuspend(nullptr); }     // the hub is about to restart
    std::unique_ptr<ModbusJob> job(raw);
    ModbusResponse res;
    if (network_online()) res = client.transact(job->req); else res.error = "no connection";
    job->done(std::move(res));
  }
}

void link_task(void *arg) {
  auto *links = static_cast<Links *>(arg);
  for (;;) {
    if (links->idle()) ulTaskNotifyTake(pdTRUE, portMAX_DELAY);
    else if (!network_online()) vTaskDelay(pdMS_TO_TICKS(300));
    links->work(400);
  }
}

class EspPlatform : public Platform {
 public:
#if CONFIG_ESP_HOSTED_HOST_FEAT_BT
  // The radio chip does the work; between it and ble.h go only a few bytes, beside Wi-Fi on the same wires.
  bool ble_open(bool wake, std::function<void(const uint8_t *, size_t)> heard) override {
    static std::function<void(const uint8_t *, size_t)> to;
    if (!ble_tx_) {
      to = std::move(heard);
      ble_tx_ = eh_host_bt_mcu_hci_register([](const uint8_t *p, uint16_t n, void *) { to(p, n); }, nullptr);
    }
    if (wake) xTaskCreate([](void *) {                 // may wait several seconds for a chip that does not know the question
      esp_err_t a = eh_host_bt_controller_init(), b = eh_host_bt_controller_enable();
      ESP_LOGI("bluetooth", "asked the radio chip to start it: %s, %s", esp_err_to_name(a), esp_err_to_name(b));
      vTaskDelete(nullptr);
    }, "ble_wake", 4096, nullptr, 3, nullptr);
    return ble_tx_ != nullptr;
  }
  bool ble_send(const std::string &p) override { return ble_tx_ && ble_tx_((const uint8_t *) p.data(), p.size()) == 0; }
#endif
  int link_open(LinkRequest req, LinkHandler handler) override {
    if (!links_) {                                     // only on hubs that use it
      links_ = new Links(*this, [] { return (uint32_t) (esp_timer_get_time() / 1000); });
      xTaskCreate(link_task, "links", 6144, links_, 4, &link_task_);
    }
    int id = links_->open(std::move(req), std::move(handler));
    xTaskNotifyGive(link_task_);
    return id;
  }
  bool link_send(int id, int type, const std::string &data) override { return links_ && links_->send(id, type, data); }
  void link_close(int id) override { if (links_) links_->close(id); }
  std::string x25519(const std::string &secret, const std::string &other) override {
    uint8_t base[32] = {9}, k[32], out[32];
    memcpy(k, secret.data(), 32);
    k[0] &= 248;
    k[31] = (k[31] & 127) | 64;
    mbedtls_ecp_group g;
    mbedtls_ecp_point p, r;
    mbedtls_mpi d;
    mbedtls_ecp_group_init(&g);
    mbedtls_ecp_point_init(&p);
    mbedtls_ecp_point_init(&r);
    mbedtls_mpi_init(&d);
    size_t n = 0;
    auto noise = [](void *, uint8_t *o, size_t len) { esp_fill_random(o, len); return 0; };
    // The answer zero would mean that the other side sent a point that gives away nothing and proves nothing.
    bool ok = mbedtls_ecp_group_load(&g, MBEDTLS_ECP_DP_CURVE25519) == 0 && mbedtls_mpi_read_binary_le(&d, k, 32) == 0 &&
              mbedtls_ecp_point_read_binary(&g, &p, other.empty() ? base : (const uint8_t *) other.data(), 32) == 0 &&
              mbedtls_ecp_mul(&g, &r, &d, &p, noise, nullptr) == 0 && mbedtls_ecp_point_write_binary(&g, &r, MBEDTLS_ECP_PF_COMPRESSED, &n, out, 32) == 0 &&
              n == 32 && std::any_of(out, out + 32, [](uint8_t c) { return c; });
    mbedtls_mpi_free(&d);
    mbedtls_ecp_point_free(&r);
    mbedtls_ecp_point_free(&p);
    mbedtls_ecp_group_free(&g);
    return ok ? std::string((const char *) out, 32) : "";
  }
  bool chacha(bool seal, const std::string &key, uint64_t nonce, const std::string &also, std::string &text) override {
    uint8_t iv[12] = {};
    for (int i = 0; i < 8; i++) iv[4 + i] = (uint8_t) (nonce >> (8 * i));
    if (!seal && text.size() < 16) return false;
    const size_t size = seal ? text.size() : text.size() - 16;
    text.resize(size + 16);
    auto *p = (uint8_t *) &text[0];
    auto *ad = (const uint8_t *) also.data();
    mbedtls_chachapoly_context c;
    mbedtls_chachapoly_init(&c);
    bool ok = mbedtls_chachapoly_setkey(&c, (const uint8_t *) key.data()) == 0 &&
              (seal ? mbedtls_chachapoly_encrypt_and_tag(&c, size, iv, ad, also.size(), p, p, p + size)
                    : mbedtls_chachapoly_auth_decrypt(&c, size, iv, ad, also.size(), p + size, p, p)) == 0;
    mbedtls_chachapoly_free(&c);
    if (!seal) text.resize(size);
    return ok;
  }
  uint32_t millis() override { return (uint32_t) (esp_timer_get_time() / 1000); }
  uint64_t micros() override { return esp_timer_get_time(); }
  int64_t now() override { time_t t = time(nullptr); return t > 1700000000 ? t : 0; }
  void log(char level, const std::string &tag, const std::string &text) override {
    ESP_LOG_LEVEL(level == 'E' ? ESP_LOG_ERROR : level == 'W' ? ESP_LOG_WARN : ESP_LOG_INFO, tag.c_str(), "%s", text.c_str());
  }
  void http(HttpRequest req, HttpDone done) override {
    if (!queue_) {
      queue_ = xQueueCreate(16, sizeof(Job *));
      xTaskCreate(http_task, "http", 8192, queue_, 4, nullptr);
    }
    auto *job = new Job{std::move(req), std::move(done)};
    if (xQueueSend(queue_, &job, 0) == pdTRUE) return;
    HttpResponse r;
    r.error = "too many requests";
    job->done(std::move(r));
    delete job;
  }
  void modbus(ModbusRequest req, ModbusDone done) override {
    if (!modbus_queue_) {                              // only on hubs that use it
      modbus_queue_ = xQueueCreate(32, sizeof(ModbusJob *));
      xTaskCreate(modbus_task, "modbus", 4096, modbus_queue_, 4, nullptr);
    }
    auto *job = new ModbusJob{std::move(req), std::move(done)};
    if (xQueueSend(modbus_queue_, &job, 0) == pdTRUE) return;
    ModbusResponse r;
    r.error = "too many requests";
    job->done(std::move(r));
    delete job;
  }
  void hang_up() override {
    ModbusJob *none = nullptr;
    if (modbus_queue_ && xQueueSendToFront(modbus_queue_, &none, 0) == pdTRUE) vTaskDelay(pdMS_TO_TICKS(1500));    // a question may be on its way
  }
  void *big_realloc(void *p, size_t n) override { return heap_caps_realloc(p, n, MALLOC_CAP_SPIRAM); }
  void big_free(void *p) override { heap_caps_free(p); }
  size_t big_free_bytes() override { return heap_caps_get_free_size(MALLOC_CAP_SPIRAM); }
  bool verify(const std::string &data, const std::string &sig, int key_id) override {
    for (auto &k : RELEASE_KEYS) {
      if (k.id != key_id || !k.pem) continue;
      std::string hash = digest(data);
      mbedtls_pk_context pk;
      mbedtls_pk_init(&pk);
      bool ok = mbedtls_pk_parse_public_key(&pk, (const uint8_t *) k.pem, strlen(k.pem) + 1) == 0 &&
                mbedtls_pk_verify(&pk, MBEDTLS_MD_SHA256, (const uint8_t *) hash.data(), hash.size(), (const uint8_t *) sig.data(), sig.size()) == 0;
      mbedtls_pk_free(&pk);
      return ok;
    }
    return false;
  }
  bool built_in(const std::string &d) override {
    std::string hex;
    char x[3];
    for (unsigned char c : d) { snprintf(x, sizeof(x), "%02x", c); hex += x; }
    return hex.size() == 64 && strstr(digests, hex.c_str());
  }
  void random(void *out, size_t n) override { esp_fill_random(out, n); }
  std::string stretch(const std::string &pw, const std::string &salt) override {
    std::string out(32, '\0');
    mbedtls_pkcs5_pbkdf2_hmac_ext(MBEDTLS_MD_SHA256, (const uint8_t *) pw.data(), pw.size(), (const uint8_t *) salt.data(), salt.size(), 10000, out.size(), (uint8_t *) &out[0]);
    return out;
  }
  std::string digest(const std::string &d) override {
    std::string out(32, '\0');
    mbedtls_sha256((const uint8_t *) d.data(), d.size(), (uint8_t *) &out[0], 0);
    return out;
  }

 private:
  Links *links_{nullptr};
#if CONFIG_ESP_HOSTED_HOST_FEAT_BT
  eh_host_bt_mcu_hci_tx_fn_t ble_tx_{nullptr};
#endif
  TaskHandle_t link_task_{nullptr};
  QueueHandle_t queue_{nullptr}, modbus_queue_{nullptr};
};

}  // namespace

Platform &esp_platform() { static EspPlatform p; return p; }

bool storage_mount(std::string &err) {
  esp_vfs_littlefs_conf_t c = {};
  c.base_path = "/data";
  c.partition_label = "storage";
  c.format_if_mount_failed = true;
  esp_err_t e = esp_vfs_littlefs_register(&c);
  if (e != ESP_OK) err = esp_err_to_name(e);
  return e == ESP_OK;
}

// Percent of each processor core since the last time somebody asked, at least two seconds ago.
std::string board_load() {
  static int64_t asked;
  static configRUN_TIME_COUNTER_TYPE idle[portNUM_PROCESSORS];
  static int load[portNUM_PROCESSORS];
  int64_t now = esp_timer_get_time(), dt = now - asked;
  if (dt > 2000000) {
    for (int i = 0; i < portNUM_PROCESSORS; i++) {
      auto v = ulTaskGetIdleRunTimeCounterForCore(i);
      if (asked) load[i] = std::min(100, std::max(0, (int) (100 - (int64_t) (configRUN_TIME_COUNTER_TYPE) (v - idle[i]) * 100 / dt)));
      idle[i] = v;
    }
    asked = now;
  }
  size_t total = 0, used = 0;
  esp_littlefs_info("storage", &total, &used);
  std::string s = "\"processor\":[";
  for (int i = 0; i < portNUM_PROCESSORS; i++) s += (i ? "," : "") + std::to_string(load[i]);
  auto add = [&s](const char *name, size_t v) { s += std::string(",\"") + name + "\":" + std::to_string(v); };
  s += "]";
  add("memory_total", heap_caps_get_total_size(MALLOC_CAP_SPIRAM));
  add("fast_total", heap_caps_get_total_size(MALLOC_CAP_INTERNAL));
  add("fast_free", heap_caps_get_free_size(MALLOC_CAP_INTERNAL));
  add("fast_least", heap_caps_get_minimum_free_size(MALLOC_CAP_INTERNAL));
  add("storage_total", total);
  add("storage_used", used);
  return s;
}
