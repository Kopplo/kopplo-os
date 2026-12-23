// The board's side of the hub's own screen: picture, backlight and touch.
//
// LVGL draws upright, strip by strip, into fast memory. While it draws one strip, the chip's pixel engine
// (PPA) turns the one before into the picture that is not on the glass. When all that changed is there,
// the two pictures change places between two refreshes. So nothing flickers or tears, and what stands
// still costs nothing.
#include "app.h"
#include "sdkconfig.h"
#include "kopplo/screen.h"
#if CONFIG_KOPPLO_BOARD_M5STACK_TAB5
#include <algorithm>
#include <cstring>
#include "display/lv_display_private.h"
#include "driver/i2c_master.h"
#include "driver/ledc.h"
#include "driver/ppa.h"
#include "esp_async_memcpy.h"
#include "esp_check.h"
#include "esp_heap_caps.h"
#include "esp_lcd_mipi_dsi.h"
#include "esp_lcd_panel_io.h"
#include "esp_lcd_panel_ops.h"
#include "esp_ldo_regulator.h"
#include "esp_log.h"
#include "esp_timer.h"
#include "freertos/FreeRTOS.h"
#include "freertos/semphr.h"
#include "freertos/task.h"
#include "nvs.h"
#include "screen_tab5.h"

using namespace kopplo;
static const char TAG[] = "screen";
static constexpr int W = 720, H = 1280;                // the glass, standing
static constexpr size_t PICTURE = W * H * 2, STRIP = H * 32 * 2;

extern const char screen_words[] asm("_binary_screen_json_start");

struct Panel {
  const char *name;
  const uint8_t *start;
  size_t size;
  float pixel_mhz, lane_mbps;
  uint16_t h_back, h_pulse, h_front, v_back, v_pulse, v_front;
};
static const Panel ST7123{"ST7123", ST7123_START, sizeof(ST7123_START), 70, 965, 40, 2, 40, 8, 2, 220};
static const Panel ST7121{"ST7121", ST7121_START, sizeof(ST7121_START), 70, 965, 40, 2, 40, 24, 20, 200};
static const Panel ILI9881C{"ILI9881C", ILI9881C_START, sizeof(ILI9881C_START), 60, 730, 140, 40, 40, 20, 4, 20};

class Tab5Screen : public ScreenBoard {
 public:
  bool start();
  lv_display_t *display{nullptr};
  void backlight(int percent) override {
    // The eye sees half the light as nearly as bright, so the scale is bent.
    uint32_t duty = percent <= 0 ? 0 : std::max(4, percent * percent * 1023 / 10000);
    ledc_set_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0, duty);
    ledc_update_duty(LEDC_LOW_SPEED_MODE, LEDC_CHANNEL_0);
  }
  void rotate(int degrees) override {
    turned_ = degrees;
    before_.clear();
    bool lying = degrees % 180;
    lv_display_set_resolution(display, lying ? H : W, lying ? W : H);
    lv_display_set_buffers(display, strip_[0], strip_[1], STRIP, LV_DISPLAY_RENDER_MODE_PARTIAL);
    lv_obj_invalidate(lv_screen_active());
  }
  bool touch(int &x, int &y) override;

 private:
  bool find_touch_();
  bool light_();
  bool picture_(const Panel &p);
  bool ask_(uint16_t reg, uint8_t *out, size_t n) {
    uint8_t r[] = {(uint8_t) (reg >> 8), (uint8_t) reg};
    return i2c_master_transmit_receive(finger_, r, 2, out, n, 20) == ESP_OK;
  }
  void begin_();
  void flush_(const lv_area_t &a, uint8_t *strip);
  lv_area_t on_glass_(const lv_area_t &a) const;

  i2c_master_dev_handle_t finger_{nullptr};
  bool goodix_{false}, down_{false};                   // the older units have a GT911 for the touches
  int px_{0}, py_{0};
  esp_lcd_panel_handle_t panel_{nullptr};
  ppa_client_handle_t turner_{nullptr}, copier_{nullptr};
  uint8_t *strip_[2]{}, *glass_[2]{};
  int shown_{0};
  int turned_{0};
  std::vector<lv_area_t> now_, before_;                // what changed in this round, and in the one before; as on the glass
  SemaphoreHandle_t refreshed_{nullptr}, turned_strip_{nullptr};
#if KOPPLO_SCREEN_TEST
 public:
  void try_parts();
  int rounds{0};
  int64_t copying{0}, waiting{0};
#endif
};

bool Tab5Screen::light_() {
  ledc_timer_config_t t = {};
  t.speed_mode = LEDC_LOW_SPEED_MODE;
  t.duty_resolution = LEDC_TIMER_10_BIT;
  t.timer_num = LEDC_TIMER_0;
  t.freq_hz = 5000;
  t.clk_cfg = LEDC_AUTO_CLK;
  ledc_channel_config_t c = {};
  c.gpio_num = GPIO_NUM_22;
  c.speed_mode = LEDC_LOW_SPEED_MODE;
  c.channel = LEDC_CHANNEL_0;
  c.timer_sel = LEDC_TIMER_0;
  ESP_RETURN_ON_FALSE(ledc_timer_config(&t) == ESP_OK && ledc_channel_config(&c) == ESP_OK, false, TAG, "no backlight");
  return true;
}

// Which touch chip answers also tells which glass this unit has.
bool Tab5Screen::find_touch_() {
  auto bus = (i2c_master_bus_handle_t) board_i2c();
  if (!bus) return false;
  for (int i = 0; i < 20 && !finger_; i++) {
    for (uint16_t address : {0x55, 0x14, 0x5D}) {
      if (i2c_master_probe(bus, address, 30) != ESP_OK) continue;
      goodix_ = address != 0x55;
      i2c_device_config_t d = {};
      d.dev_addr_length = I2C_ADDR_BIT_LEN_7;
      d.device_address = address;
      d.scl_speed_hz = 400000;
      if (i2c_master_bus_add_device(bus, &d, &finger_) == ESP_OK) break;
    }
    if (!finger_) vTaskDelay(pdMS_TO_TICKS(50));
  }
  return finger_;
}

bool Tab5Screen::picture_(const Panel &p) {
  esp_ldo_channel_handle_t power;
  esp_ldo_channel_config_t lc = {};
  lc.chan_id = 3;
  lc.voltage_mv = 2500;
  ESP_RETURN_ON_FALSE(esp_ldo_acquire_channel(&lc, &power) == ESP_OK, false, TAG, "no power for the picture");
  esp_lcd_dsi_bus_handle_t bus;
  esp_lcd_dsi_bus_config_t bc = {};
  bc.num_data_lanes = 2;
  bc.phy_clk_src = MIPI_DSI_PHY_CLK_SRC_DEFAULT;
  bc.lane_bit_rate_mbps = p.lane_mbps;
  ESP_RETURN_ON_FALSE(esp_lcd_new_dsi_bus(&bc, &bus) == ESP_OK, false, TAG, "no bus");
  esp_lcd_panel_io_handle_t io;
  esp_lcd_dbi_io_config_t ic = {};
  ic.lcd_cmd_bits = 8;
  ic.lcd_param_bits = 8;
  ESP_RETURN_ON_FALSE(esp_lcd_new_panel_io_dbi(bus, &ic, &io) == ESP_OK, false, TAG, "no commands");
  esp_lcd_dpi_panel_config_t dc = {};
  dc.dpi_clk_src = MIPI_DSI_DPI_CLK_SRC_DEFAULT;
  dc.dpi_clock_freq_mhz = p.pixel_mhz;
  dc.in_color_format = LCD_COLOR_FMT_RGB565;
  dc.num_fbs = 2;
  dc.video_timing.h_size = W;
  dc.video_timing.v_size = H;
  dc.video_timing.hsync_back_porch = p.h_back;
  dc.video_timing.hsync_pulse_width = p.h_pulse;
  dc.video_timing.hsync_front_porch = p.h_front;
  dc.video_timing.vsync_back_porch = p.v_back;
  dc.video_timing.vsync_pulse_width = p.v_pulse;
  dc.video_timing.vsync_front_porch = p.v_front;
  ESP_RETURN_ON_FALSE(esp_lcd_new_panel_dpi(bus, &dc, &panel_) == ESP_OK, false, TAG, "no panel");

  esp_lcd_panel_io_tx_param(io, 0x01, nullptr, 0);     // starts the panel's chip afresh
  vTaskDelay(pdMS_TO_TICKS(120));
  if (&p != &ILI9881C) {                               // 16 bits per pixel; that one has it in its list
    const uint8_t bits = 0x55;
    esp_lcd_panel_io_tx_param(io, 0x3A, &bits, 1);
  }
  for (const uint8_t *c = p.start; c < p.start + p.size; c += 3 + c[2]) {
    ESP_RETURN_ON_FALSE(esp_lcd_panel_io_tx_param(io, c[0], c[2] ? c + 3 : nullptr, c[2]) == ESP_OK, false, TAG, "the panel does not listen");
    if (c[1]) vTaskDelay(pdMS_TO_TICKS(c[1] * 10));
  }
  ESP_RETURN_ON_FALSE(esp_lcd_panel_init(panel_) == ESP_OK, false, TAG, "the picture does not start");
  void *a, *b;
  ESP_RETURN_ON_FALSE(esp_lcd_dpi_panel_get_frame_buffer(panel_, 2, &a, &b) == ESP_OK, false, TAG, "no picture memory");
  glass_[0] = (uint8_t *) a;
  glass_[1] = (uint8_t *) b;
  refreshed_ = xSemaphoreCreateBinary();
  esp_lcd_dpi_panel_event_callbacks_t e = {};
  e.on_frame_buf_complete = [](esp_lcd_panel_handle_t, esp_lcd_dpi_panel_event_data_t *, void *s) {
    BaseType_t woken = pdFALSE;
    xSemaphoreGiveFromISR((SemaphoreHandle_t) s, &woken);
    return woken == pdTRUE;
  };
  return esp_lcd_dpi_panel_register_event_callbacks(panel_, &e, refreshed_) == ESP_OK;
}

bool Tab5Screen::start() {
  if (!light_()) return false;
  if (!find_touch_()) { ESP_LOGE(TAG, "no touch chip answers, so there is no telling which screen this is"); return false; }
  const Panel *p = &ILI9881C;
  uint8_t version = 0;
  if (!goodix_) p = ask_(0x0000, &version, 1) && version == 1 ? &ST7121 : &ST7123;
  if (!picture_(*p)) return false;
  ppa_client_config_t pc = {};
  pc.oper_type = PPA_OPERATION_SRM;
  pc.max_pending_trans_num = 1;
  if (ppa_register_client(&pc, &turner_) != ESP_OK || ppa_register_client(&pc, &copier_) != ESP_OK) return false;
  turned_strip_ = xSemaphoreCreateBinary();
  ppa_event_callbacks_t done = {};
  done.on_trans_done = [](ppa_client_handle_t, ppa_event_data_t *, void *s) {
    BaseType_t woken = pdFALSE;
    xSemaphoreGiveFromISR((SemaphoreHandle_t) s, &woken);
    return woken == pdTRUE;
  };
  if (ppa_client_register_event_callbacks(turner_, &done) != ESP_OK) return false;
  for (uint8_t *&s : strip_) {
    s = (uint8_t *) heap_caps_aligned_alloc(128, STRIP, MALLOC_CAP_INTERNAL | MALLOC_CAP_DMA);
    if (!s) s = (uint8_t *) heap_caps_aligned_alloc(128, STRIP, MALLOC_CAP_SPIRAM);     // slower, but it works
    if (!s) return false;
  }

  lv_init();
  lv_tick_set_cb([] { return (uint32_t) (esp_timer_get_time() / 1000); });
  display = lv_display_create(W, H);
  lv_display_set_user_data(display, this);
  lv_display_set_flush_cb(display, [](lv_display_t *d, const lv_area_t *a, uint8_t *strip) { ((Tab5Screen *) lv_display_get_user_data(d))->flush_(*a, strip); });
  lv_display_set_flush_wait_cb(display, [](lv_display_t *d) { xSemaphoreTake(((Tab5Screen *) lv_display_get_user_data(d))->turned_strip_, pdMS_TO_TICKS(100)); });
  lv_display_add_event_cb(display, [](lv_event_t *e) { ((Tab5Screen *) lv_event_get_user_data(e))->begin_(); }, LV_EVENT_RENDER_START, this);
  rotate(0);
  ESP_LOGI(TAG, "%s (%u), %s", p->name, version, goodix_ ? "GT911" : "touch in the same chip");
  return true;
}

lv_area_t Tab5Screen::on_glass_(const lv_area_t &a) const {
  switch (turned_) {                                   // clockwise
    case 90: return {W - 1 - a.y2, a.x1, W - 1 - a.y1, a.x2};
    case 180: return {W - 1 - a.x2, H - 1 - a.y2, W - 1 - a.x1, H - 1 - a.y1};
    case 270: return {a.y1, H - 1 - a.x2, a.y2, H - 1 - a.x1};
    default: return a;
  }
}

// Before a round is drawn: the picture it goes into missed what changed in the round before.
void Tab5Screen::begin_() {
#if KOPPLO_SCREEN_TEST
  int64_t t0 = esp_timer_get_time();
#endif
  xSemaphoreTake(refreshed_, pdMS_TO_TICKS(40));       // it may still be on the glass
#if KOPPLO_SCREEN_TEST
  waiting += esp_timer_get_time() - t0;
#endif
  now_.clear();
  for (uint32_t i = 0; i < display->inv_p; i++) if (!display->inv_area_joined[i]) now_.push_back(on_glass_(display->inv_areas[i]));
  for (const lv_area_t &x : before_) {
    if (std::any_of(now_.begin(), now_.end(), [&x](const lv_area_t &n) { return n.x1 <= x.x1 && n.y1 <= x.y1 && n.x2 >= x.x2 && n.y2 >= x.y2; })) continue;
    ppa_srm_oper_config_t c = {};
    c.in.buffer = glass_[shown_];
    c.in.pic_w = W;
    c.in.pic_h = H;
    c.in.block_w = lv_area_get_width(&x);
    c.in.block_h = lv_area_get_height(&x);
    c.in.block_offset_x = x.x1;
    c.in.block_offset_y = x.y1;
    c.in.srm_cm = PPA_SRM_COLOR_MODE_RGB565;
    c.out.buffer = glass_[1 - shown_];
    c.out.buffer_size = PICTURE;
    c.out.pic_w = W;
    c.out.pic_h = H;
    c.out.block_offset_x = x.x1;
    c.out.block_offset_y = x.y1;
    c.out.srm_cm = PPA_SRM_COLOR_MODE_RGB565;
    c.scale_x = c.scale_y = 1;
    c.mode = PPA_TRANS_MODE_BLOCKING;
    ESP_ERROR_CHECK_WITHOUT_ABORT(ppa_do_scale_rotate_mirror(copier_, &c));
  }
}

void Tab5Screen::flush_(const lv_area_t &a, uint8_t *strip) {
  lv_area_t g = on_glass_(a);
  ppa_srm_oper_config_t c = {};
  c.in.buffer = strip;
  c.in.pic_w = c.in.block_w = lv_area_get_width(&a);
  c.in.pic_h = c.in.block_h = lv_area_get_height(&a);
  c.in.srm_cm = PPA_SRM_COLOR_MODE_RGB565;
  c.out.buffer = glass_[1 - shown_];
  c.out.buffer_size = PICTURE;
  c.out.pic_w = W;
  c.out.pic_h = H;
  c.out.block_offset_x = g.x1;
  c.out.block_offset_y = g.y1;
  c.out.srm_cm = PPA_SRM_COLOR_MODE_RGB565;
  c.rotation_angle = turned_ == 90 ? PPA_SRM_ROTATION_ANGLE_270 : turned_ == 180 ? PPA_SRM_ROTATION_ANGLE_180 : turned_ == 270 ? PPA_SRM_ROTATION_ANGLE_90 : PPA_SRM_ROTATION_ANGLE_0;   // the engine counts the other way
  c.scale_x = c.scale_y = 1;
  c.mode = PPA_TRANS_MODE_NON_BLOCKING;
  c.user_data = turned_strip_;                         // given when it is done
  bool last = lv_display_flush_is_last(display);
  if (ESP_ERROR_CHECK_WITHOUT_ABORT(ppa_do_scale_rotate_mirror(turner_, &c)) != ESP_OK) xSemaphoreGive(turned_strip_);
  if (!last) return;                                   // LVGL waits before it needs this strip again
#if KOPPLO_SCREEN_TEST
  int64_t t0 = esp_timer_get_time();
#endif
  xSemaphoreTake(turned_strip_, pdMS_TO_TICKS(100));
  xSemaphoreTake(refreshed_, 0);
  shown_ = 1 - shown_;
  esp_lcd_panel_draw_bitmap(panel_, 0, 0, W, H, glass_[shown_]);
  before_.swap(now_);
  lv_display_flush_ready(display);
#if KOPPLO_SCREEN_TEST
  rounds++;
  copying += esp_timer_get_time() - t0;
#endif
}

#if KOPPLO_SCREEN_TEST
// How fast the parts are by themselves.
void Tab5Screen::try_parts() {
  auto run = [](const char *what, int n, std::function<void()> fn) {
    int64_t t = esp_timer_get_time();
    for (int i = 0; i < n; i++) fn();
    ESP_LOGI(TAG, "measured: %s: %d us", what, (int) ((esp_timer_get_time() - t) / n));
  };
  auto ppa = [this](const void *from, int w, int h, int bw, int bh, int x, int angle, ppa_client_handle_t client) {
    ppa_srm_oper_config_t c = {};
    c.in.buffer = from;
    c.in.pic_w = w; c.in.pic_h = h; c.in.block_w = bw; c.in.block_h = bh; c.in.block_offset_x = x;
    c.in.srm_cm = c.out.srm_cm = PPA_SRM_COLOR_MODE_RGB565;
    c.out.buffer = glass_[1 - shown_]; c.out.buffer_size = PICTURE; c.out.pic_w = W; c.out.pic_h = H;
    c.rotation_angle = angle ? PPA_SRM_ROTATION_ANGLE_90 : PPA_SRM_ROTATION_ANGLE_0;
    c.scale_x = c.scale_y = 1;
    c.mode = PPA_TRANS_MODE_BLOCKING;
    ppa_do_scale_rotate_mirror(client, &c);
  };
  run("turn a strip of 1280x32", 20, [&] { ppa(strip_[0], 1280, 32, 1280, 32, 0, 1, copier_); });
  run("turn a strip of 1280x16", 20, [&] { ppa(strip_[0], 1280, 16, 1280, 16, 0, 1, copier_); });
  run("the same without turning 640x64", 20, [&] { ppa(strip_[0], 640, 64, 640, 64, 0, 0, copier_); });
  run("move 616x1280 on the glass, pixel engine", 5, [&] { ppa(glass_[shown_], W, H, 616, H, 12, 0, copier_); });
  run("move the whole glass, processor", 5, [&] { memcpy(glass_[1 - shown_], glass_[shown_] + 24, PICTURE - 24); });
  async_memcpy_config_t mc = ASYNC_MEMCPY_DEFAULT_CONFIG();
  mc.dma_burst_size = 128;
  async_memcpy_handle_t dma;
  if (esp_async_memcpy_install_gdma_axi(&mc, &dma) == ESP_OK) {
    static SemaphoreHandle_t ready = xSemaphoreCreateBinary();
    run("move the whole glass, dma", 5, [&] {
      esp_err_t e = esp_async_memcpy(dma, glass_[1 - shown_], glass_[shown_] + 128, PICTURE - 128, [](async_memcpy_handle_t, async_memcpy_event_t *, void *) { BaseType_t w = 0; xSemaphoreGiveFromISR(ready, &w); return w == pdTRUE; }, nullptr);
      if (e != ESP_OK) ESP_LOGE(TAG, "dma: %s", esp_err_to_name(e)); else xSemaphoreTake(ready, pdMS_TO_TICKS(500));
    });
    esp_async_memcpy_uninstall(dma);
  }
  run("fill a strip, processor", 20, [&] { memset(strip_[0], 0x11, STRIP); });
  before_.assign(1, {0, 0, W - 1, H - 1});             // the picture behind is spoilt now
}
#endif

bool Tab5Screen::touch(int &x, int &y) {
  uint8_t b[8];
  if (goodix_) {
    uint8_t s;
    if (ask_(0x814E, &s, 1) && s & 0x80) {             // otherwise nothing new: as it was
      down_ = (s & 0x0F) && ask_(0x8150, b, 4);
      if (down_) { px_ = b[0] | b[1] << 8; py_ = b[2] | b[3] << 8; }
      const uint8_t seen[] = {0x81, 0x4E, 0};
      i2c_master_transmit(finger_, seen, 3, 20);
    }
  } else {
    down_ = ask_(0x0010, b, 8) && b[4] & 0x80;         // four bytes about the touches, then the first one
    if (down_) { px_ = (b[4] & 0x3F) << 8 | b[5]; py_ = (b[6] & 0x3F) << 8 | b[7]; }
  }
  if (!down_) return false;
  px_ = std::min(px_, W - 1);
  py_ = std::min(py_, H - 1);
  switch (turned_) {
    case 90: x = py_; y = W - 1 - px_; break;
    case 180: x = W - 1 - px_; y = H - 1 - py_; break;
    case 270: x = H - 1 - py_; y = px_; break;
    default: x = px_; y = py_;
  }
  return true;
}

#if KOPPLO_SCREEN_TEST
// Only in a build for measuring: moves the page up and down for some seconds and tells how it went.
static void measure(Screen &screen, Tab5Screen &board) {
  static int64_t begin = 0, told = 0, drawing = 0;
  static int part = 0;
  int64_t now = esp_timer_get_time();
  if (!begin) begin = told = now;
  if (part > 8) return;
  static bool tried = false;
  if (!tried && now - begin > 15000000) { tried = true; board.try_parts(); }
  lv_display_trigger_activity(board.display);
  if (now - begin > 20000000) {                        // the hub has started by now
    lv_obj_t *page = lv_screen_active();
    for (uint32_t i = 0; i < lv_obj_get_child_count(page); i++) {
      lv_obj_t *o = lv_obj_get_child(page, i);
      if (lv_obj_get_scroll_bottom(o) + lv_obj_get_scroll_top(o) < 50) continue;
      static int way = 12;
      if (lv_obj_get_scroll_bottom(o) < 12) way = -12;
      if (lv_obj_get_scroll_top(o) < 12) way = 12;
      lv_obj_scroll_by(o, 0, -way, LV_ANIM_OFF);
    }
  }
  int64_t t = esp_timer_get_time();
  uint32_t wait = screen.loop();
  drawing += esp_timer_get_time() - t;
  if (now - told > 5000000) {
    part++;
    int n = std::max(1, board.rounds);
    ESP_LOGI(TAG, "measured: %.1f pictures/s, each %d us in all, %d us copying, %d us waiting; fast %u KB (least %u), large %u KB, stack %u, %s",
             board.rounds * 1e6 / (now - told), (int) (drawing / n), (int) (board.copying / n), (int) (board.waiting / n), (unsigned) heap_caps_get_free_size(MALLOC_CAP_INTERNAL) / 1024,
             (unsigned) heap_caps_get_minimum_free_size(MALLOC_CAP_INTERNAL) / 1024, (unsigned) heap_caps_get_free_size(MALLOC_CAP_SPIRAM) / 1024, (unsigned) uxTaskGetStackHighWaterMark(nullptr), board_load().substr(0, 20).c_str());
    board.rounds = 0;
    drawing = board.copying = board.waiting = 0;
    told = now;
  }
  vTaskDelay(pdMS_TO_TICKS(std::min<uint32_t>(wait, 5)) + 1);
}
#endif

struct Hub { Core &core; Api &api; };
static void screen_task(void *p) {
  Hub &hub = *(Hub *) p;
  static Tab5Screen board;
  // A screen that brings the hub down three times in a row is left out once: the hub matters more.
  nvs_handle_t n = 0;
  uint8_t tries = 0;
  if (nvs_open("screen", NVS_READWRITE, &n) == ESP_OK) nvs_get_u8(n, "tries", &tries);
  auto note = [n](uint8_t v) { if (n) { nvs_set_u8(n, "tries", v); nvs_commit(n); } };
  note(tries >= 3 ? 0 : tries + 1);
  if (tries >= 3 || !board.start()) {                                // the hub does everything else as usual
    ESP_LOGE(TAG, "the hub's own screen does not work; use the web page");
    hub.core.post([&hub] { hub.core.log('E', "screen", "The hub's own screen did not start"); });
    vTaskDelete(nullptr);
  }
  static Screen screen(hub.core, hub.api, board);
  screen.languages = screen_words;
  screen.start(board.display);
  hub.core.post([&hub] { hub.api.use_screen = [](const ScreenSettings &s) { screen.use(s); }; });
  for (bool well = false; ; ) {
    if (!well && esp_timer_get_time() > 30000000) { well = true; note(0); }
#if KOPPLO_SCREEN_TEST
    measure(screen, board);
#endif
    vTaskDelay(std::max<TickType_t>(1, pdMS_TO_TICKS(screen.loop())));
  }
}
void screen_start(Core &core, Api &api) {
  static Hub hub{core, api};
  api.default_rotation = 270;                          // as it stands on its foot
  xTaskCreate(screen_task, "screen", 12288, &hub, 3, nullptr);
}
#else
void screen_start(kopplo::Core &, kopplo::Api &) {}
#endif
