#include "kopplo/mover.h"
#include <algorithm>
#include <cstdlib>
#include "src/display/lv_display_private.h"
#include "src/misc/lv_area_private.h"

namespace kopplo {

void Mover::start(lv_display_t *display) {
  display_ = display;
  lv_display_add_event_cb(display, [](lv_event_t *e) {
    Mover &m = *(Mover *) lv_event_get_user_data(e);
    auto *area = (lv_area_t *) lv_event_get_param(e);
    if (!m.page_ || !area) return;
    if (!m.expect_) {                                  // something on the page changed by itself
      lv_area_t page;
      lv_obj_get_coords(m.page_, &page);
      m.other_ = m.other_ || lv_area_is_on(area, &page);
      return;
    }
    m.expect_ = false;                                 // LVGL asks for the whole page right after it has scrolled
    int by = lv_obj_get_scroll_y(m.page_) - m.shown_at_, height = lv_obj_get_height(m.page_);
    m.farthest_ = std::max<int32_t>(m.farthest_, std::abs(by));
    if (m.whole_ || std::abs(by) > height * 3 / 4 || lv_obj_get_child_count(lv_layer_top()) || lv_obj_get_screen(m.page_) != lv_screen_active()) { m.whole_ = true; return; }
    lv_obj_get_coords(m.page_, area);
    // Never nothing, so that a round is drawn at all.
    if (by >= 0) area->y1 = area->y2 + 1 - std::max(1, by); else area->y2 = area->y1 - 1 - by;
  }, LV_EVENT_INVALIDATE_AREA, this);
  lv_display_add_event_cb(display, [](lv_event_t *e) {
    if (auto *area = (lv_area_t *) lv_event_get_param(e)) whole_tiles(*area);
  }, LV_EVENT_INVALIDATE_AREA, nullptr);
}

void Mover::whole_tiles(lv_area_t &a) {
  a.x1 &= ~15; a.x2 |= 15;
  a.y1 &= ~7; a.y2 |= 7;
}

void Mover::watch(lv_obj_t *page) {
  lv_obj_remove_event_cb_with_user_data(page, nullptr, this);    // it may have been watched before
  page_ = page;
  shown_at_ = lv_obj_get_scroll_y(page);
  expect_ = false;
  whole_ = true;                                       // it has not been on the glass yet
  lv_obj_set_scrollbar_mode(page, LV_SCROLLBAR_MODE_OFF);        // it would be moved along
  lv_obj_add_event_cb(page, [](lv_event_t *e) { ((Mover *) lv_event_get_user_data(e))->expect_ = true; }, LV_EVENT_SCROLL, this);
  lv_obj_add_event_cb(page, [](lv_event_t *e) {
    Mover &m = *(Mover *) lv_event_get_user_data(e);
    if (m.page_ == lv_event_get_target(e)) m.page_ = nullptr;
  }, LV_EVENT_DELETE, this);
}

bool Mover::take(lv_area_t &area, int &by) {
  if (!page_) return false;
  by = lv_obj_get_scroll_y(page_) - shown_at_;
  shown_at_ += by;
  bool whole = whole_, other = other_;
  int reach = farthest_ + std::abs(by);
  whole_ = expect_ = other_ = false;
  farthest_ = 0;
  if (!reach || whole) return false;
  lv_obj_get_coords(page_, &area);
  lv_area_t all = {0, 0, lv_display_get_horizontal_resolution(display_) - 1, lv_display_get_vertical_resolution(display_) - 1};
  // It moved while nothing was drawn, or the picture was turned: there is nothing to reuse, and moving it could reach outside the memory.
  if (std::abs(by) > lv_area_get_height(&area) * 3 / 4 || !lv_area_is_in(&area, &all, 0)) {
    for (uint32_t i = 0; i < display_->inv_p; i++) if (!display_->inv_area_joined[i]) { display_->inv_areas[i] = all; break; }
    return false;
  }
  for (uint32_t i = 0; i < display_->inv_p; i++) if (!display_->inv_area_joined[i] && lv_area_is_in(&area, &display_->inv_areas[i], 0)) return false;
  // What changed on the page as well may be meant for where it was before the page moved.
  for (uint32_t i = 0; other && i < display_->inv_p; i++) {
    lv_area_t &a = display_->inv_areas[i], both;
    if (display_->inv_area_joined[i] || !lv_area_intersect(&both, &a, &area)) continue;
    a.y1 = std::min(a.y1, std::max(area.y1, both.y1 - reach));
    a.y2 = std::max(a.y2, std::min(area.y2, both.y2 + reach));
    whole_tiles(a);
  }
  return by != 0;
}

}  // namespace kopplo
