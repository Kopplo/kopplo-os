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
  bool step();

 private:
  void watch_(lv_obj_t *page);
  void let_go_(lv_obj_t *page);
  float speed_() const;
  struct Point { uint32_t at; int y; };
  static constexpr int KEPT = 16;
  lv_indev_t *finger_{nullptr};
  lv_obj_t *page_{nullptr};                            // the one that glides
  bool down_{false};
  Point points_[KEPT]{};                               // where the finger was lately
  int next_{0}, many_{0};
  float place_{0}, speed_now_{0};                      // dots, dots a second
  uint32_t at_{0};
};

}  // namespace kopplo
