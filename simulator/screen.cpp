// The hub's own screen in the simulator: the same code, drawn into memory instead of on glass.
#include <algorithm>
#include <chrono>
#include <cstring>
#include <mutex>
#include <thread>
#include "kopplo/screen.h"
#include "screen_sim.h"
#include "src/core/lv_refr_private.h"
using namespace kopplo;

static constexpr int LONG_SIDE = 1280, SHORT_SIDE = 720;
static uint16_t pixels[LONG_SIDE * SHORT_SIDE], strip[LONG_SIDE * 24];
static std::mutex mu;                                  // guards the finger, and LVGL while the picture is copied
static int finger_x, finger_y, light;
static bool down;
static lv_display_t *display;

struct PcScreen : ScreenBoard {
  void backlight(int percent) override { light = percent; }
  void rotate(int degrees) override {
    int w = degrees % 180 ? LONG_SIDE : SHORT_SIDE;
    lv_display_set_resolution(display, w, LONG_SIDE + SHORT_SIDE - w);
    lv_display_set_buffers(display, strip, nullptr, sizeof(strip), LV_DISPLAY_RENDER_MODE_PARTIAL);
  }
  bool touch(int &x, int &y) override { if (down) { x = finger_x; y = finger_y; } return down; }
};

void screen_start(Core &core, Api &api, const char *languages) {
  static std::string words = languages;
  static PcScreen board;
  static Mover mover;
  static Screen screen(core, api, board);
  screen.languages = words.c_str();
  api.use_screen = [](const ScreenSettings &s) { screen.use(s); };
  std::thread([] {
    lv_init();
    lv_tick_set_cb([] { return (uint32_t) std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count(); });
    display = lv_display_create(LONG_SIDE, SHORT_SIDE);
    lv_display_set_buffers(display, strip, nullptr, sizeof(strip), LV_DISPLAY_RENDER_MODE_PARTIAL);
    lv_display_set_flush_cb(display, [](lv_display_t *d, const lv_area_t *a, uint8_t *from) {
      int w = lv_area_get_width(a), all = lv_display_get_horizontal_resolution(d);
      for (int y = a->y1; y <= a->y2; y++, from += w * 2) memcpy(pixels + y * all + a->x1, from, w * 2);
      lv_display_flush_ready(d);
    });
    board.mover = &mover;
    mover.start(display);
    lv_display_add_event_cb(display, [](lv_event_t *) {
      lv_area_t a;
      int by;
      if (!mover.take(a, by)) return;
      int all = lv_display_get_horizontal_resolution(display), rows = lv_area_get_height(&a) - std::abs(by);
      memmove(pixels + (a.y1 + std::max(0, -by)) * all, pixels + (a.y1 + std::max(0, by)) * all, rows * all * 2);
    }, LV_EVENT_RENDER_START, nullptr);
    screen.start(display);
    for (;;) {
      uint32_t wait;
      { std::lock_guard<std::mutex> l(mu); wait = screen.loop(); }
      std::this_thread::sleep_for(std::chrono::milliseconds(std::max<uint32_t>(wait, 8)));
    }
  }).detach();
}
void screen_touch(bool on, int x, int y) { std::lock_guard<std::mutex> l(mu); down = on; finger_x = x; finger_y = y; }
// Draws everything afresh and says how many dots differ: 0, unless moving the picture went wrong.
int screen_check() {
  std::lock_guard<std::mutex> l(mu);
  lv_refr_now(display);
  static uint16_t was[LONG_SIDE * SHORT_SIDE];
  memcpy(was, pixels, sizeof(was));
  lv_obj_invalidate(lv_screen_active());
  lv_display_refr_timer(lv_display_get_refr_timer(display));     // not lv_refr_now: that lets animations go on
  int n = 0;
  for (size_t i = 0; i < LONG_SIDE * SHORT_SIDE; i++) n += was[i] != pixels[i];
  return n;
}
std::string screen_picture(int &width, int &height, int &backlight) {
  std::lock_guard<std::mutex> l(mu);
  width = lv_display_get_horizontal_resolution(display);
  height = lv_display_get_vertical_resolution(display);
  backlight = light;
  return std::string((const char *) pixels, sizeof(pixels));
}
