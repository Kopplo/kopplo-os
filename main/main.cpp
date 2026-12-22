#include <algorithm>
#include "app.h"
#include "esp_app_desc.h"
#include "esp_heap_caps.h"
#include "esp_log.h"
#include "esp_ota_ops.h"
#include "esp_system.h"
#include "esp_task_wdt.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "freertos/task.h"
#include "nvs_flash.h"

using namespace kopplo;

// The core's thread. Its stack holds Lua, JSON and the package code, so it is generous.
static void core_task(void *) {
  static Core core(esp_platform(), "/data");
  static Api api(core, "/data");
  static SemaphoreHandle_t wake = xSemaphoreCreateBinary();
  core.on_wake([] { xSemaphoreGive(wake); });
  api.join_wifi = network_join;
  api.hub_info = [] {
    return std::string("\"version\":\"") + esp_app_get_description()->version + "\",\"chip\":\"" CONFIG_IDF_TARGET "\",\"free_internal\":" +
           std::to_string(heap_caps_get_free_size(MALLOC_CAP_INTERNAL)) + ",\"total_memory\":" + std::to_string(heap_caps_get_total_size(MALLOC_CAP_SPIRAM)) +
           "," + network_info();
  };
  std::string err;
  bool ok = storage_mount(err);
  if (ok) {
    api.start();
    ok = core.start(err);
  }
  if (!ok) {
    ESP_LOGE("kopplo", "storage: %s", err.c_str());
    vTaskDelay(pdMS_TO_TICKS(10000));
    esp_restart();
  }
  network_start(api.needs_setup());
  web_start(core, api);
  ESP_LOGI("kopplo", "Kopplo OS %s is running, %u KB free", esp_app_get_description()->version, (unsigned) (esp_get_free_heap_size() / 1024));

  esp_task_wdt_add(nullptr);
  bool confirmed = false;
  for (;;) {
    esp_task_wdt_reset();
    uint32_t wait = std::min<uint32_t>(core.loop(), 5000);
    if (!api.needs_setup()) network_setup_done();
    if (!confirmed && esp_platform().micros() > 120000000ULL) {
      confirmed = true;
      esp_ota_mark_app_valid_cancel_rollback();        // two minutes without a restart: keep this firmware
    }
    if (wait) xSemaphoreTake(wake, pdMS_TO_TICKS(wait));
  }
}

extern "C" void app_main() {
  esp_err_t e = nvs_flash_init();
  if (e == ESP_ERR_NVS_NO_FREE_PAGES || e == ESP_ERR_NVS_NEW_VERSION_FOUND) { nvs_flash_erase(); e = nvs_flash_init(); }
  ESP_ERROR_CHECK(e);
  board_init();
  xTaskCreate(core_task, "core", 24576, nullptr, 5, nullptr);
}
