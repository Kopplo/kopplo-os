#include <algorithm>
#include "app.h"
#include "esp_app_desc.h"
#include "esp_heap_caps.h"
#include "esp_log.h"
#include "esp_netif.h"
#include "esp_system.h"
#include "esp_task_wdt.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "freertos/task.h"
#include "nvs_flash.h"

using namespace kopplo;

extern const char guide[] asm("_binary_packages_md_start");

// The core's thread. Its stack holds Lua, JSON and the package code, so it is generous.
static void core_task(void *) {
  static Core core(esp_platform(), "/data");
  static Api api(core, "/data");
  static SemaphoreHandle_t wake = xSemaphoreCreateBinary();
  core.on_wake([] { xSemaphoreGive(wake); });
  api.join_wifi = network_join;
  api.list_wifi = network_list;
  api.network_info = network_info;
  core.finder.look = [](const std::vector<std::string> &services) { network_look(core, services); };
  core.finder.ask_all = [](const std::vector<std::string> &questions) { network_search(core, questions); };
  api.set_tailscale = tailscale_set;
  static int64_t restart_at = 0;
  api.start_over = [] { network_forget(); tailscale_forget(); restart_at = esp_timer_get_time() + 1500000; };   // after the answer
  api.restart = [] { restart_at = esp_timer_get_time() + 1500000; };
  api.mcp.guide = guide;
  api.hub_info = [] {
    return std::string("\"version\":\"") + esp_app_get_description()->version + "\",\"chip\":\"" CONFIG_IDF_TARGET "\",\"free_internal\":" +
           std::to_string(heap_caps_get_free_size(MALLOC_CAP_INTERNAL)) + ",\"total_memory\":" + std::to_string(heap_caps_get_total_size(MALLOC_CAP_SPIRAM)) + "," + tailscale_info();
  };
  api.board_load = board_load;
  core.catalog.built_in = shipped_packages;
  firmware_start(core);
  core.firmware.restart = [] { restart_at = esp_timer_get_time() + 1500000; };
  screen_start(core, api);
  std::string err;
  bool ok = storage_mount(err);
  if (ok) {
    api.start();
    tailscale_start();
    ok = core.start(err);
  }
  if (!ok) {
    ESP_LOGE("kopplo", "storage: %s", err.c_str());
    vTaskDelay(pdMS_TO_TICKS(10000));
    esp_restart();
  }
  network_start(api.needs_setup());
  web_start(core, api);
  card_start(core);
  ESP_LOGI("kopplo", "Kopplo OS %s is running, %u KB free", esp_app_get_description()->version, (unsigned) (esp_get_free_heap_size() / 1024));

  esp_task_wdt_add(nullptr);
  for (;;) {
    esp_task_wdt_reset();
    static int64_t longest = 0;
    const int64_t turn = esp_timer_get_time();
    uint32_t wait = core.loop();
    longest = std::max(longest, esp_timer_get_time() - turn);
    wait = std::min(wait, network_check());
    tailscale_check();
    if (static int64_t looked = 0; esp_timer_get_time() - looked > 60000000) {
      looked = esp_timer_get_time();
      const unsigned fast = heap_caps_get_free_size(MALLOC_CAP_INTERNAL) / 1024, piece = heap_caps_get_largest_free_block(MALLOC_CAP_INTERNAL) / 1024;
      // A line each minute, for a computer that listens for days: does anything grow, and how busy is it?
      const std::vector<int> busy = board_busy();
      ESP_LOGI("kopplo", "minute %u: fast memory %u KB free (least %u), %u KB in one piece; large %u KB; processor %d %d %%; longest turn %u ms", (unsigned) (looked / 60000000), fast,
               (unsigned) (heap_caps_get_minimum_free_size(MALLOC_CAP_INTERNAL) / 1024), piece, (unsigned) (heap_caps_get_free_size(MALLOC_CAP_SPIRAM) / 1024), busy[0], busy.back(), (unsigned) (longest / 1000));
      longest = 0;
      if (fast < 40) core.log('W', "hub", "Little fast memory left: " + std::to_string(fast) + " KB, " + std::to_string(piece) + " KB in one piece");
      if (!restart_at && network_online() && network_stuck()) {
        core.log('E', "hub", "The Wi-Fi chip does not answer, so the hub restarts");
        restart_at = looked;
      }
    }
    if (restart_at && esp_timer_get_time() > restart_at) { core.before_restart(); esp_restart(); }
    firmware_check(network_online() || api.needs_setup());
#ifdef KOPPLO_TEST_BLUETOOTH                           // from second 40 to 80 the hub listens to whatever is in the air
    static int64_t ble_told = 0;
    const int64_t second = esp_timer_get_time() / 1000000;
    if (second >= 20 && second < 110 && second - ble_told >= 5) {
      static bool on = false;
      if (on != (second >= 40 && second < 80)) {
        on = !on;
        core.ble.want(on ? std::set<uint16_t>{0xFCD2, 0x181A, 0xFD3D} : std::set<uint16_t>{}, on ? std::set<uint16_t>{0x004C, 0x0075, 0x0006, 0x0499, 0xEC88} : std::set<uint16_t>{});
      }
      core.ble.work();
      ble_told = second;
      const Ble::State s = core.ble.state();
      ESP_LOGI("bluetooth", "%d s: %s, %u adverts heard, %u KB fast free (least %u)", (int) second, s == Ble::State::Listening ? "listening" : s == Ble::State::Off ? "off" : s == Ble::State::Silent ? "no answer" : "starting",
               (unsigned) core.ble.heard(), (unsigned) (heap_caps_get_free_size(MALLOC_CAP_INTERNAL) / 1024), (unsigned) (heap_caps_get_minimum_free_size(MALLOC_CAP_INTERNAL) / 1024));
    }
    wait = std::min<uint32_t>(wait, 1000);
#endif
#if KOPPLO_SCREEN_TEST
    static bool searched = false;
    std::string none;
    static bool tried = false;
    if (!tried && esp_platform().micros() > 78000000ULL) {   // the encryption of ESPHome on this chip, against a known answer
      tried = true;
      xTaskCreate([](void *) {
        Platform &p = esp_platform();
        const int64_t from = esp_timer_get_time();
        const std::string a(32, '\x11'), b(32, '\x22'), pa = p.x25519(a, ""), pb = p.x25519(b, ""), ab = p.x25519(a, pb);
        const int64_t to = esp_timer_get_time();
        std::string text = "Kopplo", changed;
        bool ok = pa.compare(0, 4, "\x7b\x4e\x90\x9b") == 0 && pb.compare(0, 4, "\x0f\xaa\x68\x4e") == 0 && ab.size() == 32 && ab == p.x25519(b, pa) &&
                  p.x25519(a, std::string(32, '\0')).empty() && p.chacha(true, ab, 7, "x", text) && text.size() == 22;
        changed = text;
        changed[0] ^= 1;
        ok = ok && !p.chacha(false, ab, 7, "x", changed) && p.chacha(false, ab, 7, "x", text) && text == "Kopplo";
        ESP_LOGI("kopplo", "encryption for ESPHome: %s, three keys in %d ms, %u of 6144 bytes of stack left", ok ? "right" : "WRONG", (int) ((to - from) / 1000), (unsigned) uxTaskGetStackHighWaterMark(nullptr));
        vTaskDelete(nullptr);
      }, "try", 6144, nullptr, 4, nullptr);
    }
    if (!searched && esp_platform().micros() > 80000000ULL) searched = core.finder.search(none);
#endif
    if (wait) xSemaphoreTake(wake, pdMS_TO_TICKS(wait));
  }
}

extern "C" void app_main() {
  esp_err_t e = nvs_flash_init();
  if (e == ESP_ERR_NVS_NO_FREE_PAGES || e == ESP_ERR_NVS_NEW_VERSION_FOUND) { nvs_flash_erase(); e = nvs_flash_init(); }
  ESP_ERROR_CHECK(e);
  ESP_ERROR_CHECK(esp_netif_init());                   // before the packages: opening a socket without it is a crash
  board_init();
  xTaskCreate(core_task, "core", 24576, nullptr, 5, nullptr);
}
