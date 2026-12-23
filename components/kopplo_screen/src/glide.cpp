#include "kopplo/glide.h"
#include <algorithm>
#include <cmath>
#include "src/core/lv_obj_scroll_private.h"
#include "src/indev/lv_indev_private.h"

namespace kopplo {

static constexpr float SLOWER = 2.0f;                  // a second: what is left of the speed after 1 s is e^-2, much as on a phone
static constexpr float SPRING = 14.0f;                 // how fast it comes back from beyond the end
static constexpr float FASTEST = 7000, STILL = 12;     // dots a second

static int page_end(lv_obj_t *p) { return std::max<int>(0, lv_obj_get_scroll_y(p) + lv_obj_get_scroll_bottom(p)); }
static void gone(lv_event_t *e) { *(lv_obj_t **) lv_event_get_user_data(e) = nullptr; }

void Glide::watch_(lv_obj_t *page) {
  if (page_) lv_obj_remove_event_cb_with_user_data(page_, gone, &page_);
  page_ = page;
  if (page_) lv_obj_add_event_cb(page_, gone, LV_EVENT_DELETE, &page_);
}

// From the last tenth of a second. A finger that stood still before it was lifted throws nothing.
float Glide::speed_() const {
  if (many_ < 2) return 0;
  const Point &last = points_[(next_ + KEPT - 1) % KEPT];
  const Point *first = &last;
  uint32_t moved = last.at;
  for (int i = 2; i <= many_; i++) {
    const Point &p = points_[(next_ + KEPT - i) % KEPT];
    if (last.at - p.at > 100000) break;
    if (first->y == last.y) moved = p.at;              // how long it has been where it is
    first = &p;
  }
  if (first->at == last.at || last.at - moved > 60000) return 0;
  return std::clamp((first->y - last.y) * 1e6f / (last.at - first->at), -FASTEST, FASTEST);
}

void Glide::let_go_(lv_obj_t *page) {
  // LVGL has just begun its own way of going on, with a jump as far as five pictures. Back to where the finger left it.
  lv_anim_delete(finger_, nullptr);
  finger_->scroll_throw_anim = nullptr;
  lv_obj_stop_scroll_anim(page);
  finger_->pointer.scroll_throw_vect = {0, 0};
  finger_->pointer.scroll_obj = nullptr;
  finger_->pointer.scroll_dir = LV_DIR_NONE;
  watch_(page);
  place_ = held_at_;
  speed_now_ = speed_();
  if (place_ < 0 || place_ > page_end(page)) speed_now_ /= 4;      // it followed the finger that much slower out there
}

bool Glide::step(uint32_t now, int y, int reach) {
  if (!finger_) return false;
  bool down = lv_indev_get_state(finger_) == LV_INDEV_STATE_PRESSED;
  if (down) {
    if (!down_) {
      many_ = 0;
      // A finger on a page that is moving holds it. It is not meant for the button that happens to be there.
      lv_obj_t *under = finger_->pointer.act_obj;
      while (under && under != page_) under = lv_obj_get_parent(under);
      if (under && std::fabs(speed_now_) > 60) {
        finger_->pointer.scroll_obj = page_;
        finger_->pointer.scroll_dir = LV_DIR_VER;
        lv_obj_remove_state(finger_->pointer.act_obj, LV_STATE_PRESSED);
      }
      watch_(nullptr);
    }
    points_[next_] = {now, y};
    at_ = now;
    next_ = (next_ + 1) % KEPT;
    many_ = std::min(many_ + 1, KEPT);
    down_ = true;
    if (finger_->pointer.scroll_obj) held_at_ = lv_obj_get_scroll_y(finger_->pointer.scroll_obj);
    return true;
  }
  if (down_) {
    down_ = false;
    lv_obj_t *page = finger_->pointer.scroll_obj;
    if (page && finger_->pointer.scroll_dir == LV_DIR_VER && lv_obj_get_scroll_snap_y(page) == LV_SCROLL_SNAP_NONE) let_go_(page);
  }
  if (!page_) return false;

  float t = std::min<int32_t>(now - at_, 100000) / 1e6f, end = page_end(page_), before = place_;
  if (t <= 0) return true;
  at_ = now;
  float beyond = place_ < 0 ? place_ : place_ > end ? place_ - end : 0;
  bool still;
  if (beyond != 0) {                                   // a spring that does not swing
    float pull = speed_now_ + SPRING * beyond, left = std::exp(-SPRING * t), x = (beyond + pull * t) * left;
    speed_now_ = (pull - SPRING * (beyond + pull * t)) * left;
    still = std::fabs(x) < 0.6f || (x > 0) != (beyond > 0);
    place_ = still ? (beyond < 0 ? 0 : end) : place_ - beyond + x;
  } else {
    float left = std::exp(-SLOWER * t);
    place_ += speed_now_ * (1 - left) / SLOWER;
    speed_now_ *= left;
    still = std::fabs(speed_now_) < STILL && place_ >= 0 && place_ <= end;
  }
  // More than can be drawn in time: slower, but even.
  if (std::fabs(place_ - before) > reach && !still) {
    place_ = before + (place_ > before ? reach : -reach);
    if (beyond == 0) speed_now_ = (place_ - before) / t;
  }
  int by = (int) std::lround(place_) - lv_obj_get_scroll_y(page_);
  lv_obj_t *page = page_;
  if (still) { speed_now_ = 0; watch_(nullptr); }
  if (by) lv_obj_scroll_by_raw(page, 0, -by);
  return !still;
}

}  // namespace kopplo
