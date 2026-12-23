// The hub's own screen in the simulator: the same code, drawn into memory instead of on glass.
#include <chrono>
#include <mutex>
#include <thread>
#include "kopplo/screen.h"
#include "screen_sim.h"
using namespace kopplo;

static constexpr int LONG_SIDE = 1280, SHORT_SIDE = 720;
static uint16_t pixels[LONG_SIDE * SHORT_SIDE];
static std::mutex mu;                                  // guards the finger, and LVGL while the picture is copied
static int finger_x, finger_y, light;
static bool down;
static lv_display_t *display;

struct PcScreen : ScreenBoard {
  void backlight(int percent) override { light = percent; }
  void rotate(int degrees) override {
    int w = degrees % 180 ? LONG_SIDE : SHORT_SIDE;
    lv_display_set_resolution(display, w, LONG_SIDE + SHORT_SIDE - w);
    lv_display_set_buffers(display, pixels, nullptr, sizeof(pixels), LV_DISPLAY_RENDER_MODE_DIRECT);
  }
  bool touch(int &x, int &y) override { if (down) { x = finger_x; y = finger_y; } return down; }
};

void screen_start(Core &core, Api &api, const char *languages) {
  static std::string words = languages;
  static PcScreen board;
  static Screen screen(core, api, board);
  screen.languages = words.c_str();
  api.use_screen = [](const ScreenSettings &s) { screen.use(s); };
  std::thread([] {
    lv_init();
    lv_tick_set_cb([] { return (uint32_t) std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count(); });
    display = lv_display_create(LONG_SIDE, SHORT_SIDE);
    lv_display_set_buffers(display, pixels, nullptr, sizeof(pixels), LV_DISPLAY_RENDER_MODE_DIRECT);
    lv_display_set_flush_cb(display, [](lv_display_t *d, const lv_area_t *, uint8_t *) { lv_display_flush_ready(d); });
    screen.start(display);
    for (;;) {
      uint32_t wait;
      { std::lock_guard<std::mutex> l(mu); wait = screen.loop(); }
      std::this_thread::sleep_for(std::chrono::milliseconds(wait));
    }
  }).detach();
}
void screen_touch(bool on, int x, int y) { std::lock_guard<std::mutex> l(mu); down = on; finger_x = x; finger_y = y; }
std::string screen_picture(int &width, int &height, int &backlight) {
  std::lock_guard<std::mutex> l(mu);
  width = lv_display_get_horizontal_resolution(display);
  height = lv_display_get_vertical_resolution(display);
  backlight = light;
  return std::string((const char *) pixels, sizeof(pixels));
}
