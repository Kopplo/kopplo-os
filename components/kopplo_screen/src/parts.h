// What the parts of the screen share: colours, sizes and small helpers. Only for this folder.
#pragma once
#include <algorithm>
#include <cmath>
#include <ctime>
#include <initializer_list>
#include <string>
#include "kopplo/screen.h"

namespace kopplo {

// The colours of the web page's dark side.
static constexpr uint32_t BG = 0x111417, CARD = 0x1C2126, TEXT = 0xE8EAED, DIM = 0x9AA5B1, LINE = 0x2D343B, MAIN = 0x3BC9DB, ON_MAIN = 0x06232A,
                          BAD = 0xFF8787, OK = 0x69DB7C, WARN = 0xFFC078;
static constexpr uint32_t COLORS[] = {0x338CED, 0xE76624, 0x00A888, 0xD28E05, 0xE24D8B, 0x0AAC23, 0x9887EF, 0xEB6263};     // of curves, as on the web page
static constexpr int GAP = 20, PAD = 24, HEADER = 92, MENU = 88;
inline uint32_t color_of(char look) { return look == 'd' ? DIM : look == 'o' ? OK : look == 'w' ? WARN : look == 'b' ? BAD : TEXT; }

inline std::string fill(std::string s, std::initializer_list<std::string> with) {
  int n = 0;
  for (const std::string &x : with) {
    std::string mark = "{" + std::to_string(n++) + "}";
    size_t i = s.find(mark);
    if (i != std::string::npos) s.replace(i, 3, x);
  }
  return s;
}
inline std::string fill(std::string s, const std::string &a) { return fill(std::move(s), {a}); }

std::string country_name(const std::string &code);
std::string country_rows(const std::function<std::string(const std::string &code, const std::string &name)> &row);

// A row of buttons that takes no more room than they need, or begins at the left.
inline void to_the_left(lv_obj_t *row) { lv_obj_set_flex_align(row, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER); }
inline void as_wide_as_needed(lv_obj_t *row) { lv_obj_set_width(row, LV_SIZE_CONTENT); to_the_left(row); }
inline void card_look(lv_obj_t *o) {
  lv_obj_set_style_bg_color(o, lv_color_hex(CARD), 0);
  lv_obj_set_style_bg_opa(o, LV_OPA_COVER, 0);
  lv_obj_set_style_radius(o, 20, 0);
  lv_obj_set_style_pad_all(o, PAD, 0);
}
inline void choose_look(lv_obj_t *d, const lv_font_t *font) {
  auto dark = [font](lv_obj_t *o, uint32_t color) {
    lv_obj_set_style_text_font(o, font, 0);
    lv_obj_set_style_text_color(o, lv_color_hex(TEXT), 0);
    lv_obj_set_style_bg_color(o, lv_color_hex(color), 0);
    lv_obj_set_style_border_width(o, 0, 0);
    lv_obj_set_style_radius(o, 14, 0);
    lv_obj_set_style_shadow_width(o, 0, 0);
  };
  dark(d, LINE);
  lv_dropdown_set_symbol(d, "▼");
  lv_obj_t *list = lv_dropdown_get_list(d);
  dark(list, LINE);
  lv_obj_set_style_text_line_space(list, 34, 0);
  lv_obj_set_style_max_height(list, 460, 0);
  lv_obj_set_style_bg_color(list, lv_color_hex(MAIN), (lv_style_selector_t) LV_PART_SELECTED | (lv_style_selector_t) LV_STATE_CHECKED);
  lv_obj_set_style_text_color(list, lv_color_hex(ON_MAIN), (lv_style_selector_t) LV_PART_SELECTED | (lv_style_selector_t) LV_STATE_CHECKED);
}
inline void switch_look(lv_obj_t *s) {
  lv_obj_set_size(s, 92, 52);
  lv_obj_set_style_bg_color(s, lv_color_hex(LINE), 0);
  lv_obj_set_style_bg_color(s, lv_color_hex(MAIN), (lv_style_selector_t) LV_PART_INDICATOR | (lv_style_selector_t) LV_STATE_CHECKED);
  lv_obj_set_ext_click_area(s, 14);
}

inline lv_obj_t *qr(lv_obj_t *parent, const std::string &s, int size) {
  lv_obj_t *q = lv_qrcode_create(parent);
  lv_qrcode_set_size(q, size);
  lv_qrcode_set_dark_color(q, lv_color_hex(0));
  lv_qrcode_set_light_color(q, lv_color_hex(0xFFFFFF));
  lv_qrcode_set_quiet_zone(q, true);
  lv_qrcode_update(q, s.data(), s.size());
  return q;
}

// At the start of a drag the finger is on something as well, and drawing for that would hold up the page.
inline bool finger_stays() {
  static uint32_t since;
  static lv_point_t at;
  lv_indev_t *i = lv_indev_active();
  lv_point_t p;
  lv_indev_get_point(i, &p);
  uint32_t now = lv_tick_get();
  static uint32_t last;
  if (now - last > 100) { since = now; at = p; }       // a new touch
  last = now;
  if (std::abs(p.x - at.x) > 10) since = 0;            // along the curve: that is asking too
  return now - since > 150 && !lv_indev_get_scroll_obj(i);
}
inline std::string plain(double v) {
  char b[24];
  snprintf(b, sizeof(b), std::fabs(v) >= 100 ? "%.0f" : "%.2f", std::fabs(v) < .005 ? 0 : v);
  return b;
}
inline std::string plain_number(double v) { char b[32]; snprintf(b, sizeof(b), "%.10g", v); return b; }
inline std::string hour_text(int64_t t, bool h12, bool minutes) {
  time_t x = (time_t) t;
  tm l;
  localtime_r(&x, &l);
  char b[16];
  if (h12) strftime(b, sizeof(b), minutes ? "%I:%M %p" : "%I %p", &l); else strftime(b, sizeof(b), minutes ? "%H:%M" : "%H", &l);
  return b[0] == '0' && h12 ? b + 1 : b;
}

}  // namespace kopplo
