// How a page goes on moving after the finger has let go: as far as the finger's speed carries it, slower
// and slower, and softly back when it went past the end. LVGL's own way counts steps, so it depends on
// how fast pictures are drawn; this one goes by the clock.
#pragma once
#include "lvgl.h"

namespace kopplo {

class Glide {
 public:
  void start(lv_indev_t *finger) { finger_ = finger; }
  // Right after the finger was read. True: something moves or can move at once, so the next picture should come soon.
  // `now` is the time of the next picture in us, `y` where the finger is, `reach` the most rows to move at once.
  bool step(uint32_t now, int y, int reach);

 private:
  void watch_(lv_obj_t *page);
  void let_go_(lv_obj_t *page);
  float speed_() const;
  struct Point { uint32_t at; int y; };
  static constexpr int KEPT = 16;
  lv_indev_t *finger_{nullptr};
  lv_obj_t *page_{nullptr};                            // the one that glides
  bool down_{false};
  int held_at_{0};                                     // where the page was under the finger
  Point points_[KEPT]{};                               // where the finger was lately
  int next_{0}, many_{0};
  float place_{0}, speed_now_{0};                      // dots, dots a second
  uint32_t at_{0};
};

}  // namespace kopplo
