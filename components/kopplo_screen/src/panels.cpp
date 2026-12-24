// Panels: whole screens on top of the page, each with a title, a way back and at most one main button.
// Here too: the keyboard, lists to choose from, and questions to the hub, which are the same calls the web page makes.
#include <cstring>
#include "parts.h"

namespace kopplo {

// ---------------------------------------------------------------- questions to the hub
void Screen::later_(uint32_t panel, std::function<void()> fn) {
  std::lock_guard<std::mutex> l(mu_);
  inbox_.push_back({panel, std::move(fn)});
}
void Screen::ask_core_(std::function<std::function<void()>()> job) {
  uint32_t panel = panels_.empty() ? 0 : panels_.back()->number;
  core_.post([this, panel, job = std::move(job)] {
    try { if (auto fn = job()) later_(panel, std::move(fn)); } catch (const std::exception &) { core_.log('W', "screen", "Not enough memory"); }
  });
}
ApiResponse Screen::api_on_the_core_(const std::string &method, const std::string &path, const std::string &body) {
  ApiRequest r;
  r.method = method;
  r.path = path;
  r.body = body;
  r.on_screen = true;
  return api_.handle(r);
}
void Screen::call_(const std::string &method, const std::string &path, const std::string &body, Answer done) {
  if (look_only && method != "GET") return;
  ask_core_([this, method, path, body, done = std::move(done)]() -> std::function<void()> {
    auto a = std::make_shared<ApiResponse>(api_on_the_core_(method, path, body));
    return [a, done] { JsonDocument d; deserializeJson(d, a->body); done(a->status, d); };
  });
}
void Screen::send_(const std::string &method, const std::string &path, const std::string &body, std::function<void()> then) {
  call_(method, path, body, [this, then = std::move(then)](int status, JsonDocument &d) {
    asked_ = 0;
    if (status == 200) then(); else wrong_(t_(d["error"] | "It did not work"));
  });
}
void Screen::do_inbox_() {
  std::vector<std::pair<uint32_t, std::function<void()>>> all;
  { std::lock_guard<std::mutex> l(mu_); all.swap(inbox_); }
  for (auto &x : all) if (!x.first || panel_at_(x.first)) x.second();          // for a panel that is gone nobody waits
  if (panels_.empty()) return;
  Panel &p = *panels_.back();
  if (p.again && lv_tick_get() - p.at >= p.pace) { p.at = lv_tick_get(); auto again = p.again; again(); }
}

// ---------------------------------------------------------------- panels
Screen::Panel *Screen::panel_at_(uint32_t number) {
  for (auto &p : panels_) if (p->number == number) return p.get();
  return nullptr;
}
Screen::Panel &Screen::panel_(const std::string &title, bool instead, const char *leave) {
  std::unique_ptr<Panel> old;
  if (panels_.empty()) base_ = lv_screen_active();
  else if (instead) { old = std::move(panels_.back()); panels_.pop_back(); }
  panels_.push_back(std::make_unique<Panel>());
  Panel &p = *panels_.back();
  p.number = ++panel_number_;
  p.screen = lv_obj_create(nullptr);
  lv_obj_set_style_bg_color(p.screen, lv_color_hex(BG), 0);
  lv_obj_remove_flag(p.screen, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_t *h = box_(p.screen, LV_FLEX_FLOW_ROW);
  lv_obj_set_size(h, LV_PCT(100), HEADER);
  lv_obj_set_style_pad_hor(h, GAP, 0);
  lv_obj_t *l = text_(h, title, title_, TEXT);
  lv_label_set_long_mode(l, LV_LABEL_LONG_MODE_DOTS);
  lv_obj_set_height(l, lv_font_get_line_height(title_));
  lv_obj_set_flex_grow(l, 1);
  p.buttons = box_(h, LV_FLEX_FLOW_ROW);
  as_wide_as_needed(p.buttons);
  uint32_t n = p.number;
  if (leave) button_(p.buttons, t_(leave), [this, n] { leave_(n); });
  p.page = lv_obj_create(p.screen);
  lv_obj_remove_style_all(p.page);
  lv_obj_set_pos(p.page, 0, HEADER);
  lv_obj_set_size(p.page, LV_PCT(100), lv_display_get_vertical_resolution(display_) - HEADER);
  lv_obj_set_scroll_dir(p.page, LV_DIR_VER);
  int width = std::min<int>(920, lv_display_get_horizontal_resolution(display_) - 2 * GAP);
  p.body = box_(p.page, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_width(p.body, width);
  lv_obj_align(p.body, LV_ALIGN_TOP_MID, 0, 0);
  lv_obj_set_style_pad_ver(p.body, GAP / 2, 0);
  p.error = text_(p.body, "", normal_, BAD);
  lv_obj_set_width(p.error, LV_PCT(100));
  lv_obj_add_flag(p.error, LV_OBJ_FLAG_HIDDEN);
  if (board_.mover) board_.mover->watch(p.page);
  lv_screen_load(p.screen);
  if (old) lv_obj_delete_async(old->screen);
  return p;
}
void Screen::main_(Panel &p, const std::string &s, std::function<void()> fn, bool bad) {
  p.main = button_(p.buttons, s, [this, fn, n = p.number] {
    Panel *p = panel_at_(n);
    if (!p) return;
    lv_obj_add_flag(p->error, LV_OBJ_FLAG_HIDDEN);
    fn();
  }, true);
  if (bad) lv_obj_set_style_bg_color(p.main, lv_color_hex(BAD), 0);
}
// While the hub works on it, a second touch must not start it again.
void Screen::busy_(bool on) {
  if (panels_.empty() || !panels_.back()->main) return;
  if (on) lv_obj_add_state(panels_.back()->main, LV_STATE_DISABLED); else lv_obj_remove_state(panels_.back()->main, LV_STATE_DISABLED);
}
void Screen::wrong_(const std::string &text) {
  if (panels_.empty()) { tell_("", text); return; }
  Panel &p = *panels_.back();
  busy_(false);
  show_(p.error, text);
  lv_obj_remove_flag(p.error, LV_OBJ_FLAG_HIDDEN);
  lv_obj_scroll_to_y(p.page, 0, LV_ANIM_ON);
}
void Screen::leave_(uint32_t number) {
  if (number && !panel_at_(number)) return;
  while (!panels_.empty()) {
    std::unique_ptr<Panel> p = std::move(panels_.back());
    panels_.pop_back();
    lv_screen_load(panels_.empty() ? base_ : panels_.back()->screen);
    if (board_.mover) { if (!panels_.empty()) board_.mover->watch(panels_.back()->page); else if (body_) board_.mover->watch(body_); }
    lv_obj_delete_async(p->screen);
    if (p->number == number || !number) break;
  }
  asked_ = 0;
}
void Screen::leave_all_() { while (!panels_.empty()) leave_(); }

lv_obj_t *Screen::words_(lv_obj_t *parent, const std::string &s, uint32_t color, const lv_font_t *font) {
  lv_obj_t *l = text_(parent, s, font ? font : normal_, color);
  lv_obj_set_width(l, LV_PCT(100));
  return l;
}
void Screen::wait_(Panel &p, const std::string &s) {
  lv_obj_t *r = box_(p.body, LV_FLEX_FLOW_ROW), *spin = lv_spinner_create(r);
  to_the_left(r);
  lv_obj_set_size(spin, 52, 52);
  lv_obj_set_style_arc_width(spin, 6, 0);
  lv_obj_set_style_arc_width(spin, 6, LV_PART_INDICATOR);
  lv_obj_set_style_arc_color(spin, lv_color_hex(LINE), 0);
  lv_obj_set_style_arc_color(spin, lv_color_hex(MAIN), LV_PART_INDICATOR);
  lv_obj_set_flex_grow(text_(r, s, normal_, DIM), 1);
}
void Screen::tell_(const std::string &title, const std::string &text, bool instead) { words_(panel_(title, instead, "Close").body, text); }
Screen::Panel &Screen::confirm_(const std::string &title, const std::string &text, const std::string &button, bool bad, std::function<void()> fn, bool instead) {
  Panel &p = panel_(title, instead, "Cancel");
  if (!text.empty()) words_(p.body, text);
  main_(p, button, [this, fn] { busy_(true); fn(); }, bad);
  return p;
}
// Everybody can reach a screen on the wall, so what cannot be undone and what lets others in needs the hub's password.
void Screen::owner_(std::function<void()> then) {
  if (open_until_ && (int32_t) (open_until_ - lv_tick_get()) > 0) { then(); return; }
  Panel &p = panel_(t_("The hub's password"), false, "Cancel");
  words_(p.body, t_("To do this from the screen, type the password you use on the hub's web page."), DIM);
  lv_obj_t *f = field_(p, t_("Password"), "", Typing::Secret);
  uint32_t n = p.number;
  main_(p, t_("Continue"), [this, f, n, then] {
    busy_(true);
    JsonDocument d;
    d["password"] = lv_textarea_get_text(f);
    std::string s;
    serializeJson(d, s);
    send_("POST", "/api/check", s, [this, n, then] {
      open_until_ = (lv_tick_get() + 5 * 60000) | 1;
      leave_(n);
      then();
    });
  });
  type_in_(f);
}

// ---------------------------------------------------------------- fields and the keyboard
lv_obj_t *Screen::field_(Panel &p, const std::string &label, const std::string &value, Typing kind, const std::string &hint, lv_obj_t *parent) {
  lv_obj_t *b = box_(parent ? parent : p.body, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_style_pad_gap(b, 8, 0);
  if (!label.empty()) words_(b, label, DIM, small_);
  lv_obj_t *r = box_(b, LV_FLEX_FLOW_ROW), *a = lv_textarea_create(r);
  lv_obj_set_flex_grow(a, 1);
  lv_textarea_set_one_line(a, true);
  lv_textarea_set_max_length(a, 200);
  lv_textarea_set_text(a, value.c_str());
  lv_textarea_set_placeholder_text(a, hint.c_str());
  lv_obj_set_style_text_font(a, normal_, 0);
  lv_obj_set_style_text_color(a, lv_color_hex(TEXT), 0);
  lv_obj_set_style_text_color(a, lv_color_hex(DIM), LV_PART_TEXTAREA_PLACEHOLDER);
  lv_obj_set_style_bg_color(a, lv_color_hex(CARD), 0);
  lv_obj_set_style_border_color(a, lv_color_hex(LINE), 0);
  lv_obj_set_style_border_width(a, 2, 0);
  lv_obj_set_style_border_color(a, lv_color_hex(MAIN), LV_STATE_FOCUSED);
  lv_obj_set_style_outline_width(a, 0, LV_STATE_FOCUSED);
  lv_obj_set_style_border_color(a, lv_color_hex(MAIN), (lv_style_selector_t) LV_PART_CURSOR | (lv_style_selector_t) LV_STATE_FOCUSED);
  lv_obj_set_style_radius(a, 14, 0);
  lv_obj_set_style_pad_hor(a, 20, 0);
  lv_obj_set_style_pad_ver(a, 16, 0);
  lv_obj_set_user_data(a, (void *) (intptr_t) kind);
  p.fields.push_back(a);
  uint32_t n = p.number;
  on_(a, LV_EVENT_CLICKED, [this, a, n](lv_event_t *) { if (!panels_.empty() && panels_.back()->number == n) type_in_(a); });
  if (kind == Typing::Secret) {
    lv_textarea_set_password_bullet(a, "•");
    lv_textarea_set_password_mode(a, true);
    lv_obj_t *l = nullptr, *eye = button_(r, t_("Show"), [] {});
    l = lv_obj_get_child(eye, 0);
    on_(eye, LV_EVENT_CLICKED, [this, a, l](lv_event_t *) {
      bool hidden = !lv_textarea_get_password_mode(a);
      lv_textarea_set_password_mode(a, hidden);
      show_(l, hidden ? t_("Show") : t_("Hide"));
    });
  }
  return a;
}

namespace {
using Map = const char *const *;
#define LAST_ROW(key, letters, sign) "\n", key, letters, sign, " ", ".", "✓", ""
const char *const LOWER[] = {"q", "w", "e", "r", "t", "y", "u", "i", "o", "p", "\n", "a", "s", "d", "f", "g", "h", "j", "k", "l", "\n", "↑", "z", "x", "c", "v", "b", "n", "m", "←", LAST_ROW("123", "åé", "@")};
const char *const UPPER[] = {"Q", "W", "E", "R", "T", "Y", "U", "I", "O", "P", "\n", "A", "S", "D", "F", "G", "H", "J", "K", "L", "\n", "↑", "Z", "X", "C", "V", "B", "N", "M", "←", LAST_ROW("123", "åé", "@")};
const char *const SIGNS[] = {"1", "2", "3", "4", "5", "6", "7", "8", "9", "0", "\n", "%", "#", "_", "&", "-", "+", "(", ")", "/", "\n", "#+=", "*", "\"", "'", ":", ";", "!", "?", "←", LAST_ROW("abc", "åé", ",")};
const char *const MORE[] = {"~", "`", "|", "\\", "<", ">", "{", "}", "[", "]", "\n", "€", "£", "¥", "$", "%", "^", "=", "§", "°", "\n", "123", "©", "®", "™", "±", "¿", "¡", "•", "←", LAST_ROW("abc", "åé", ",")};
const char *const ACCENTS[] = {"å", "ä", "ö", "æ", "ø", "é", "è", "ê", "ë", "ü", "\n", "á", "à", "â", "ã", "ç", "ñ", "ó", "ô", "õ", "\n", "↑", "í", "î", "ú", "û", "ß", "ł", "š", "←", LAST_ROW("123", "abc", "@")};
const char *const BIG_ACCENTS[] = {"Å", "Ä", "Ö", "Æ", "Ø", "É", "È", "Ê", "Ë", "Ü", "\n", "Á", "À", "Â", "Ã", "Ç", "Ñ", "Ó", "Ô", "Õ", "\n", "↑", "Í", "Î", "Ú", "Û", "ß", "Ł", "Š", "←", LAST_ROW("123", "abc", "@")};
const char *const DIGITS[] = {"1", "2", "3", "\n", "4", "5", "6", "\n", "7", "8", "9", "\n", "-", "0", ".", "\n", "←", "✓", ""};
#undef LAST_ROW
}  // namespace

static void lay_out(lv_obj_t *k, Map map) {
  static lv_buttonmatrix_ctrl_t widths[40];
  int n = 0;
  for (Map m = map; **m; m++) {
    std::string s = *m;
    if (s == "\n") continue;
    int w = map == DIGITS ? 2 : s == " " ? 9 : s == "✓" ? 4 : s == "↑" || s == "←" || s == "123" || s == "abc" || s == "#+=" || s == "åé" ? 3 : 2;
    widths[n++] = (lv_buttonmatrix_ctrl_t) (w | (s == "←" ? 0 : LV_BUTTONMATRIX_CTRL_NO_REPEAT) | (s == "✓" ? LV_BUTTONMATRIX_CTRL_CHECKED : 0));
  }
  lv_buttonmatrix_set_map(k, (const char **) map);
  lv_buttonmatrix_set_ctrl_map(k, widths);
}

void Screen::type_in_(lv_obj_t *field) {
  Panel &p = *panels_.back();
  bool wide = wide_();
  auto kind = (Typing) (intptr_t) lv_obj_get_user_data(field);
  int all = lv_display_get_vertical_resolution(display_), height = wide ? 336 : 420;
  if (!p.keys) {
    lv_obj_t *k = p.keys = lv_buttonmatrix_create(p.screen);
    lv_obj_set_size(k, LV_PCT(100), height);
    lv_obj_align(k, LV_ALIGN_BOTTOM_MID, 0, 0);
    lv_obj_set_style_bg_color(k, lv_color_hex(CARD), 0);
    lv_obj_set_style_border_width(k, 0, 0);
    lv_obj_set_style_radius(k, 0, 0);
    lv_obj_set_style_pad_all(k, 10, 0);
    lv_obj_set_style_pad_gap(k, 8, 0);
    lv_obj_set_style_text_font(k, title_, LV_PART_ITEMS);
    lv_obj_set_style_text_color(k, lv_color_hex(TEXT), LV_PART_ITEMS);
    lv_obj_set_style_bg_color(k, lv_color_hex(LINE), LV_PART_ITEMS);
    lv_obj_set_style_radius(k, 12, LV_PART_ITEMS);
    lv_obj_set_style_shadow_width(k, 0, LV_PART_ITEMS);
    lv_obj_set_style_bg_color(k, lv_color_hex(0x4A545E), (lv_style_selector_t) LV_PART_ITEMS | (lv_style_selector_t) LV_STATE_PRESSED);
    lv_obj_set_style_bg_color(k, lv_color_hex(MAIN), (lv_style_selector_t) LV_PART_ITEMS | (lv_style_selector_t) LV_STATE_CHECKED);
    lv_obj_set_style_text_color(k, lv_color_hex(ON_MAIN), (lv_style_selector_t) LV_PART_ITEMS | (lv_style_selector_t) LV_STATE_CHECKED);
    lv_obj_remove_flag(k, LV_OBJ_FLAG_CLICK_FOCUSABLE);
    on_(k, LV_EVENT_VALUE_CHANGED, [this](lv_event_t *e) {
      auto *k = (lv_obj_t *) lv_event_get_target(e);
      const char *s = lv_buttonmatrix_get_button_text(k, lv_buttonmatrix_get_selected_button(k));
      if (s) key_(s);
    });
  }
  Map first = kind == Typing::Number ? DIGITS : LOWER;
  shift_ = 0;
  lay_out(p.keys, first);
  if (p.typing != field) {
    if (p.typing) lv_obj_remove_state(p.typing, LV_STATE_FOCUSED);
    p.typing = field;
    lv_obj_add_state(field, LV_STATE_FOCUSED);
  }
  lv_obj_set_height(p.page, all - HEADER - height);
  lv_obj_update_layout(p.screen);
  lv_obj_scroll_to_view_recursive(field, LV_ANIM_OFF);
}
void Screen::stop_typing_() {
  Panel &p = *panels_.back();
  if (!p.keys) return;
  if (p.typing) lv_obj_remove_state(p.typing, LV_STATE_FOCUSED);
  lv_obj_delete_async(p.keys);
  p.keys = p.typing = nullptr;
  lv_obj_set_height(p.page, lv_display_get_vertical_resolution(display_) - HEADER);
}
void Screen::key_(const std::string &s) {
  if (panels_.empty()) return;
  Panel &p = *panels_.back();
  if (!p.typing || !p.keys) return;
  auto map = lv_buttonmatrix_get_map(p.keys);
  if (s == "↑") {
    bool accents = map == ACCENTS || map == BIG_ACCENTS;
    shift_ = (shift_ + 1) % 3;                         // one letter, all of them, none
    lay_out(p.keys, accents ? (shift_ ? BIG_ACCENTS : ACCENTS) : shift_ ? UPPER : LOWER);
    if (shift_ == 2) for (int i = 0; ; i++) if (!strcmp(lv_buttonmatrix_get_button_text(p.keys, i), "↑")) { lv_buttonmatrix_set_button_ctrl(p.keys, i, LV_BUTTONMATRIX_CTRL_CHECKED); break; }
    return;
  }
  if (s == "123" || s == "abc" || s == "#+=" || s == "åé") {
    shift_ = 0;
    lay_out(p.keys, s == "123" ? SIGNS : s == "abc" ? LOWER : s == "åé" ? ACCENTS : MORE);
    return;
  }
  if (s == "←") { lv_textarea_delete_char(p.typing); return; }
  if (s == "✓") {
    auto it = std::find(p.fields.begin(), p.fields.end(), p.typing);
    if (it != p.fields.end() && it + 1 != p.fields.end()) type_in_(*(it + 1));
    else if (p.fields.size() == 1 && p.main) lv_obj_send_event(p.main, LV_EVENT_CLICKED, nullptr);
    else stop_typing_();
    return;
  }
  lv_textarea_add_text(p.typing, s.c_str());
  if (shift_ != 1) return;
  shift_ = 0;
  lay_out(p.keys, map == BIG_ACCENTS ? ACCENTS : LOWER);
}

// One number or text, on a panel of its own.
void Screen::type_(const std::string &title, const std::string &value, Typing kind, const std::string &below, std::function<bool(const std::string &, std::string &)> done) {
  Panel &p = panel_(title, false, "Cancel");
  lv_obj_t *f = field_(p, "", value, kind);
  if (!below.empty()) words_(p.body, below, DIM, small_);
  uint32_t n = p.number;
  main_(p, t_("Save"), [this, f, n, done] {
    std::string err, s = lv_textarea_get_text(f);
    if (done(s, err)) leave_(n); else wrong_(err);
  });
  type_in_(f);
}

// ---------------------------------------------------------------- lines and lists to choose from
// A line with a name and a button that shows what is chosen now. Gives the text on the button.
lv_obj_t *Screen::choice_(lv_obj_t *parent, const std::string &label, const std::string &now, std::function<void(lv_obj_t *)> fn) {
  lv_obj_t *r = box_(parent, LV_FLEX_FLOW_ROW);
  if (!label.empty()) lv_obj_set_flex_grow(text_(r, label, normal_, DIM), 1);
  lv_obj_t *b = button_(r, "", [] {});
  lv_obj_set_style_max_width(b, LV_PCT(label.empty() ? 100 : 60), 0);
  lv_obj_t *l = lv_obj_get_child(b, 0);
  lv_label_set_long_mode(l, LV_LABEL_LONG_MODE_DOTS);
  lv_obj_set_height(l, lv_font_get_line_height(normal_));
  show_(l, now + "  ▼");
  on_(b, LV_EVENT_CLICKED, [fn, l](lv_event_t *) { fn(l); });
  return l;
}
lv_obj_t *Screen::item_(lv_obj_t *parent, const std::string &name, const std::string &below, const std::string &right, std::function<void()> fn) {
  lv_obj_t *o = box_(parent, LV_FLEX_FLOW_ROW), *w = box_(o, LV_FLEX_FLOW_COLUMN);
  card_look(o);
  lv_obj_set_style_radius(o, 14, 0);
  lv_obj_set_style_pad_ver(o, 18, 0);
  lv_obj_set_width(w, 1);
  lv_obj_set_flex_grow(w, 1);
  lv_obj_set_style_pad_gap(w, 4, 0);
  words_(w, name, TEXT);
  if (!below.empty()) words_(w, below, DIM, small_);
  if (!right.empty()) text_(o, right, normal_, MAIN);
  if (!fn) return o;
  lv_obj_add_flag(o, LV_OBJ_FLAG_CLICKABLE);
  on_(o, LV_EVENT_CLICKED, [fn](lv_event_t *) { fn(); });
  return o;
}
lv_obj_t *Screen::tick_(lv_obj_t *parent, const std::string &label, bool on) {
  lv_obj_t *r = box_(parent, LV_FLEX_FLOW_ROW);
  lv_obj_set_style_min_height(r, 64, 0);
  lv_obj_set_flex_grow(text_(r, label, normal_, TEXT), 1);
  lv_obj_t *s = lv_switch_create(r);
  switch_look(s);
  if (on) lv_obj_add_state(s, LV_STATE_CHECKED);
  return s;
}

// A line of `rows` for pick_(). `words` are found by the search but not shown; `later` is shown only when it is asked for.
std::string Screen::row_text(const std::string &id, const std::string &group, const std::string &name, const std::string &note, const std::string &words, bool later) {
  std::string s;
  for (const std::string *x : {&id, &group, &name, &note, &words}) { for (char c : *x) s += c == '\t' || c == '\n' ? ' ' : c; s += '\t'; }
  return s + (later ? "1\n" : "0\n");
}
static std::string small_letters(const std::string &s) {
  std::string o;
  for (size_t i = 0; i < s.size(); i++) {
    unsigned char c = s[i];
    if (c == 0xC3 && i + 1 < s.size() && (unsigned char) s[i + 1] >= 0x80 && (unsigned char) s[i + 1] <= 0x9E) { o += s[i]; o += (char) (s[++i] + 0x20); }
    else o += (char) tolower(c);
  }
  return o;
}
void Screen::pick_(Pick q) {
  // Only the rows that are seen exist on the screen: a list of hundreds costs no more than a short one.
  static constexpr size_t AT_ONCE = 40;
  struct Row { std::string id, group, name, text, words; bool later; };
  struct State { Pick q; std::vector<Row> rows; std::vector<std::pair<std::string, lv_obj_t *>> marks; std::vector<std::string> chosen; lv_obj_t *none, *more, *count; size_t later{0}, most{AT_ONCE}; bool all{false}, over{false}; };
  auto s = std::make_shared<State>();
  s->q = std::move(q);
  s->chosen = s->q.chosen;
  bool many = s->q.most > 1;
  Panel &p = panel_(s->q.title, s->q.instead, many ? "Cancel" : "Close");
  if (!s->q.hint.empty()) words_(p.body, s->q.hint, DIM);
  for (size_t a = 0; a < s->q.rows.size(); ) {
    std::string part[6];
    for (std::string &x : part) { size_t b = s->q.rows.find_first_of("\t\n", a); x = s->q.rows.substr(a, b - a); a = b + 1; }
    s->later += part[5] == "1";
    std::string words = small_letters(part[1] + " " + part[2] + " " + part[3] + " " + part[4]);
    s->rows.push_back({std::move(part[0]), std::move(part[1]), std::move(part[2]), std::move(part[3]), std::move(words), part[5] == "1"});
  }
  s->q.rows.clear();
  lv_obj_t *search = s->q.search && s->rows.size() > 9 ? field_(p, "", "", Typing::Text, t_("Search")) : nullptr;
  s->count = many ? words_(p.body, "", DIM, small_) : nullptr;
  lv_obj_t *list = box_(p.body, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_style_pad_gap(list, 10, 0);
  s->none = words_(p.body, s->rows.empty() && !s->q.none.empty() ? s->q.none : t_("Nothing found."), DIM);
  s->more = nullptr;
  auto mark = [this, s] {
    for (auto &m : s->marks) if (s->q.sign.empty()) show_(m.second, std::find(s->chosen.begin(), s->chosen.end(), m.first) != s->chosen.end() ? "✓" : " ");
    if (s->count) show_(s->count, fill(t_("{0} of {1} chosen"), {std::to_string(s->chosen.size()), std::to_string(s->q.most)}));
  };
  auto fill_in = [this, s, search, list, mark] {
    std::string text = search ? small_letters(lv_textarea_get_text(search)) : "", group;
    s->marks.clear();
    lv_obj_clean(list);
    size_t n = 0;
    for (size_t i = 0; i < s->rows.size(); i++) {
      const Row &r = s->rows[i];
      if (text.empty() ? r.later && !s->all : r.words.find(text) == std::string::npos) continue;
      if (++n > s->most) continue;
      if (n == 1 || r.group != group) { group = r.group; if (!group.empty()) words_(list, group, DIM, small_); }
      lv_obj_t *o = item_(list, r.name, r.text, s->q.sign.empty() ? " " : s->q.sign, nullptr);
      s->marks.push_back({r.id, lv_obj_get_child(o, -1)});
      lv_obj_add_flag(o, (lv_obj_flag_t) (LV_OBJ_FLAG_CLICKABLE | LV_OBJ_FLAG_EVENT_BUBBLE));
      lv_obj_set_user_data(o, (void *) (i + 1));
    }
    auto flag = [](lv_obj_t *o, bool hide) { if (hide) lv_obj_add_flag(o, LV_OBJ_FLAG_HIDDEN); else lv_obj_remove_flag(o, LV_OBJ_FLAG_HIDDEN); };
    flag(s->none, n);
    if (s->more) {
      const size_t over = n > s->most ? n - s->most : 0;
      s->over = over;
      const bool others = !over && s->later && !s->all && text.empty();
      flag(s->more, !over && !others);
      show_(lv_obj_get_child(s->more, 0), others ? fill(t_("Show {0} more for other countries"), std::to_string(s->later)) : fill(t_("Show {0} more"), std::to_string(over)));
    }
    mark();
  };
  if (s->later || s->rows.size() > AT_ONCE) s->more = button_(p.body, " ", [s, fill_in] {
    if (s->over) s->most += AT_ONCE; else s->all = true;
    fill_in();
  });
  if (search) on_(search, LV_EVENT_VALUE_CHANGED, [s, fill_in](lv_event_t *) { s->most = AT_ONCE; fill_in(); });
  uint32_t number = p.number;
  on_(list, LV_EVENT_CLICKED, [this, s, mark, many, number](lv_event_t *e) {
    auto *o = (lv_obj_t *) lv_event_get_target(e);
    size_t i = (size_t) lv_obj_get_user_data(o);
    if (o == lv_event_get_current_target(e) || i < 1 || i > s->rows.size()) return;
    std::string id = s->rows[i - 1].id;
    if (!many) {
      auto done = s->q.done;
      if (!s->q.stay) leave_(number);
      done({id});
      return;
    }
    auto it = std::find(s->chosen.begin(), s->chosen.end(), id);
    if (it != s->chosen.end()) s->chosen.erase(it); else if (s->chosen.size() < s->q.most) s->chosen.push_back(id);
    mark();
  });
  if (many) main_(p, s->q.button, [this, s] { busy_(true); s->q.done(s->chosen); });
  fill_in();
  mark();
}

}  // namespace kopplo
