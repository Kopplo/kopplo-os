#include "app.h"
#include "driver/i2c_master.h"
#include "esp_check.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "sdkconfig.h"

static i2c_master_bus_handle_t bus;
void *board_i2c() { return bus; }

void board_init() {
#if CONFIG_KOPPLO_BOARD_M5STACK_TAB5
  // The Wi-Fi chip gets its power through an I/O expander (PI4IOE5V6408 at 0x44, pin 0).
  // Pin 7 lets the battery charge. The antenna switch (0x43, pin 0) stays on the built-in one.
  i2c_master_bus_config_t bc = {};
  bc.i2c_port = -1;
  bc.sda_io_num = GPIO_NUM_31;
  bc.scl_io_num = GPIO_NUM_32;
  bc.clk_source = I2C_CLK_SRC_DEFAULT;
  bc.glitch_ignore_cnt = 7;
  bc.flags.enable_internal_pullup = true;
  if (ESP_ERROR_CHECK_WITHOUT_ABORT(i2c_new_master_bus(&bc, &bus)) != ESP_OK) return;
  auto outputs = [](uint16_t address, uint8_t pins, uint8_t high) {
    i2c_device_config_t dc = {};
    dc.dev_addr_length = I2C_ADDR_BIT_LEN_7;
    dc.device_address = address;
    dc.scl_speed_hz = 400000;
    i2c_master_dev_handle_t dev;
    if (ESP_ERROR_CHECK_WITHOUT_ABORT(i2c_master_bus_add_device(bus, &dc, &dev)) != ESP_OK) return;
    // level, not high impedance, direction: the level first, so nothing blinks
    const uint8_t regs[][2] = {{0x05, high}, {0x07, (uint8_t) ~pins}, {0x03, pins}};
    for (auto &r : regs) {
      // The bus can still be busy just after a restart.
      esp_err_t e = ESP_FAIL;
      for (int i = 0; i < 5 && e != ESP_OK; i++) {
        if (i) { i2c_master_bus_reset(bus); vTaskDelay(pdMS_TO_TICKS(20)); }
        e = i2c_master_transmit(dev, r, 2, 100);
      }
      if (e != ESP_OK) ESP_LOGE("board", "I/O expander 0x%02x does not answer: %s", address, esp_err_to_name(e));
    }
    i2c_master_bus_rm_device(dev);
  };
  // Pins 4 and 5 there hold the screen and the touch chip still until they are high.
  outputs(0x43, 1 << 0 | 1 << 4 | 1 << 5, 0);
  outputs(0x44, 1 << 0 | 1 << 7, 1 << 0 | 1 << 7);
  vTaskDelay(pdMS_TO_TICKS(10));
  outputs(0x43, 1 << 0 | 1 << 4 | 1 << 5, 1 << 4 | 1 << 5);
#endif
}
