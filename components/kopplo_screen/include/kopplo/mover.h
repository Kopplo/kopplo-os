// When a page is scrolled, nearly everything on it is already on the glass, a little higher or lower.
// This turns "draw the whole page again" into "move the picture and draw the edge that came into view".
#pragma once
#include "lvgl.h"

namespace kopplo {

class Mover {
 public:
  void start(lv_display_t *display);
  // The object that fills its part of the screen and scrolls up and down; nothing may lie over it.
  // It forgets it by itself when it is deleted.
  void watch(lv_obj_t *page);
  // For the board, at LV_EVENT_RENDER_START. True: take `area` from the picture that is shown now, but
  // from `by` rows further down (negative: further up), as far as there is any. LVGL draws the rest.
  bool take(lv_area_t &area, int &by);
  // Areas are drawn in whole tiles of 16 x 8. The ESP32-P4's picture engine can hang on a rest of less than 96 pixels.
  static void whole_tiles(lv_area_t &a);

 private:
  lv_display_t *display_{nullptr};
  lv_obj_t *page_{nullptr};
  int32_t shown_at_{0};                                // where it was scrolled to in the last picture
  int32_t farthest_{0};                                // how far away from there it has been since
  bool expect_{false}, other_{false}, whole_{false};
};

}  // namespace kopplo
