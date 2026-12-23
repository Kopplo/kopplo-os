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
#include <atomic>
#include <cstring>
#include "src/display/lv_display_private.h"
#include "src/misc/lv_area_private.h"
#include "driver/i2c_master.h"
#include "driver/ledc.h"
#include "driver/ppa.h"
extern "C" {
#include "esp_cache.h"
#include "hal/dma2d_ll.h"
#include "esp_async_memcpy.h"
#include "esp_async_fbcpy.h"                              // Espressif keeps it to itself, but its picture driver uses it
}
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
static constexpr size_t PICTURE = W * H * 2, STRIP = H * 16 * 2;   // one large strip is quicker than two small ones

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
    lv_display_set_buffers(display, strip_, nullptr, STRIP, LV_DISPLAY_RENDER_MODE_PARTIAL);
    lv_obj_invalidate(lv_screen_active());
  }
  bool touch(int &x, int &y) override;
  uint32_t next_picture() override;
  int reach() override { return reach_; }
  bool spoilt() { bool s = spoilt_; spoilt_ = false; return s; }     // a piece was left out: draw everything again

 private:
  bool find_touch_();
  void feel_();
  void read_finger_();
  bool light_();
  bool picture_(const Panel &p);
  bool ask_(uint16_t reg, uint8_t *out, size_t n) {
    uint8_t r[] = {(uint8_t) (reg >> 8), (uint8_t) reg};
    if (i2c_master_transmit_receive(finger_, r, 2, out, n, 20) == ESP_OK) { silent_ = 0; return true; }
    if (++silent_ == 100) ESP_LOGW(TAG, "the touch chip has stopped answering");
    return false;
  }
  void begin_();
  void flush_(const lv_area_t &a, uint8_t *strip);
  lv_area_t on_glass_(const lv_area_t &a) const;
  void copy_(const lv_area_t &from, const lv_area_t &to);   // from the shown picture to the other one; goes on by itself
  // Both wait until the engine is really done. If it ever is not, that piece is left out, never handed in twice.
  void wait_(SemaphoreHandle_t done, bool &busy) {
    if (!busy) return;
    if (xSemaphoreTake(done, pdMS_TO_TICKS(1000))) busy = false;
    else { spoilt_ = stuck_ = true; busy = false; ESP_LOGE(TAG, "the engine that %s the picture is stuck, so the processor does it from now on", &busy == &copying_ ? "copies" : "turns"); }
  }
  void turn_by_hand_(const lv_area_t &a, const uint8_t *strip);
  void copied_all_() { wait_(copied_, copying_); }
  void turned_all_() { wait_(turned_strip_, turning_); }

  i2c_master_dev_handle_t finger_{nullptr};
  bool goodix_{false}, down_{false}, felt_{false};                 // the older units have a GT911 for the touches
  int px_{0}, py_{0}, silent_{0};
  std::atomic<uint32_t> where_{0}, tapped_{0}, asked_at_{0};       // for the picture's thread: 1 bit that there is a finger, x and y
  std::atomic<uint32_t> refreshes_{0}, refreshed_at_{0};           // of the glass; us
  uint32_t begun_{0}, begun_at_{0}, took_{0};          // the last picture: at which refresh, when, and how long it took to draw
  bool free_{false}, drew_{false};                     // the picture that is not shown may be drawn into
  static constexpr int LEAST = 48, MOST = 160;
  int pace_{1}, calm_{0}, patience_{8}, reach_{90}, moved_{0};     // refreshes for each picture; how many in a row were quick, and how many it takes; rows
  void judge_();
  // The copy and the turning share one engine. The driver gives the copy channel 1, and the turning channel 2 to
  // read and 0 to write. A strip is small and somebody waits for it, so it goes first.
  static void hurry_(bool strips) {
    auto *dev = DMA2D_LL_GET_HW(0);
    dma2d_ll_tx_set_priority(dev, 1, strips ? 0 : 1);
    dma2d_ll_rx_set_priority(dev, 1, strips ? 0 : 1);
    dma2d_ll_tx_set_priority(dev, 2, strips ? 3 : 1);
    dma2d_ll_rx_set_priority(dev, 0, strips ? 3 : 1);
  }
  lv_area_t copying_to_{};
  esp_lcd_panel_handle_t panel_{nullptr};
  ppa_client_handle_t turner_{nullptr};
  esp_async_fbcpy_handle_t copier_[2]{};               // in turns: one is still tidying up when it says it is done
  int copy_turn_{0};
  Mover mover_;
  bool copying_{false}, turning_{false}, spoilt_{false}, stuck_{false};
  uint8_t *strip_{nullptr}, *glass_[2]{};
  int shown_{0};
  int turned_{0};
  std::vector<lv_area_t> now_, before_;                // what changed in this round, and in the one before; as on the glass
  SemaphoreHandle_t refreshed_{nullptr}, turned_strip_{nullptr}, copied_{nullptr};
#if KOPPLO_SCREEN_TEST
 public:
  void try_touch();
  void try_parts();
  int rounds{0}, page{0};
  bool speed{false};
  int64_t since{0};
  int64_t copying{0}, waiting{0};
  int64_t for_copy{0};
  int64_t spent[6]{};                                  // us: the finger and the scrolling, beginning, up to the first strip, strips waiting for the engine, the end, all of it
  int counted{0}, strips{0};
  uint32_t step{0}, waited{0};
  bool first{false};
  void spend(int what) { uint32_t t = (uint32_t) esp_timer_get_time(); if (moved_) spent[what] += t - step; step = t; }
  int took[5]{}, uneven{0};                            // pictures that were shown for one refresh, two, ...; and how often that changed
  uint32_t before{0};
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
    auto &board = *(Tab5Screen *) s;
    board.refreshes_++;
    board.refreshed_at_ = (uint32_t) esp_timer_get_time();
    BaseType_t woken = pdFALSE;
    xSemaphoreGiveFromISR(board.refreshed_, &woken);
    return woken == pdTRUE;
  };
  return esp_lcd_dpi_panel_register_event_callbacks(panel_, &e, this) == ESP_OK;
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
  esp_async_fbcpy_config_t fc = {};
  if (ppa_register_client(&pc, &turner_) != ESP_OK || esp_async_fbcpy_install(&fc, &copier_[0]) != ESP_OK || esp_async_fbcpy_install(&fc, &copier_[1]) != ESP_OK) return false;
  copied_ = xSemaphoreCreateBinary();
  turned_strip_ = xSemaphoreCreateBinary();
  ppa_event_callbacks_t done = {};
  done.on_trans_done = [](ppa_client_handle_t, ppa_event_data_t *, void *s) {
    BaseType_t woken = pdFALSE;
    xSemaphoreGiveFromISR((SemaphoreHandle_t) s, &woken);
    return woken == pdTRUE;
  };
  if (ppa_client_register_event_callbacks(turner_, &done) != ESP_OK) return false;
  hurry_(true);
  strip_ = (uint8_t *) heap_caps_aligned_alloc(128, STRIP, MALLOC_CAP_INTERNAL | MALLOC_CAP_DMA);
  if (!strip_) strip_ = (uint8_t *) heap_caps_aligned_alloc(128, STRIP, MALLOC_CAP_SPIRAM);     // slower, but it works
  if (!strip_) return false;

  lv_init();
  lv_tick_set_cb([] { return (uint32_t) (esp_timer_get_time() / 1000); });
  display = lv_display_create(W, H);
  lv_display_set_user_data(display, this);
  lv_display_set_flush_cb(display, [](lv_display_t *d, const lv_area_t *a, uint8_t *strip) { ((Tab5Screen *) lv_display_get_user_data(d))->flush_(*a, strip); });
  lv_display_set_flush_wait_cb(display, [](lv_display_t *d) { ((Tab5Screen *) lv_display_get_user_data(d))->turned_all_(); });
  lv_display_add_event_cb(display, [](lv_event_t *e) { ((Tab5Screen *) lv_event_get_user_data(e))->begin_(); }, LV_EVENT_RENDER_START, this);
  mover_.start(display);
  mover = &mover_;
  rotate(0);
#if KOPPLO_SCREEN_TEST != 2
  xTaskCreate([](void *p) { ((Tab5Screen *) p)->feel_(); }, "finger", 3072, this, 4, nullptr);
#endif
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

void Tab5Screen::copy_(const lv_area_t &from, const lv_area_t &to) {
  copied_all_();
  if (stuck_) return;
  esp_async_fbcpy_trans_desc_t c = {};
  c.src_buffer = glass_[shown_];
  c.dst_buffer = glass_[1 - shown_];
  c.src_buffer_size_x = c.dst_buffer_size_x = W;
  c.src_buffer_size_y = c.dst_buffer_size_y = H;
  c.src_offset_x = from.x1;
  c.src_offset_y = from.y1;
  c.dst_offset_x = to.x1;
  c.dst_offset_y = to.y1;
  c.copy_size_x = lv_area_get_width(&to);
  c.copy_size_y = lv_area_get_height(&to);
  c.pixel_format_unique_id.color_type_id = LCD_COLOR_FMT_RGB565;
  auto done = [](esp_async_fbcpy_handle_t, esp_async_fbcpy_event_data_t *, void *s) {
    BaseType_t woken = pdFALSE;
    xSemaphoreGiveFromISR((SemaphoreHandle_t) s, &woken);
    return woken == pdTRUE;
  };
  copy_turn_ = 1 - copy_turn_;
  copying_to_ = to;
  copying_ = true;
  if (ESP_ERROR_CHECK_WITHOUT_ABORT(esp_async_fbcpy(copier_[copy_turn_], &c, done, copied_)) != ESP_OK) { copying_ = false; spoilt_ = true; }
}

// Pictures that take one refresh and then two are seen as trembling. So a page that is too fast for one
// refresh each moves less far at a time; if that is not enough, all pictures take two for a while.
void Tab5Screen::judge_() {
  if (!moved_) return;                                 // something else was drawn
  bool late = took_ > (pace_ == 1 ? 16300 : 33500);
  if (late && moved_ > LEAST) reach_ = std::clamp(moved_ * 7 / 8, LEAST, MOST);
  else if (late && pace_ == 1) { pace_ = 2; calm_ = 0; patience_ = std::min(patience_ * 2, 64); }
  else if (moved_ >= reach_ && took_ < (pace_ == 1 ? 14500 : 29000)) reach_ = std::min(MOST, reach_ + 3);
  if (pace_ == 1) { if (!late && ++calm_ > 200) patience_ = 8; return; }
  if (took_ > 20000) calm_ = 0;                        // with one refresh for each there is half as much to draw
  else if (++calm_ >= patience_) { pace_ = 1; calm_ = 0; reach_ = std::min(reach_, 90); }
}

uint32_t Tab5Screen::next_picture() {
  if (drew_) { drew_ = false; judge_(); }
  // It begins right at a refresh, so the time from one to the next is always the same.
  while (!free_ || refreshes_ - begun_ < (uint32_t) pace_ || (uint32_t) esp_timer_get_time() - refreshed_at_ > 3000) {
    if (xSemaphoreTake(refreshed_, pdMS_TO_TICKS(40)) != pdTRUE) break;
    free_ = true;
  }
#if KOPPLO_SCREEN_TEST
  uint32_t n = std::min<uint32_t>(refreshes_ - begun_, 5);
  if (n) { took[n - 1]++; uneven += n != before; before = n; }
#endif
  begun_ = refreshes_;
  begun_at_ = (uint32_t) esp_timer_get_time();
  return refreshed_at_;
}

// Before a round is drawn: the picture it goes into missed what changed in the round before.
void Tab5Screen::begin_() {
#if KOPPLO_SCREEN_TEST
  int64_t t0 = esp_timer_get_time();
  uint32_t from_begun = (uint32_t) t0 - begun_at_;
#endif
  if (!free_) xSemaphoreTake(refreshed_, pdMS_TO_TICKS(40));       // it may still be on the glass
#if KOPPLO_SCREEN_TEST
  waiting += esp_timer_get_time() - t0;
#endif
  if (stuck_) {                                        // no copying any more: draw everything, every time
    display->inv_areas[0] = {0, 0, lv_display_get_horizontal_resolution(display) - 1, lv_display_get_vertical_resolution(display) - 1};
    display->inv_area_joined[0] = 0;
    display->inv_p = 1;
  }
  lv_area_t page;
  int by = 0;
  bool moved = mover_.take(page, by);                  // may change what LVGL is about to draw
  moved_ = std::abs(by);
#if KOPPLO_SCREEN_TEST
  if (moved_) spent[0] += from_begun;
  step = (uint32_t) t0;
  first = true;
  waited = 0;
#endif
  now_.clear();
  for (uint32_t i = 0; i < display->inv_p; i++) if (!display->inv_area_joined[i]) now_.push_back(on_glass_(display->inv_areas[i]));
  if (moved) now_.push_back(on_glass_(page));
  for (const lv_area_t &x : before_)
    if (std::none_of(now_.begin(), now_.end(), [&x](const lv_area_t &n) { return n.x1 <= x.x1 && n.y1 <= x.y1 && n.x2 >= x.x2 && n.y2 >= x.y2; })) copy_(x, x);
  if (!moved) return;
  lv_area_t from = page, to = page;
  if (by > 0) { from.y1 += by; to.y2 -= by; } else { from.y2 += by; to.y1 -= by; }
  // What comes into view is drawn in whole tiles, so it reaches a few rows into what is moved. Leaving those
  // out here lets the drawing go on while the engine still moves the rest.
  lv_area_t both = page;
  int spare = by > 0 ? (to.y2 + 1) & 7 : -to.y1 & 7;
  if (by > 0) both.y1 = to.y2 + 1 - spare; else both.y2 = to.y1 - 1 + spare;
  lv_area_t drawn = on_glass_(both);
  if (spare && std::any_of(now_.begin(), now_.end() - 1, [&drawn](const lv_area_t &n) { return n.x1 <= drawn.x1 && n.y1 <= drawn.y1 && n.x2 >= drawn.x2 && n.y2 >= drawn.y2; })) {
    if (by > 0) { from.y2 -= spare; to.y2 -= spare; } else { from.y1 += spare; to.y1 += spare; }
  }
  copy_(on_glass_(from), on_glass_(to));
#if KOPPLO_SCREEN_TEST
  spend(1);
#endif
}

// Much slower than the engine, but it always works.
void Tab5Screen::turn_by_hand_(const lv_area_t &a, const uint8_t *strip) {
  auto *from = (const uint16_t *) strip;
  auto *to = (uint16_t *) glass_[1 - shown_];
  for (int y = a.y1; y <= a.y2; y++)
    for (int x = a.x1; x <= a.x2; x++) {
      lv_area_t p = on_glass_({x, y, x, y});
      to[p.y1 * W + p.x1] = *from++;
    }
  lv_area_t g = on_glass_(a);
  esp_cache_msync(to + g.y1 * W, lv_area_get_height(&g) * W * 2, ESP_CACHE_MSYNC_FLAG_DIR_C2M | ESP_CACHE_MSYNC_FLAG_UNALIGNED);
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
#if KOPPLO_SCREEN_TEST
  if (first) { spend(2); first = false; }
  uint32_t came = (uint32_t) esp_timer_get_time();
#endif
  // What is drawn goes over what was moved. The part that came into view is not touched by the move, so both go on at once.
#if KOPPLO_SCREEN_TEST
  uint32_t before_copy = (uint32_t) esp_timer_get_time();
#endif
  if (lv_area_is_on(&g, &copying_to_)) copied_all_();
#if KOPPLO_SCREEN_TEST
  if (moved_) for_copy += (uint32_t) esp_timer_get_time() - before_copy;
#endif
  turned_all_();
#if KOPPLO_SCREEN_TEST
  if (moved_) strips++;
  waited += (uint32_t) esp_timer_get_time() - came;
  step = (uint32_t) esp_timer_get_time();
#endif
  if (stuck_) turn_by_hand_(a, strip);
  else {
    turning_ = true;
    if (ESP_ERROR_CHECK_WITHOUT_ABORT(ppa_do_scale_rotate_mirror(turner_, &c)) != ESP_OK) { turning_ = false; spoilt_ = true; }
  }
  if (!last) return;                                   // LVGL waits before it needs this strip again
#if KOPPLO_SCREEN_TEST
  int64_t t0 = esp_timer_get_time();
#endif
  turned_all_();
  copied_all_();
#if KOPPLO_SCREEN_TEST
  spend(4);
#endif
  shown_ = 1 - shown_;
  esp_lcd_panel_draw_bitmap(panel_, 0, 0, W, H, glass_[shown_]);
  took_ = (uint32_t) esp_timer_get_time() - begun_at_;
  free_ = false;
  drew_ = true;
#if KOPPLO_SCREEN_TEST
  if (moved_) { counted++; spent[3] += waited; spent[5] += took_; }
#endif
  xSemaphoreTake(refreshed_, 0);                       // only a refresh from now on shows that the other one is free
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
  auto run = [this](const char *what, const lv_area_t &from, const lv_area_t &to) {
    int64_t t = esp_timer_get_time();
    for (int i = 0; i < 5; i++) { copy_(from, to); copied_all_(); }
    ESP_LOGI(TAG, "measured: %s: %d us", what, (int) ((esp_timer_get_time() - t) / 5));
  };
  run("copy the whole picture", {0, 0, W - 1, H - 1}, {0, 0, W - 1, H - 1});
  {
    esp_async_fbcpy_trans_desc_t c = {};
    c.src_buffer = glass_[shown_];
    c.dst_buffer = glass_[1 - shown_];
    c.src_buffer_size_x = c.dst_buffer_size_x = c.copy_size_x = W;
    c.src_buffer_size_y = c.dst_buffer_size_y = H;
    c.copy_size_y = H / 2;
    c.pixel_format_unique_id.color_type_id = LCD_COLOR_FMT_RGB565;
    static SemaphoreHandle_t both = xSemaphoreCreateCounting(2, 0);
    int64_t t = esp_timer_get_time();
    for (int i = 0; i < 5; i++) {
      for (int k = 0; k < 2; k++) {
        c.src_offset_y = c.dst_offset_y = k * H / 2;
        esp_async_fbcpy(copier_[k], &c, [](esp_async_fbcpy_handle_t, esp_async_fbcpy_event_data_t *, void *s) { BaseType_t w = pdFALSE; xSemaphoreGiveFromISR((SemaphoreHandle_t) s, &w); return w == pdTRUE; }, both);
      }
      for (int k = 0; k < 2; k++) xSemaphoreTake(both, pdMS_TO_TICKS(200));
      vTaskDelay(1);
    }
    ESP_LOGI(TAG, "measured: copy the whole picture in two halves at once: %d us (1 ms of it is a pause)", (int) ((esp_timer_get_time() - t) / 5));
    async_memcpy_config_t mc = ASYNC_MEMCPY_DEFAULT_CONFIG();
    mc.dma_burst_size = 128;
    async_memcpy_handle_t m = nullptr;
    esp_err_t e = esp_async_memcpy_install_gdma_axi(&mc, &m);
    t = esp_timer_get_time();
    for (int i = 0; i < 5 && e == ESP_OK; i++) {
      e = esp_async_memcpy(m, glass_[1 - shown_], glass_[shown_] + 24, PICTURE / 8, [](async_memcpy_handle_t, async_memcpy_event_t *, void *s) { BaseType_t w = pdFALSE; xSemaphoreGiveFromISR((SemaphoreHandle_t) s, &w); return w == pdTRUE; }, both);
      if (e == ESP_OK) xSemaphoreTake(both, pdMS_TO_TICKS(200));
    }
    ESP_LOGI(TAG, "measured: copy an eighth of the picture as one row, 12 dots along: %d us, %s", (int) ((esp_timer_get_time() - t) / 5), esp_err_to_name(e));
    if (m) esp_async_memcpy_uninstall(m);
  }
  for (int way = 0; way < 3; way++) {                  // a strip by itself; while the picture is copied; the same with the strips first
    hurry_(way == 2);
    int n = 0;
    int64_t t = esp_timer_get_time(), one = 0;
    for (int i = 0; i < 3; i++) {
      if (way) copy_({0, 0, W - 33, H - 1}, {0, 0, W - 33, H - 1});
      for (int k = 0; way ? copying_ && uxSemaphoreGetCount(copied_) == 0 : k < 5; k++, n++) {
        ppa_srm_oper_config_t c = {};
        c.in.buffer = strip_;
        c.in.pic_w = c.in.block_w = H;
        c.in.pic_h = c.in.block_h = 16;
        c.in.srm_cm = c.out.srm_cm = PPA_SRM_COLOR_MODE_RGB565;
        c.out.buffer = glass_[1 - shown_];
        c.out.buffer_size = PICTURE;
        c.out.pic_w = W;
        c.out.pic_h = H;
        c.out.block_offset_x = W - 16;
        c.rotation_angle = PPA_SRM_ROTATION_ANGLE_90;
        c.scale_x = c.scale_y = 1;
        c.mode = PPA_TRANS_MODE_NON_BLOCKING;
        c.user_data = turned_strip_;
        int64_t s = esp_timer_get_time();
        if (ppa_do_scale_rotate_mirror(turner_, &c) != ESP_OK) break;
        turning_ = true;
        turned_all_();
        one = std::max(one, esp_timer_get_time() - s);
      }
      copied_all_();
    }
    ESP_LOGI(TAG, "measured: %s: %d us a round, %d strips in it, the slowest strip %d us", way == 0 ? "strips by themselves" : way == 1 ? "strips during a copy" : "strips first, during a copy", (int) ((esp_timer_get_time() - t) / 3), n / 3, (int) one);
  }
  run("move 616x1280 by 12", {104, 0, W - 1, H - 1}, {92, 0, W - 13, H - 1});
  run("move 616x1280 by 7", {99, 0, W - 1, H - 1}, {92, 0, W - 8, H - 1});
  before_.assign(1, {0, 0, W - 1, H - 1});             // the picture behind is spoilt now
  auto draw = [this](const char *what, uint8_t *a, uint8_t *b, size_t size) {
    if (!a) return;
    lv_display_set_buffers(display, a, b, size, LV_DISPLAY_RENDER_MODE_PARTIAL);
    int64_t t = esp_timer_get_time();
    for (int i = 0; i < 5; i++) { lv_obj_invalidate(lv_screen_active()); lv_refr_now(display); }
    turned_all_();
    ESP_LOGI(TAG, "measured: draw everything, %s: %d us", what, (int) ((esp_timer_get_time() - t) / 5));
  };
  auto *more = (uint8_t *) heap_caps_aligned_alloc(128, STRIP, MALLOC_CAP_INTERNAL | MALLOC_CAP_DMA);
  auto *large = (uint8_t *) heap_caps_aligned_alloc(128, STRIP * 8, MALLOC_CAP_SPIRAM);
  draw("two strips of 8", strip_, strip_ + STRIP / 2, STRIP / 2);
  if (more) draw("two strips of 16", strip_, more, STRIP);
  draw("one strip of 128 in large memory", large, nullptr, STRIP * 8);
  draw("one strip of 16", strip_, nullptr, STRIP);
  free(more);
  free(large);
}
#endif

// Asking the chip takes two of the 17 ms a picture has, so a thread of its own does it. It asks seldom when
// nobody wants to know.
void Tab5Screen::feel_() {
  for (;;) {
    bool was = down_;
    read_finger_();
    if (down_) {
      px_ = std::min(px_, W - 1);
      py_ = std::min(py_, H - 1);
      if (!was) tapped_ = 1u << 31 | px_ << 16 | py_;
    }
    where_ = down_ ? 1u << 31 | px_ << 16 | py_ : 0;
    bool wanted = (uint32_t) (esp_timer_get_time() / 1000) - asked_at_ < 30;
    vTaskDelay(pdMS_TO_TICKS(down_ ? 6 : wanted ? 10 : 40));
  }
}

void Tab5Screen::read_finger_() {
  if (goodix_) {
    uint8_t s, b[4];
    if (ask_(0x814E, &s, 1) && s & 0x80) {             // otherwise nothing new: as it was
      down_ = (s & 0x0F) && ask_(0x8150, b, 4);
      if (down_) { px_ = b[0] | b[1] << 8; py_ = b[2] | b[3] << 8; }
      const uint8_t seen[] = {0x81, 0x4E, 0};
      i2c_master_transmit(finger_, seen, 3, 20);
    }
  } else {
    // Four bytes about the touches, then ten places of seven bytes. The chip wants the whole table read before it
    // writes the next one, and a finger does not always get the first place.
    uint8_t all[4 + 10 * 7];
    down_ = false;
    if (!ask_(0x0010, all, sizeof(all))) memset(all, 0, sizeof(all));
    for (const uint8_t *f = all + 4; f < all + sizeof(all) && !down_; f += 7) {
      if (!(f[0] & 0x80)) continue;
      down_ = true;
      px_ = (f[0] & 0x3F) << 8 | f[1];
      py_ = (f[2] & 0x3F) << 8 | f[3];
    }
  }
}

bool Tab5Screen::touch(int &x, int &y) {
#if KOPPLO_SCREEN_TEST == 1
  // A finger that opens a page and drags it up and down, slowly or fast.
  int64_t ms = esp_timer_get_time() / 1000 - since / 1000;
  int wide = lv_display_get_horizontal_resolution(display), high = lv_display_get_vertical_resolution(display);
  if (!since || ms < 200) return false;
  if (ms < 1000) { const int at[] = {75, 190, 370, 905, 370}; x = at[page]; y = 46; return ms < 320; }
  if (page == 4 && ms < 2000) { x = wide - 150; y = 130; return ms > 1200 && ms < 1320; }     // "Add integration"
  int time = speed ? 170 : 520, round = ms / (time + 180), at = ms % (time + 180);
  x = wide / 4;
  y = round % 4 < 2 ? high - 60 - at * (high - 200) / time : 140 + at * (high - 200) / time;
  return at < time;
#endif
  asked_at_ = (uint32_t) (esp_timer_get_time() / 1000);
  uint32_t last = where_, tapped = tapped_.exchange(0);
  if (!last) last = tapped;                                // it came and went since the last time
  if (!last) return false;
  int px = last >> 16 & 0x7FFF, py = last & 0xFFFF;
  if (!felt_) { felt_ = true; ESP_LOGI(TAG, "first touch, at %d,%d on the glass", px, py); }
  switch (turned_) {
    case 90: x = py; y = W - 1 - px; break;
    case 180: x = W - 1 - px; y = H - 1 - py; break;
    case 270: x = H - 1 - py; y = px; break;
    default: x = px; y = py;
  }
  return true;
}

#if KOPPLO_SCREEN_TEST
// Only in a build for looking at the touch chip: what it says every second, first as always, then slower, then started afresh.
void Tab5Screen::try_touch() {
  static int64_t told = 0;
  static int part = 0, reads = 0, bad = 0;
  int64_t now = esp_timer_get_time();
  auto bus = (i2c_master_bus_handle_t) board_i2c();
  auto device = [bus](uint8_t address, int speed) {
    i2c_device_config_t d = {};
    d.dev_addr_length = I2C_ADDR_BIT_LEN_7;
    d.device_address = address;
    d.scl_speed_hz = speed;
    i2c_master_dev_handle_t h = nullptr;
    i2c_master_bus_add_device(bus, &d, &h);
    return h;
  };
  int next = felt_ ? part : now < 60000000 ? 0 : now < 120000000 ? 1 : 2;
  if (next != part) {
    part = next;
    if (part == 1) finger_ = device(0x55, 100000);
    if (part == 2) {
      auto x = device(0x43, 100000);
      const uint8_t low[] = {0x05, 0x10}, high[] = {0x05, 0x30};
      i2c_master_transmit(x, low, 2, 50);
      vTaskDelay(pdMS_TO_TICKS(10));
      i2c_master_transmit(x, high, 2, 50);
      vTaskDelay(pdMS_TO_TICKS(100));
    }
  }
  uint8_t t[12];
  reads++;
  if (!ask_(0x0010, t, sizeof(t))) bad++;
  static uint8_t before[12];
  bool other = memcmp(t, before, sizeof(t));
  if (now - told < 1000000 && !other) return;
  if (other && now - told < 50000) return;
  memcpy(before, t, sizeof(t));
  told = now;
  uint8_t i[16] = {};
  bool ok = ask_(0x0000, i, sizeof(i));
  ESP_LOGI(TAG, "touch part %d, %d reads %d bad, info %d:%02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x %02x table:%02x %02x %02x %02x | %02x %02x %02x %02x %02x %02x %02x | %02x",
           part, reads, bad, ok, i[0], i[1], i[2], i[3], i[4], i[5], i[6], i[7], i[8], i[9], i[10], i[11], i[12], i[13], i[14], i[15], t[0], t[1], t[2], t[3], t[4], t[5], t[6], t[7], t[8], t[9], t[10], t[11]);
}

// Only in a build for measuring: moves the page up and down for some seconds and tells how it went.
static bool measure(Screen &screen, Tab5Screen &board) {
  static int64_t begin = 0, told = 0, drawing = 0, longest = 0;
  static int part = -1;
  int64_t now = esp_timer_get_time();
  if (!begin) begin = told = now;
  if (part >= 10) return false;
  static bool tried = false;
  if (!tried && now - begin > 15000000) { tried = true; board.try_parts(); told = esp_timer_get_time(); }
  lv_display_trigger_activity(board.display);
  static int64_t last = 0, moved = 0, gap = 0, seen = 0;   // only while something moves
  static int pictures = 0;
  bool moving = screen.moving();
  int64_t t = esp_timer_get_time();
  int before = board.rounds;
  uint32_t wait = screen.loop();
  t = esp_timer_get_time() - t;
  drawing += t;
  if (board.rounds != before) longest = std::max(longest, t);
  now = esp_timer_get_time();
  if (moving && screen.moving()) {
    moved += now - last;
    if (board.rounds != before) { pictures++; if (seen) gap = std::max(gap, now - seen); seen = now; }
  } else {
    seen = 0;
  }
  last = now;
  if (t > 100000) ESP_LOGI(TAG, "measured: held up for %d ms: %u asking, %u building the page, %u drawing it", (int) (t / 1000), (unsigned) screen.spent[0], (unsigned) screen.spent[1], (unsigned) screen.spent[2]);
  if (tried && now - told > 5000000) {
    static const char *const pages[] = {"home", "history", "integrations", "settings", "adding one"}, *const speeds[] = {"slow", "fast"};
    if (part >= 0) {
      int n = std::max(1, board.rounds);
      ESP_LOGI(TAG, "measured: %s, %s: %.1f pictures/s, each %d us (longest %d), %d us copying, %d us waiting; fast %u KB (least %u), large %u KB, stack %u, %s",
               pages[part / 2], speeds[part % 2], board.rounds * 1e6 / (now - told), (int) (drawing / n), (int) longest, (int) (board.copying / n), (int) (board.waiting / n), (unsigned) heap_caps_get_free_size(MALLOC_CAP_INTERNAL) / 1024,
               (unsigned) heap_caps_get_minimum_free_size(MALLOC_CAP_INTERNAL) / 1024, (unsigned) heap_caps_get_free_size(MALLOC_CAP_SPIRAM) / 1024, (unsigned) uxTaskGetStackHighWaterMark(nullptr), board_load().substr(0, 20).c_str());
      auto mean = [&board](int i) { return (int) (board.spent[i] / std::max(1, board.counted)); };
      ESP_LOGI(TAG, "measured: while moving: %.1f pictures/s, longest between two %d ms; shown for 1 refresh %d, 2: %d, 3: %d, 4: %d, more: %d; pace changed %d times; reach %d rows; us each: scroll %d, begin %d, first strip %d, strips waiting %d (%d of it for the copy), end %d, all %d; %d strips", pictures * 1e6 / std::max<int64_t>(1, moved), (int) (gap / 1000),
               board.took[0], board.took[1], board.took[2], board.took[3], board.took[4], board.uneven, board.reach(), mean(0), mean(1), mean(2), mean(3), (int) (board.for_copy / std::max(1, board.counted)), mean(4), mean(5), board.strips / std::max(1, board.counted));
    }
    part++;
    board.page = part / 2 % 5;
    board.speed = part % 2 > 0;
    board.since = now;
    board.rounds = 0;
    memset(board.spent, 0, sizeof(board.spent));
    board.counted = board.strips = 0;
    board.for_copy = 0;
    drawing = board.copying = board.waiting = longest = 0;
    moved = gap = seen = pictures = board.uneven = 0;
    memset(board.took, 0, sizeof(board.took));
    told = now;
  }
  vTaskDelay(pdMS_TO_TICKS(std::min<uint32_t>(wait, 100)));   // as the real loop does
  return true;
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
#if KOPPLO_SCREEN_TEST == 1
  screen.look_only = true;                             // the pretended finger must not reach the heat pump
#endif
  screen.start(board.display);
  hub.core.post([&hub] { hub.api.use_screen = [](const ScreenSettings &s) { screen.use(s); }; });
  for (bool well = false; ; ) {
    if (!well && esp_timer_get_time() > 30000000) { well = true; note(0); }
#if KOPPLO_SCREEN_TEST == 2
    board.try_touch();
#elif KOPPLO_SCREEN_TEST
    if (measure(screen, board)) continue;
#endif
    if (board.spoilt()) lv_obj_invalidate(lv_screen_active());
    vTaskDelay(pdMS_TO_TICKS(std::min<uint32_t>(screen.loop(), 100)));   // whatever it says, a finger is noticed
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
