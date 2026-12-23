#include "kopplo/screen.h"
#include <algorithm>
#include <cmath>
#include <ctime>

extern "C" const uint8_t kopplo_font_normal[], kopplo_font_bold[], kopplo_font_end[];

namespace kopplo {

// The colours of the web page's dark side.
static constexpr uint32_t BG = 0x111417, CARD = 0x1C2126, TEXT = 0xE8EAED, DIM = 0x9AA5B1, LINE = 0x2D343B, MAIN = 0x3BC9DB, ON_MAIN = 0x06232A,
                          BAD = 0xFF8787, OK = 0x69DB7C, WARN = 0xFFC078;
static constexpr int GAP = 20, PAD = 24, HEADER = 92, MENU = 88;
static uint32_t color_of(char look) { return look == 'd' ? DIM : look == 'o' ? OK : look == 'w' ? WARN : look == 'b' ? BAD : TEXT; }

static std::string find_text(const Texts *texts, const char *text) {
  if (!texts) return text;
  auto it = texts->find(text);
  return it == texts->end() ? text : it->second;
}
std::string Screen::t_(const char *text) const { return find_text(data_ ? data_->texts.get() : nullptr, text); }
std::string Screen::tc_(const char *text) const { return find_text(texts_.get(), text); }

static std::string fill(std::string s, const std::string &a) {
  size_t i = s.find("{0}");
  return i == std::string::npos ? s : s.replace(i, 3, a);
}

// ---------------------------------------------------------------- building blocks
void Screen::on_(lv_obj_t *o, lv_event_code_t code, std::function<void(lv_event_t *)> fn) {
  auto *f = new std::function<void(lv_event_t *)>(std::move(fn));
  lv_obj_add_event_cb(o, [](lv_event_t *e) { (*(std::function<void(lv_event_t *)> *) lv_event_get_user_data(e))(e); }, code, f);
  lv_obj_add_event_cb(o, [](lv_event_t *e) { delete (std::function<void(lv_event_t *)> *) lv_event_get_user_data(e); }, LV_EVENT_DELETE, f);
}
lv_obj_t *Screen::text_(lv_obj_t *parent, const std::string &s, const lv_font_t *font, uint32_t color) {
  lv_obj_t *l = lv_label_create(parent);
  lv_label_set_text(l, s.c_str());
  lv_obj_set_style_text_font(l, font, 0);
  lv_obj_set_style_text_color(l, lv_color_hex(color), 0);
  return l;
}
// Setting the same text again would draw it again.
void Screen::show_(lv_obj_t *label, const std::string &s) {
  if (label && s != lv_label_get_text(label)) lv_label_set_text(label, s.c_str());
}
lv_obj_t *Screen::box_(lv_obj_t *parent, lv_flex_flow_t flow) {
  lv_obj_t *o = lv_obj_create(parent);
  lv_obj_remove_style_all(o);
  lv_obj_set_size(o, LV_PCT(100), LV_SIZE_CONTENT);
  lv_obj_set_flex_flow(o, flow);
  lv_obj_remove_flag(o, (lv_obj_flag_t) (LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE));
  if (flow == LV_FLEX_FLOW_ROW) lv_obj_set_flex_align(o, LV_FLEX_ALIGN_SPACE_BETWEEN, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
  lv_obj_set_style_pad_gap(o, 16, 0);
  return o;
}
lv_obj_t *Screen::button_(lv_obj_t *parent, const std::string &s, std::function<void()> fn, bool main) {
  lv_obj_t *b = lv_button_create(parent);
  lv_obj_set_height(b, 68);
  lv_obj_set_style_bg_color(b, lv_color_hex(main ? MAIN : LINE), 0);
  lv_obj_set_style_radius(b, 14, 0);
  lv_obj_set_style_shadow_width(b, 0, 0);
  lv_obj_set_style_pad_hor(b, 28, 0);
  lv_obj_center(text_(b, s, normal_, main ? ON_MAIN : TEXT));
  on_(b, LV_EVENT_CLICKED, [fn](lv_event_t *) { fn(); });
  return b;
}
static void card_look(lv_obj_t *o) {
  lv_obj_set_style_bg_color(o, lv_color_hex(CARD), 0);
  lv_obj_set_style_bg_opa(o, LV_OPA_COVER, 0);
  lv_obj_set_style_radius(o, 20, 0);
  lv_obj_set_style_pad_all(o, PAD, 0);
}
static void choose_look(lv_obj_t *d, const lv_font_t *font) {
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
static void switch_look(lv_obj_t *s) {
  lv_obj_set_size(s, 92, 52);
  lv_obj_set_style_bg_color(s, lv_color_hex(LINE), 0);
  lv_obj_set_style_bg_color(s, lv_color_hex(MAIN), (lv_style_selector_t) LV_PART_INDICATOR | (lv_style_selector_t) LV_STATE_CHECKED);
  lv_obj_set_ext_click_area(s, 14);
}

static lv_obj_t *qr(lv_obj_t *parent, const std::string &s, int size) {
  lv_obj_t *q = lv_qrcode_create(parent);
  lv_qrcode_set_size(q, size);
  lv_qrcode_set_dark_color(q, lv_color_hex(0));
  lv_qrcode_set_light_color(q, lv_color_hex(0xFFFFFF));
  lv_qrcode_set_quiet_zone(q, true);
  lv_qrcode_update(q, s.data(), s.size());
  return q;
}

// ---------------------------------------------------------------- start and loop
void Screen::start(lv_display_t *display) {
  display_ = display;
  auto font = [](const uint8_t *data, const uint8_t *end, int size, int glyphs) { return lv_tiny_ttf_create_data_ex(data, end - data, size, LV_FONT_KERNING_NONE, glyphs); };
  small_ = font(kopplo_font_normal, kopplo_font_bold, 25, 128);
  normal_ = font(kopplo_font_normal, kopplo_font_bold, 30, 128);
  title_ = font(kopplo_font_bold, kopplo_font_end, 32, 96);
  big_ = font(kopplo_font_bold, kopplo_font_end, 60, 32);
  huge_ = font(kopplo_font_bold, kopplo_font_end, 230, 16);
  lv_display_set_theme(display, lv_theme_default_init(display, lv_color_hex(MAIN), lv_color_hex(MAIN), true, normal_));

  lv_indev_t *finger = lv_indev_create();
  lv_indev_set_type(finger, LV_INDEV_TYPE_POINTER);
  lv_indev_set_display(finger, display);
  lv_indev_set_user_data(finger, this);
  lv_indev_set_scroll_limit(finger, 12);
  lv_indev_set_read_cb(finger, [](lv_indev_t *i, lv_indev_data_t *d) {
    Screen &s = *(Screen *) lv_indev_get_user_data(i);
    int y = s.y_;
    bool down = s.board_.touch(s.x_, s.y_);
    // A page that has to jump far takes long to draw, and then it has to jump even further. So on a
    // very fast drag it comes along a little later, in even steps.
    uint32_t now = lv_tick_get(), dt = std::min<uint32_t>(now - s.read_at_, 50);
    s.read_at_ = now;
    if (down && s.down_ && s.fastest > 0) s.y_ = std::max(y - (int) (dt * s.fastest), std::min(y + (int) (dt * s.fastest), s.y_));
    s.down_ = down;
    if (down && s.state_ != State::Awake) s.swallow_ = true;
    if (s.swallow_) {
      if (down) lv_display_trigger_activity(s.display_);
      else s.swallow_ = false;
      down = false;
    }
    d->point.x = s.x_;
    d->point.y = s.y_;
    d->state = down ? LV_INDEV_STATE_PRESSED : LV_INDEV_STATE_RELEASED;
  });
  clock_page_();
  board_.backlight(settings_.brightness);
}

void Screen::use(const ScreenSettings &s) {
  std::lock_guard<std::mutex> l(mu_);
  new_settings_ = s;
  have_settings_ = true;
}

uint32_t Screen::loop() {
  bool changed;
  { std::lock_guard<std::mutex> l(mu_);
    changed = have_settings_ && (settings_.brightness != new_settings_.brightness || settings_.clock_after != new_settings_.clock_after ||
                                 settings_.off_after != new_settings_.off_after || settings_.rotation != new_settings_.rotation || !data_);
    if (changed) settings_ = new_settings_;
    have_settings_ = false; }
  if (changed) {
    board_.rotate(settings_.rotation);
    if (state_ == State::Awake) board_.backlight(settings_.brightness);
    redraw_ = true;
  }
  if (state_ == State::Off) {                          // nothing is drawn: only look for a finger
    if (!board_.touch(x_, y_)) return 80;
    swallow_ = true;
    lv_display_trigger_activity(display_);
  }
  uint32_t idle = lv_display_get_inactive_time(display_) / 1000;
  auto over = [idle](int limit) { return limit > 0 && idle >= (uint32_t) limit; };
  // While the hub is being set up there is something to read, so the picture stays.
  bool stay = data_ && data_->setup;
  state_to_(stay ? State::Awake : over(settings_.off_after) ? State::Off : over(settings_.clock_after) ? State::Clock : State::Awake);
  if (state_ == State::Off) return 80;

  take_();
  uint32_t now = lv_tick_get(), pace = state_ == State::Clock ? 5000 : 1000;
  if (!waiting_ && (!asked_ || now - asked_ >= pace)) { asked_ = now | 1; ask_(); }
  tell_time_();
  if (redraw_ && data_ && state_ == State::Awake) { redraw_ = false; draw_(); }
  uint32_t wait = lv_timer_handler();
  if (state_ == State::Clock) return 60;
  return std::min<uint32_t>(std::max<uint32_t>(wait, 1), idle >= 3 ? 40 : 10);
}

void Screen::state_to_(State s) {
  if (s == state_) return;
  State before = state_;
  state_ = s;
  if (s == State::Off) { board_.backlight(0); return; }
  if (s == State::Clock) {
    page_ = Page::Home;                                // whoever comes next begins there
    package_.clear();
    lv_obj_clean(lv_layer_top());
    minute_ = -1;
    lv_obj_t *old = lv_screen_active();
    lv_screen_load(clock_);
    if (old != clock_) lv_obj_delete(old);
    shown_.clear();
    charts_.clear();
    drawn_.clear();
    body_ = header_time_ = header_state_ = load_ = nullptr;
  } else {
    if (lv_screen_active() == clock_) {
      lv_screen_load(lv_obj_create(nullptr));
      if (data_) draw_();
    }
  }
  asked_ = 0;
  if (before == State::Off) lv_refr_now(display_);     // the picture first, then the light
  board_.backlight(s == State::Clock ? std::max(2, settings_.brightness / 8) : settings_.brightness);
}

std::string Screen::wanted_() const {
  switch (page_) {
    case Page::Settings: return "/settings";
    case Page::History: return "/history/" + span_;
    case Page::Integrations: return "/integration";
    case Page::Automations: return "/automation";
    case Page::Addons: return "/addon";
    default: return package_;
  }
}
void Screen::ask_() {
  std::string package = state_ == State::Awake ? wanted_() : "";
  waiting_ = true;
  core_.post([this, package] {
    std::shared_ptr<const ScreenData> d;
    try { d = look_(package); } catch (const std::exception &) {}
    if (d) { std::lock_guard<std::mutex> l(mu_); next_ = std::move(d); }
    waiting_ = false;
  });
}
void Screen::take_() {
  std::shared_ptr<const ScreenData> d;
  { std::lock_guard<std::mutex> l(mu_); d = std::move(next_); next_ = nullptr; }
  if (!d) return;
  bool first = !data_;
  data_ = d;
  if (first) use(d->settings);
  minute_ = -1;
  if (state_ != State::Awake) return;
  if (structure_() != drawn_) redraw_ = true; else refresh_();
}

// ---------------------------------------------------------------- pages
void Screen::go_(Page p, const std::string &package) {
  if (p == Page::Package && page_ != Page::Package) from_ = page_;
  page_ = p;
  package_ = package;
  asked_ = 0;
  redraw_ = true;
}

// What decides which objects there are; everything else can be changed in place.
std::string Screen::structure_() const {
  const ScreenData &d = *data_;
  std::string s = std::to_string((int) page_) + package_ + d.page + (d.setup ? "S" + d.setup_name + d.address : "") + (d.safe_mode ? "!" : "") + std::to_string(d.proposals) + d.name;
  if (page_ == Page::Settings) return s + d.address + d.network + d.version;
  if (d.curves) s += "\n" + std::to_string((uintptr_t) d.curves.get());
  for (const ScreenItem &i : d.items) s += "\n" + i.id + "\t" + i.name + "\t" + i.below + i.look + (i.on ? '1' : '0') + (i.can_turn ? '1' : '0');
  for (const ScreenCard &c : d.cards) {
    s += "\n" + c.id + c.note + std::to_string(c.total);
    for (const ScreenValue &v : c.values) s += "\t" + v.id + v.name + v.control + std::to_string(v.options.size());
    for (const ScreenChart &h : c.charts) s += "\t#" + h.id;
  }
  return s;
}

void Screen::draw_() {
  lv_obj_t *page = lv_screen_active();
  if (page == clock_) return;
  int scrolled = body_ && drawn_.substr(0, drawn_.find('\n')) == structure_().substr(0, structure_().find('\n')) ? lv_obj_get_scroll_y(body_) : 0;
  drawn_ = structure_();
  shown_.clear();
  charts_.clear();
  body_ = header_time_ = header_state_ = load_ = nullptr;
  lv_obj_clean(page);
  lv_obj_clean(lv_layer_top());
  lv_obj_set_style_bg_color(page, lv_color_hex(BG), 0);
  lv_obj_remove_flag(page, LV_OBJ_FLAG_SCROLLABLE);
  if (data_->setup) { setup_(); return; }
  header_();
  body_ = lv_obj_create(page);
  lv_obj_remove_style_all(body_);
  lv_obj_set_pos(body_, 0, HEADER);
  lv_obj_set_size(body_, lv_display_get_horizontal_resolution(display_), lv_display_get_vertical_resolution(display_) - HEADER - (wide_() ? 0 : MENU));
  lv_obj_set_scroll_dir(body_, LV_DIR_VER);
  lv_obj_set_flex_flow(body_, LV_FLEX_FLOW_ROW);
  lv_obj_set_style_pad_hor(body_, GAP, 0);
  lv_obj_set_style_pad_bottom(body_, GAP, 0);
  lv_obj_set_style_pad_gap(body_, GAP, 0);
  if (page_ == Page::Settings) settings_page_();
  else if (data_->page != wanted_()) {}                // the answer is on its way
  else if (page_ == Page::History) history_();
  else if (page_ == Page::Home || page_ == Page::Package) home_(); else list_();
  lv_obj_update_layout(body_);
  if (scrolled) lv_obj_scroll_to_y(body_, scrolled, LV_ANIM_OFF);
  if (board_.mover) board_.mover->watch(body_);
  minute_ = -1;
  refresh_();
}

void Screen::header_() {
  lv_obj_t *h = box_(lv_screen_active(), LV_FLEX_FLOW_ROW);
  lv_obj_set_size(h, LV_PCT(100), HEADER);
  lv_obj_set_style_pad_hor(h, GAP, 0);
  if (wide_()) menu_(h, normal_);
  lv_obj_t *l = text_(h, wide_() || data_->name.empty() ? "" : data_->name, title_, TEXT);
  lv_label_set_long_mode(l, LV_LABEL_LONG_MODE_DOTS);
  lv_obj_set_height(l, lv_font_get_line_height(title_));
  lv_obj_set_flex_grow(l, 1);
  header_state_ = text_(h, "", small_, WARN);
  header_time_ = text_(h, "", title_, DIM);
  if (wide_()) return;
  h = box_(lv_screen_active(), LV_FLEX_FLOW_ROW);      // standing: the menu is at the bottom, as on a phone
  lv_obj_set_size(h, LV_PCT(100), MENU);
  lv_obj_align(h, LV_ALIGN_BOTTOM_MID, 0, 0);
  lv_obj_set_style_bg_color(h, lv_color_hex(CARD), 0);
  lv_obj_set_style_bg_opa(h, LV_OPA_COVER, 0);
  lv_obj_set_style_pad_hor(h, 8, 0);
  menu_(h, small_);
}

// The same as on the web page.
void Screen::menu_(lv_obj_t *parent, const lv_font_t *font) {
  lv_obj_t *m = box_(parent, LV_FLEX_FLOW_ROW);
  lv_obj_set_style_pad_gap(m, wide_() ? 4 : 0, 0);
  if (wide_()) {
    lv_obj_set_width(m, LV_SIZE_CONTENT);
    lv_obj_set_flex_align(m, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
  }
  Page here = page_ == Page::Package ? from_ : page_;
  const std::pair<Page, std::string> all[] = {{Page::Home, t_("Home")}, {Page::History, t_("History")}, {Page::Integrations, t_("Integrations")}, {Page::Automations, t_("Automations")}, {Page::Addons, t_("Add-ons")}, {Page::Settings, t_("Settings")}};
  for (auto &[page, name] : all) {
    Page to = page;
    lv_obj_t *b = button_(m, name, [this, to] { go_(to); });
    lv_obj_t *l = lv_obj_get_child(b, 0);
    lv_obj_set_style_text_font(l, font, 0);
    lv_obj_set_style_text_color(l, lv_color_hex(page == here ? MAIN : DIM), 0);
    lv_obj_set_style_bg_color(b, lv_color_hex(LINE), 0);
    lv_obj_set_style_bg_opa(b, page == here ? LV_OPA_COVER : LV_OPA_TRANSP, 0);
    lv_obj_set_style_pad_hor(b, wide_() ? 16 : 4, 0);
  }
}

// Integrations, automations or add-ons. Adding and changing needs typing, so that is on the web page.
void Screen::list_() {
  lv_obj_set_flex_flow(body_, LV_FLEX_FLOW_COLUMN);
  bool automations = page_ == Page::Automations;
  for (const ScreenItem &i : data_->items) {
    lv_obj_t *o = box_(body_, LV_FLEX_FLOW_ROW);
    card_look(o);
    lv_obj_t *words = box_(o, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_width(words, 1);
    lv_obj_set_flex_grow(words, 1);
    lv_obj_set_style_pad_gap(words, 6, 0);
    lv_obj_set_width(text_(words, i.name, title_, TEXT), LV_PCT(100));
    lv_obj_set_width(text_(words, i.below, small_, i.look ? color_of(i.look) : DIM), LV_PCT(100));
    std::string id = i.id;
    bool script = i.script;
    if (script) {
      lv_obj_add_flag(o, LV_OBJ_FLAG_CLICKABLE);
      on_(o, LV_EVENT_CLICKED, [this, id](lv_event_t *) { go_(Page::Package, id); });
    }
    if (i.can_run) button_(o, t_("Run now"), [this, id] {
      if (!look_only) core_.post([this, id] { std::string err; if (!core_.automations.run(id, err)) core_.log('W', "screen", err); core_.touch(); });
      asked_ = 0;
    });
    if (!i.can_turn) continue;
    lv_obj_t *s = lv_switch_create(o);
    switch_look(s);
    if (i.on) lv_obj_add_state(s, LV_STATE_CHECKED);
    on_(s, LV_EVENT_VALUE_CHANGED, [this, id, script](lv_event_t *e) {
      bool on = lv_obj_has_state((lv_obj_t *) lv_event_get_target(e), LV_STATE_CHECKED);
      if (!look_only) core_.post([this, id, script, on] {
        std::string err;
        if (!(script ? core_.set_enabled(id, on, err) : core_.automations.turn(id, on, err))) core_.log('W', "screen", err);
        core_.touch();
      });
      asked_ = 0;
    });
  }
  lv_obj_t *c = box_(body_, LV_FLEX_FLOW_ROW);
  card_look(c);
  std::string address = "http://" + (data_->address.empty() ? std::string("kopplo.local") : data_->address);
  lv_obj_t *l = text_(c, (automations ? t_("Make and change automations on the hub's web page. Scan this with your phone:") : t_("Add and set up more on the hub's web page. Scan this with your phone:")) + "\n\n" + address, normal_, DIM);
  lv_obj_set_flex_grow(l, 1);
  qr(c, address, 180);
}

void Screen::home_() {
  bool wide = wide_(), all = page_ == Page::Package;
  std::vector<lv_obj_t *> column;
  std::vector<int> height;
  for (int i = 0; i < (wide && !all ? 2 : 1); i++) {
    lv_obj_t *c = box_(body_, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_width(c, 1);
    lv_obj_set_flex_grow(c, 1);
    lv_obj_set_style_pad_gap(c, GAP, 0);
    column.push_back(c);
    height.push_back(0);
  }
  auto notice = [&](const std::string &s, uint32_t color) {
    lv_obj_t *c = box_(column[0], LV_FLEX_FLOW_COLUMN);
    card_look(c);
    lv_obj_t *l = text_(c, s, normal_, color);
    lv_obj_set_width(l, LV_PCT(100));
    height[0] += 130;
  };
  if (all) {
    lv_obj_t *r = box_(column[0], LV_FLEX_FLOW_ROW);
    button_(r, "‹  " + t_("Back"), [this] { go_(from_); });
    lv_obj_set_flex_grow(text_(r, data_->cards.empty() ? "" : data_->cards[0].name, title_, TEXT), 1);
  }
  if (data_->safe_mode) notice(t_("Safe mode: the hub restarted several times, so packages are not running. Open the hub's web page to remove the one you added last."), BAD);
  if (data_->proposals) notice(t_("Your AI has made something. Open the hub's web page to look at it and decide."), MAIN);
  if (data_->cards.empty()) notice(all ? t_("Nothing to show. It is off, or it has no values yet.") : fill(t_("Nothing here yet. Add your first integration on the hub's web page: {0}"), data_->address.empty() ? "http://kopplo.local" : "http://" + data_->address), TEXT);
  for (const ScreenCard &c : data_->cards) {
    size_t i = std::min_element(height.begin(), height.end()) - height.begin();
    draw_card_(column[i], c, all);
    height[i] += 160 + 58 * (int) c.values.size() + 240 * (int) c.charts.size();
  }
}

void Screen::draw_card_(lv_obj_t *parent, const ScreenCard &c, bool all) {
  lv_obj_t *o = box_(parent, LV_FLEX_FLOW_COLUMN);
  card_look(o);
  if (!all) {
    text_(o, c.name, title_, TEXT);
    std::string id = c.id;
    lv_obj_add_flag(o, LV_OBJ_FLAG_CLICKABLE);
    on_(o, LV_EVENT_CLICKED, [this, id](lv_event_t *) { go_(Page::Package, id); });
  }
  if (!c.note.empty()) lv_obj_set_width(text_(o, c.note, small_, c.bad ? BAD : WARN), LV_PCT(100));
  size_t from = 0;
  // The most important value large, as the package put it first.
  if (!c.values.empty() && c.values[0].control.empty() && c.values[0].value.type == ValueType::Number) {
    lv_obj_t *b = box_(o, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_style_pad_gap(b, 0, 0);
    text_(b, c.values[0].name, small_, DIM);
    shown_[c.values[0].id] = {text_(b, c.values[0].text, big_, TEXT), nullptr, "", 0};
    from = 1;
  }
  for (const ScreenChart &h : c.charts) chart_(o, h);
  for (size_t i = from; i < c.values.size(); i++) row_(o, c.values[i]);
  if (!all && c.total > c.values.size()) text_(o, fill(t_("Show all {0}"), std::to_string(c.total)) + "  ›", small_, MAIN);
}

void Screen::row_(lv_obj_t *parent, const ScreenValue &v) {
  lv_obj_t *r = box_(parent, LV_FLEX_FLOW_ROW);
  lv_obj_set_style_min_height(r, v.control.empty() ? 42 : 72, 0);
  lv_obj_t *n = text_(r, v.name, normal_, DIM);
  lv_obj_set_flex_grow(n, 1);
  std::string id = v.id;
  Shown s{nullptr, nullptr, "", 0};
  if (v.control == "switch") {
    s.control = lv_switch_create(r);
    switch_look(s.control);
    on_(s.control, LV_EVENT_VALUE_CHANGED, [this, id](lv_event_t *e) { change_(id, Value::boolean(lv_obj_has_state((lv_obj_t *) lv_event_get_target(e), LV_STATE_CHECKED))); });
  } else if (v.control == "select") {
    s.control = lv_dropdown_create(r);
    lv_obj_set_width(s.control, 280);
    std::string all;
    for (const std::string &x : v.options) all += (all.empty() ? "" : "\n") + x;
    lv_dropdown_set_options(s.control, all.c_str());
    choose_look(s.control, normal_);
    on_(s.control, LV_EVENT_VALUE_CHANGED, [this, id](lv_event_t *e) {
      const ScreenValue *x = find_(id);
      size_t i = lv_dropdown_get_selected((lv_obj_t *) lv_event_get_target(e));
      if (x && i < x->options.size()) change_(id, Value::string(x->options[i]));
    });
  } else if (v.control == "number") {
    auto step = [this, id](int way) {
      const ScreenValue *x = find_(id);
      auto it = shown_.find(id);
      if (!x || it == shown_.end()) return;
      // From what is shown, so that several quick touches add up.
      double now = held_.count(id) ? atof(it->second.text.c_str()) : x->value.available() ? x->value.num : x->min;
      double to = std::min(x->max, std::max(x->min, std::round((now + way * x->step) / x->step) * x->step));
      char b[32];
      snprintf(b, sizeof(b), "%g", to);
      it->second.text = b;
      show_(it->second.label, b);
      change_(id, Value::number(to));
    };
    lv_obj_set_style_min_width(button_(r, "−", [step] { step(-1); }), 76, 0);
    s.label = text_(r, "", normal_, TEXT);
    lv_obj_set_style_min_width(button_(r, "+", [step] { step(1); }), 76, 0);
  } else if (v.control == "button") {
    button_(r, t_("Run"), [this, id] { change_(id, Value::boolean(true)); });
  } else {
    s.label = text_(r, "", normal_, TEXT);
    lv_obj_set_style_text_align(s.label, LV_TEXT_ALIGN_RIGHT, 0);
    lv_obj_set_style_max_width(s.label, LV_PCT(60), 0);
  }
  shown_[v.id] = s;
}

const ScreenValue *Screen::find_(const std::string &id) const {
  for (const ScreenCard &c : data_->cards) for (const ScreenValue &v : c.values) if (v.id == id) return &v;
  return nullptr;
}
const ScreenChart *Screen::find_chart_(const std::string &id) const {
  for (const ScreenCard &c : data_->cards) for (const ScreenChart &h : c.charts) if (h.id == id) return &h;
  return nullptr;
}

// ---------------------------------------------------------------- a price list or forecast as bars
static constexpr int BARS = 130, HOURS = 32;
// At the start of a drag the finger is on something as well, and drawing for that would hold up the page.
static bool finger_stays() {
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
static std::string plain(double v) {
  char b[24];
  snprintf(b, sizeof(b), std::fabs(v) >= 100 ? "%.0f" : "%.2f", std::fabs(v) < .005 ? 0 : v);
  return b;
}
static std::string hour_text(int64_t t, bool h12, bool minutes) {
  time_t x = (time_t) t;
  tm l;
  localtime_r(&x, &l);
  char b[16];
  if (h12) strftime(b, sizeof(b), minutes ? "%I:%M %p" : "%I %p", &l); else strftime(b, sizeof(b), minutes ? "%H:%M" : "%H", &l);
  return b[0] == '0' && h12 ? b + 1 : b;
}

void Screen::chart_(lv_obj_t *parent, const ScreenChart &c) {
  lv_obj_t *b = box_(parent, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_style_pad_gap(b, 8, 0);
  lv_obj_t *caption = text_(b, "", small_, DIM);
  lv_obj_set_width(caption, LV_PCT(100));
  lv_obj_t *o = lv_obj_create(b);
  lv_obj_remove_style_all(o);
  lv_obj_set_size(o, LV_PCT(100), BARS + HOURS);
  lv_obj_remove_flag(o, LV_OBJ_FLAG_SCROLLABLE);
  std::string id = c.id;
  auto describe = [this, id, caption](int at) {        // at: -1 = all of it
    const ScreenChart *h = find_chart_(id);
    if (!h || h->slots.empty()) return;
    std::string s = h->name + ": ";
    if (at < 0) {
      auto [lo, hi] = std::minmax_element(h->slots.begin(), h->slots.end(), [](const Slot &a, const Slot &b) { return a.value < b.value; });
      s += plain(lo->value) + " – " + plain(hi->value);
    } else s = hour_text(h->slots[at].start, data_->clock_12h, true) + " – " + hour_text(h->slots[at].end, data_->clock_12h, true) + ":  " + plain(h->slots[at].value);
    show_(caption, s + " " + h->unit);
    lv_obj_set_style_text_color(caption, lv_color_hex(at < 0 ? DIM : TEXT), 0);
  };
  // A finger on the bars tells what each one is.
  auto under = [this, id, o](lv_event_t *) {
    if (!finger_stays()) return -1;
    const ScreenChart *h = find_chart_(id);
    lv_point_t p;
    lv_area_t a;
    lv_indev_get_point(lv_indev_active(), &p);
    lv_obj_get_coords(o, &a);
    if (!h || h->slots.empty()) return -1;
    int64_t t = h->slots.front().start + (h->slots.back().end - h->slots.front().start) * std::max<int32_t>(0, p.x - a.x1) / std::max<int32_t>(1, lv_area_get_width(&a));
    for (size_t i = 0; i < h->slots.size(); i++) if (t < h->slots[i].end) return (int) i;
    return (int) h->slots.size() - 1;
  };
  on_(o, LV_EVENT_PRESSING, [describe, under](lv_event_t *e) { describe(under(e)); });
  on_(o, LV_EVENT_RELEASED, [describe](lv_event_t *) { describe(-1); });
  on_(o, LV_EVENT_PRESS_LOST, [describe](lv_event_t *) { describe(-1); });
  on_(o, LV_EVENT_REFRESH, [describe](lv_event_t *) { describe(-1); });
  on_(o, LV_EVENT_DRAW_MAIN, [this, id](lv_event_t *e) {
    const ScreenChart *h = find_chart_(id);
    if (!h || h->slots.empty()) return;
    lv_layer_t *layer = lv_event_get_layer(e);
    lv_area_t a, clip = layer->_clip_area;             // drawn strip by strip: only what is in this one
    lv_obj_get_coords((lv_obj_t *) lv_event_get_target(e), &a);
    bool bars = clip.y1 < a.y1 + BARS && clip.y2 >= a.y1, hours = clip.y2 >= a.y1 + BARS;
    double lo = 0, hi = 0;
    for (const Slot &s : h->slots) { lo = std::min<double>(lo, s.value); hi = std::max<double>(hi, s.value); }
    // All of them far from zero: then only the differences are worth looking at.
    auto [low, high] = std::minmax_element(h->slots.begin(), h->slots.end(), [](const Slot &a, const Slot &b) { return a.value < b.value; });
    double span = high->value - low->value;
    if (low->value > 0 && span < 0.4 * high->value) lo = low->value - span / 4;
    if (high->value < 0 && span < -0.4 * low->value) hi = high->value + span / 4;
    if (hi == lo) hi = lo + 1;
    double base = std::min(hi, std::max(lo, 0.0));
    int64_t t0 = h->slots.front().start, all = std::max<int64_t>(1, h->slots.back().end - t0), now = time(nullptr);
    int width = lv_area_get_width(&a);
    auto x = [&](int64_t t) { return a.x1 + (int32_t) ((t - t0) * width / all); };
    auto y = [&](double v) { return a.y1 + (int32_t) std::lround((hi - v) / (hi - lo) * (BARS - 1)); };
    lv_draw_rect_dsc_t bar;
    lv_draw_rect_dsc_init(&bar);
    if (bars) for (const Slot &s : h->slots) {
      bool current = now >= s.start && now < s.end;
      bar.bg_color = lv_color_hex(current ? MAIN : now >= s.end ? 0x2B4A52 : 0x2A7F8B);
      int32_t x1 = x(s.start), x2 = x(s.end) - 1;
      if (x2 - x1 >= 4) x2 -= x2 - x1 >= 12 ? 3 : 1;   // a little air, when there is room for it
      lv_area_t r{x1, std::min(y(s.value), y(base)), std::max(x1, x2), std::max(y(s.value), y(base))};
      if (r.y2 < clip.y1 || r.y1 > clip.y2) continue;  // each piece costs time, also when nothing of it shows
      lv_draw_rect(layer, &bar, &r);
    }
    if (!hours) return;
    lv_draw_label_dsc_t label;
    lv_draw_label_dsc_init(&label);
    label.font = small_;
    label.color = lv_color_hex(DIM);
    label.text_local = 1;
    label.align = LV_TEXT_ALIGN_CENTER;
    int every = all > 5 * 86400 ? 24 : all > 86400 * 3 / 2 ? 12 : 6;
    for (int64_t t = (t0 + 3599) / 3600 * 3600; t < t0 + all; t += 3600) {
      time_t c = (time_t) t;
      tm l;
      localtime_r(&c, &l);
      if (l.tm_hour % every || l.tm_min) continue;
      std::string s = hour_text(t, data_->clock_12h, false);
      int32_t at = std::min(std::max(x(t), a.x1 + 40), a.x2 - 40);
      if (at != x(t) && x(t) - a.x1 > 12) continue;    // no room at the right edge
      lv_area_t r{at - 60, a.y1 + BARS + 6, at + 60, a.y2};
      if (at != x(t)) { r.x1 = a.x1; r.x2 = a.x1 + 100; label.align = LV_TEXT_ALIGN_LEFT; } else label.align = LV_TEXT_ALIGN_CENTER;
      label.text = s.c_str();
      lv_draw_label(layer, &label, &r);
    }
  });
  charts_[id] = o;
}

// ---------------------------------------------------------------- history: what the values were
static constexpr uint32_t COLORS[] = {0x338CED, 0xE76624, 0x00A888, 0xD28E05, 0xE24D8B, 0x0AAC23, 0x9887EF, 0xEB6263};     // as on the web page
static constexpr int PLOT = 250, STATE = 44, LEFT = 92;

void Screen::history_() {
  lv_obj_set_flex_flow(body_, LV_FLEX_FLOW_COLUMN);
  lv_obj_t *r = box_(body_, LV_FLEX_FLOW_ROW);
  lv_obj_set_flex_align(r, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
  const std::pair<const char *, std::string> spans[] = {{"day", t_("Day")}, {"week", t_("Week")}, {"month", t_("Month")}, {"year", t_("Year")}};
  for (auto &[span, name] : spans) {
    std::string to = span;
    button_(r, name, [this, to] { span_ = to; go_(Page::History); }, span_ == to);
  }
  if (!data_->curves || data_->curves->empty()) {
    lv_obj_t *c = box_(body_, LV_FLEX_FLOW_COLUMN);
    card_look(c);
    lv_obj_set_width(text_(c, t_("Nothing to show yet. Choose the values on the hub's web page, under History."), normal_, TEXT), LV_PCT(100));
    return;
  }
  for (size_t i = 0; i < data_->curves->size(); i++) curves_(body_, i);
}

void Screen::curves_(lv_obj_t *parent, size_t which) {
  auto all = data_->curves;                            // stays as long as the objects that show it
  const ScreenCurves &c = (*all)[which];
  lv_obj_t *b = box_(parent, LV_FLEX_FLOW_COLUMN);
  card_look(b);
  lv_obj_set_style_pad_gap(b, 10, 0);
  lv_obj_t *caption = text_(b, c.unit, small_, DIM), *o = lv_obj_create(b);
  lv_obj_set_width(caption, LV_PCT(100));
  lv_obj_remove_style_all(o);
  lv_obj_set_size(o, LV_PCT(100), (c.yes_no ? STATE * (int) c.lines.size() : PLOT) + HOURS);
  lv_obj_remove_flag(o, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_set_user_data(o, (void *) (intptr_t) -1);     // the place under the finger
  on_(o, LV_EVENT_PRESSING, [this, all, which, caption](lv_event_t *e) {
    if (!finger_stays()) return;
    const ScreenCurves &c = (*all)[which];
    auto *o = (lv_obj_t *) lv_event_get_target(e);
    lv_point_t p;
    lv_area_t a;
    lv_indev_get_point(lv_indev_active(), &p);
    lv_obj_get_coords(o, &a);
    int left = c.yes_no ? 0 : LEFT;
    int64_t t = c.at[0] + (c.end - c.at[0]) * std::max<int32_t>(0, p.x - a.x1 - left) / std::max<int32_t>(1, lv_area_get_width(&a) - left);
    intptr_t i = std::max<intptr_t>(0, std::upper_bound(c.at.begin(), c.at.end(), t) - c.at.begin() - 1);
    if (i == (intptr_t) lv_obj_get_user_data(o)) return;
    lv_obj_set_user_data(o, (void *) i);
    lv_obj_invalidate(o);
    time_t at = (time_t) c.at[i];
    tm l;
    localtime_r(&at, &l);
    int64_t next = i + 1 < (intptr_t) c.at.size() ? c.at[i + 1] : c.end;
    std::string s = next - at > 80000 ? std::to_string(l.tm_mday) + "/" + std::to_string(l.tm_mon + 1) : hour_text(at, data_->clock_12h, true);
    for (const ScreenCurves::Line &x : c.lines) s += "    " + x.name + "  " + (std::isnan(x.v[i]) ? "–" : c.yes_no ? std::to_string((int) std::lround(x.v[i] * 100)) + " %" : plain(x.v[i]) + " " + c.unit);
    show_(caption, s);
    lv_obj_set_style_text_color(caption, lv_color_hex(TEXT), 0);
  });
  auto leave = [all, which, caption](lv_event_t *e) {
    auto *o = (lv_obj_t *) lv_event_get_target(e);
    if ((intptr_t) lv_obj_get_user_data(o) < 0) return;
    lv_obj_set_user_data(o, (void *) (intptr_t) -1);
    lv_obj_invalidate(o);
    show_(caption, (*all)[which].unit);
    lv_obj_set_style_text_color(caption, lv_color_hex(DIM), 0);
  };
  on_(o, LV_EVENT_RELEASED, leave);
  on_(o, LV_EVENT_PRESS_LOST, leave);
  on_(o, LV_EVENT_DRAW_MAIN, [this, all, which](lv_event_t *e) { draw_curves_(e, (*all)[which], (int) (intptr_t) lv_obj_get_user_data((lv_obj_t *) lv_event_get_target(e))); });
  for (const ScreenCurves::Line &x : c.lines) {
    lv_obj_t *r = box_(b, LV_FLEX_FLOW_ROW), *key = lv_obj_create(r);
    lv_obj_remove_style_all(key);
    lv_obj_set_size(key, 22, c.meter || c.yes_no ? 18 : 6);
    lv_obj_set_style_radius(key, 3, 0);
    lv_obj_set_style_bg_color(key, lv_color_hex(COLORS[x.color & 7]), 0);
    lv_obj_set_style_bg_opa(key, LV_OPA_COVER, 0);
    lv_obj_set_flex_grow(text_(r, x.name, normal_, TEXT), 1);
    std::string s = std::isnan(x.lo) ? "–" : c.meter ? plain(x.sum) + " " + c.unit : c.yes_no ? std::to_string((int) std::lround(x.sum * 100)) + " %" : plain(x.lo) + " – " + plain(x.hi) + " " + c.unit;
    text_(r, s, normal_, DIM);
  }
}

void Screen::draw_curves_(lv_event_t *e, const ScreenCurves &c, int at) {
  lv_layer_t *layer = lv_event_get_layer(e);
  lv_area_t a, clip = layer->_clip_area;               // drawn strip by strip: only what is in this one
  lv_obj_get_coords((lv_obj_t *) lv_event_get_target(e), &a);
  int height = lv_area_get_height(&a) - HOURS, left = c.yes_no ? 0 : LEFT, width = lv_area_get_width(&a) - left, n = (int) c.at.size();
  int64_t t0 = c.at[0], all = std::max<int64_t>(1, c.end - t0);
  auto x = [&](int64_t t) { return a.x1 + left + (int32_t) ((t - t0) * width / all); };
  auto end = [&](int i) { return i + 1 < n ? c.at[i + 1] : c.end; };
  lv_draw_label_dsc_t label;
  lv_draw_label_dsc_init(&label);
  label.font = small_;
  label.color = lv_color_hex(DIM);
  label.text_local = 1;
  auto write = [&](const std::string &s, int32_t x1, int32_t y1, int32_t w, lv_text_align_t align) {
    lv_area_t r{x1, y1, x1 + w - 1, y1 + HOURS - 1};
    if (r.y2 < clip.y1 || r.y1 > clip.y2) return;
    label.text = s.c_str();
    label.align = align;
    lv_draw_label(layer, &label, &r);
  };
  lv_draw_rect_dsc_t bar;
  lv_draw_rect_dsc_init(&bar);
  auto box = [&](int32_t x1, int32_t y1, int32_t x2, int32_t y2, uint32_t color, lv_opa_t opa = LV_OPA_COVER) {
    if (y2 < clip.y1 || y1 > clip.y2 || x2 < clip.x1 || x1 > clip.x2) return;
    bar.bg_color = lv_color_hex(color);
    bar.bg_opa = opa;
    lv_area_t r{x1, y1, std::max(x1, x2), y2};
    lv_draw_rect(layer, &bar, &r);
  };

  // Along the bottom: hours, days or months.
  if (clip.y2 >= a.y1 + height) {
    double days = all / 86400.0;
    int room = std::max(2, width / 110), every = days > 100 ? (room >= 12 ? 1 : 2) : std::max(1, (int) std::ceil(days / room));
    time_t t = (time_t) t0;
    tm l;
    localtime_r(&t, &l);
    int hour = days > 1.5 ? 0 : width > 700 ? 3 : 6;
    int64_t half = c.meter && days > 1.5 ? all / n / 2 : 0;       // a bar stands for the whole day: its name goes under it
    for (int k = 0; k < 40; k++) {
      tm m = l;
      m.tm_min = m.tm_sec = 0;
      m.tm_isdst = -1;
      if (days > 100) { m.tm_mday = 1; m.tm_hour = 0; m.tm_mon += k * every; }
      else if (hour) m.tm_hour = m.tm_hour / hour * hour + k * hour;
      else { m.tm_hour = 0; m.tm_mday += k * every; }
      int64_t s = mktime(&m);
      if (s >= t0 + all) break;
      if (s < t0) continue;
      static const char *const names[] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};
      std::string w = days > 100 ? std::to_string(m.tm_mon + 1) + "/" + std::to_string(m.tm_year % 100) : hour ? hour_text(s, data_->clock_12h, false) + (data_->clock_12h ? "" : ":00") : days > 8 ? std::to_string(m.tm_mday) + "/" + std::to_string(m.tm_mon + 1) : t_(names[m.tm_wday]);
      int32_t at_x = x(s + half);
      if (at_x + 42 > a.x2 || at_x - 45 < a.x1) continue;
      write(w, at_x - 60, a.y1 + height + 6, 120, LV_TEXT_ALIGN_CENTER);
    }
  }
  if (clip.y1 > a.y1 + height || clip.y2 < a.y1) return;

  if (c.yes_no) {
    for (size_t k = 0; k < c.lines.size(); k++) {
      const ScreenCurves::Line &l = c.lines[k];
      int32_t y1 = a.y1 + (int) k * STATE, y2 = y1 + STATE - 12;
      for (int i = 0; i < n; ) {                       // the same for a while: one piece
        int j = i + 1;
        auto level = [&](int i) { return std::isnan(l.v[i]) ? -1 : (int) std::lround(l.v[i] * 8); };
        while (j < n && level(j) == level(i)) j++;
        if (level(i) == 0) box(x(c.at[i]), y1, x(end(j - 1)) - 1, y2, LINE);
        else if (level(i) > 0) box(x(c.at[i]), y1, x(end(j - 1)) - 1, y2, COLORS[l.color & 7], (lv_opa_t) (90 + level(i) * 165 / 8));
        i = j;
      }
    }
  } else {
    double lo = c.meter ? 0 : 1e30, hi = c.meter ? 0 : -1e30;
    for (const ScreenCurves::Line &l : c.lines) for (float v : l.v) if (!std::isnan(v)) { lo = std::min<double>(lo, v); hi = std::max<double>(hi, v); }
    if (lo > hi) { write(t_("Nothing was recorded in this time."), a.x1, a.y1 + height / 2 - 16, width, LV_TEXT_ALIGN_LEFT); return; }
    if (hi - lo < 1e-6) { double pad = std::fabs(hi) * .05; if (!pad) pad = 1; hi += pad; if (!c.meter) lo -= pad; }
    double raw = (hi - lo) / 4, p = std::pow(10, std::floor(std::log10(raw))), step = p * (raw <= p ? 1 : raw <= 2 * p ? 2 : raw <= 5 * p ? 5 : 10);
    lo = std::floor(lo / step + 1e-6) * step;
    hi = std::ceil(hi / step - 1e-6) * step;
    auto y = [&](double v) { return a.y1 + 12 + (int32_t) std::lround((hi - v) / (hi - lo) * (height - 20)); };
    for (double v = lo; v < hi + step / 2; v += step) {
      box(a.x1 + left, y(v), a.x2, y(v), LINE);
      char b[24];
      snprintf(b, sizeof(b), "%.5g", std::fabs(v) < step / 1000 ? 0 : v);
      write(b, a.x1, y(v) - 15, left - 14, LV_TEXT_ALIGN_RIGHT);
    }
    int count = (int) c.lines.size();
    for (int k = 0; k < count; k++) {
      const ScreenCurves::Line &l = c.lines[k];
      uint32_t color = COLORS[l.color & 7];
      if (c.meter) {
        for (int i = 0; i < n; i++) {
          if (std::isnan(l.v[i])) continue;
          int32_t x1 = x(c.at[i]), all_of_it = x(end(i)) - x1 - 2, w = std::min<int32_t>(36, std::max<int32_t>(1, all_of_it / count - 2)), from = x1 + (all_of_it + 2 - count * (w + 2)) / 2 + k * (w + 2);
          if (y(l.v[i]) < y(0)) box(from, y(l.v[i]), from + w - 1, y(0), color, at < 0 || at == i ? LV_OPA_COVER : LV_OPA_50);
        }
        continue;
      }
      lv_draw_line_dsc_t line;
      lv_draw_line_dsc_init(&line);
      line.color = lv_color_hex(color);
      line.width = 3;
      line.round_start = line.round_end = 1;
      auto middle = [&](int i) { return x((c.at[i] + end(i)) / 2); };
      for (int i = 0; i < n; i++) {
        if (std::isnan(l.v[i])) continue;
        bool next = i + 1 < n && !std::isnan(l.v[i + 1]);
        if (!next && i && !std::isnan(l.v[i - 1])) continue;
        int32_t y1 = y(l.v[i]), y2 = next ? y(l.v[i + 1]) : y1, x1 = middle(i), x2 = next ? middle(i + 1) : x1 + 2;
        if (std::max(y1, y2) + 3 < clip.y1 || std::min(y1, y2) - 3 > clip.y2) continue;
        line.p1.x = x1; line.p1.y = y1; line.p2.x = x2; line.p2.y = y2;
        lv_draw_line(layer, &line);
      }
    }
    if (at >= 0 && at < n && !c.meter) box(x((c.at[at] + end(at)) / 2), a.y1 + 8, x((c.at[at] + end(at)) / 2) + 1, a.y1 + height, DIM);
  }
}

// ---------------------------------------------------------------- new values into the page
void Screen::refresh_() {
  uint32_t now = lv_tick_get();
  for (auto it = held_.begin(); it != held_.end(); ) it = now - it->second > 4000 ? held_.erase(it) : std::next(it);
  show_(header_state_, data_->online ? "" : t_("No Wi-Fi"));
  show_(load_, data_->load);
  for (const ScreenCard &c : data_->cards) {
    for (const ScreenValue &v : c.values) {
      auto it = shown_.find(v.id);
      if (it == shown_.end() || held_.count(v.id)) continue;
      Shown &s = it->second;
      if (s.label) {
        show_(s.label, v.text);
        s.text = v.text;
        if (s.look != v.look) { s.look = v.look; lv_obj_set_style_text_color(s.label, lv_color_hex(color_of(v.look)), 0); }
      }
      if (s.control) {
        if (v.value.available()) lv_obj_remove_state(s.control, LV_STATE_DISABLED); else lv_obj_add_state(s.control, LV_STATE_DISABLED);
        if (v.control == "switch") {
          bool on = v.value.num != 0;
          if (on != lv_obj_has_state(s.control, LV_STATE_CHECKED)) { if (on) lv_obj_add_state(s.control, LV_STATE_CHECKED); else lv_obj_remove_state(s.control, LV_STATE_CHECKED); }
        } else if (v.control == "select" && !lv_dropdown_is_open(s.control)) {
          size_t i = std::find(v.options.begin(), v.options.end(), v.value.text) - v.options.begin();
          if (i < v.options.size() && i != lv_dropdown_get_selected(s.control)) lv_dropdown_set_selected(s.control, i);
        }
      }
    }
    for (const ScreenChart &h : c.charts) {
      auto it = charts_.find(h.id);
      if (it == charts_.end()) continue;
      // Again only for new numbers, or when another bar is the one of this moment.
      size_t current = 0;
      time_t t = time(nullptr);
      while (current < h.slots.size() && h.slots[current].end <= t) current++;
      auto mark = (uintptr_t) (h.rev * 1000 + current + 1);
      if ((uintptr_t) lv_obj_get_user_data(it->second) == mark) continue;
      lv_obj_set_user_data(it->second, (void *) mark);
      lv_obj_invalidate(it->second);
      if (!lv_obj_has_state(it->second, LV_STATE_PRESSED)) lv_obj_send_event(it->second, LV_EVENT_REFRESH, nullptr);
    }
  }
}

void Screen::change_(const std::string &id, const Value &v) {
  if (look_only) return;
  held_[id] = lv_tick_get() | 1;
  core_.post([this, id, v] {
    std::string err;
    if (!core_.set_value(id, v, "the screen", err)) core_.log('W', "screen", id + ": " + err);
  });
}

// ---------------------------------------------------------------- settings
lv_obj_t *Screen::times_(lv_obj_t *parent, const std::vector<int> &choices, int now, std::function<void(int)> fn) {
  lv_obj_t *d = lv_dropdown_create(parent);
  std::vector<int> all = choices;
  if (std::find(all.begin(), all.end(), now) == all.end()) all.push_back(now);
  std::string s;
  for (int t : all) s += (s.empty() ? "" : "\n") + (t == 0 ? t_("Never") : t % 60 ? fill(t_("{0} seconds"), std::to_string(t)) : t == 60 ? t_("1 minute") : fill(t_("{0} minutes"), std::to_string(t / 60)));
  lv_dropdown_set_options(d, s.c_str());
  lv_dropdown_set_selected(d, std::find(all.begin(), all.end(), now) - all.begin());
  lv_obj_set_width(d, 260);
  choose_look(d, normal_);
  on_(d, LV_EVENT_VALUE_CHANGED, [fn, all](lv_event_t *e) { fn(all[lv_dropdown_get_selected((lv_obj_t *) lv_event_get_target(e))]); });
  return d;
}
void Screen::save_() {
  ScreenSettings s = settings_;
  core_.post([this, s] {
    std::string err;
    if (!api_.set_screen(s, err)) core_.log('W', "screen", err);
  });
}

void Screen::settings_page_() {
  bool wide = wide_();
  if (!wide) lv_obj_set_flex_flow(body_, LV_FLEX_FLOW_COLUMN);
  auto card = [&](const std::string &title) {
    lv_obj_t *c = box_(body_, LV_FLEX_FLOW_COLUMN);
    if (wide) { lv_obj_set_width(c, 1); lv_obj_set_flex_grow(c, 1); }
    card_look(c);
    text_(c, title, title_, TEXT);
    return c;
  };
  auto line = [&](lv_obj_t *c, const std::string &name) {
    lv_obj_t *r = box_(c, LV_FLEX_FLOW_ROW);
    lv_obj_set_style_min_height(r, 72, 0);
    lv_obj_set_flex_grow(text_(r, name, normal_, DIM), 1);
    return r;
  };
  lv_obj_t *c = card(t_("Screen"));
  lv_obj_t *r = line(c, t_("Brightness"));
  lv_obj_t *s = lv_slider_create(r);
  lv_obj_set_size(s, 260, 18);
  lv_obj_set_style_margin_right(s, 16, 0);
  lv_obj_set_ext_click_area(s, 24);
  lv_slider_set_range(s, 5, 100);
  lv_slider_set_value(s, settings_.brightness, LV_ANIM_OFF);
  on_(s, LV_EVENT_VALUE_CHANGED, [this](lv_event_t *e) { settings_.brightness = lv_slider_get_value((lv_obj_t *) lv_event_get_target(e)); board_.backlight(settings_.brightness); });
  on_(s, LV_EVENT_RELEASED, [this](lv_event_t *) { save_(); });
  times_(line(c, t_("Show a clock after")), {0, 60, 120, 300, 600, 1800}, settings_.clock_after, [this](int v) { settings_.clock_after = v; save_(); });
  times_(line(c, t_("Turn off after")), {0, 300, 600, 900, 1800, 3600}, settings_.off_after, [this](int v) { settings_.off_after = v; save_(); });
  button_(line(c, t_("Direction")), t_("Turn the picture"), [this] {
    ScreenSettings n = settings_;
    n.rotation = (n.rotation + 90) % 360;
    use(n);
    core_.post([this, n] { std::string err; api_.set_screen(n, err); });
  });

  c = card(t_("This hub"));
  auto fact = [&](const std::string &name, const std::string &value) {
    lv_obj_t *f = box_(c, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_grow(text_(f, name, normal_, DIM), 1);
    return text_(f, value, normal_, TEXT);
  };
  fact(t_("Wi-Fi"), data_->online ? data_->network : t_("Not connected"));
  load_ = fact(t_("Processor and memory in use"), data_->load);
  if (!data_->version.empty()) fact(t_("Version"), data_->version);
  if (!data_->address.empty()) {
    lv_obj_t *q = box_(c, LV_FLEX_FLOW_ROW);
    lv_obj_t *l = text_(q, t_("Everything else is on the hub's web page. Scan this with your phone:") + "\n\nhttp://" + data_->address, normal_, DIM);
    lv_obj_set_flex_grow(l, 1);
    qr(q, "http://" + data_->address, 220);
  }
}

// ---------------------------------------------------------------- a new hub: how to reach it
void Screen::setup_() {
  bool wide = wide_();
  lv_obj_t *p = box_(lv_screen_active(), LV_FLEX_FLOW_COLUMN);
  lv_obj_set_size(p, LV_PCT(100), LV_PCT(100));
  lv_obj_set_flex_align(p, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
  lv_obj_set_style_pad_gap(p, 36, 0);
  lv_obj_set_style_pad_all(p, 40, 0);
  text_(p, t_("Welcome to Kopplo OS"), big_, TEXT);
  lv_obj_t *steps = box_(p, wide ? LV_FLEX_FLOW_ROW : LV_FLEX_FLOW_COLUMN);
  lv_obj_set_flex_align(steps, LV_FLEX_ALIGN_SPACE_EVENLY, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER);
  lv_obj_set_style_pad_gap(steps, 36, 0);
  auto step = [&](const std::string &words, const std::string &code, const std::string &below) {
    lv_obj_t *s = box_(steps, LV_FLEX_FLOW_COLUMN);
    lv_obj_set_width(s, wide ? 480 : LV_PCT(100));
    lv_obj_set_flex_align(s, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
    lv_obj_t *l = text_(s, words, normal_, DIM);
    lv_obj_set_width(l, LV_PCT(100));
    lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_CENTER, 0);
    qr(s, code, 290);
    text_(s, below, normal_, TEXT);
  };
  if (!data_->setup_name.empty()) {
    step(t_("1. Join the hub's Wi-Fi with your phone"), "WIFI:T:nopass;S:" + data_->setup_name + ";;", data_->setup_name);
    step(t_("2. Then open this page"), "http://192.168.4.1", "http://192.168.4.1");
  } else if (!data_->address.empty()) step(t_("Open this page on your phone or computer, in the same Wi-Fi"), "http://" + data_->address, "http://" + data_->address);
  else text_(steps, t_("Starting"), normal_, DIM);
}

// ---------------------------------------------------------------- the clock
void Screen::clock_page_() {
  clock_ = lv_obj_create(nullptr);
  lv_obj_set_style_bg_color(clock_, lv_color_hex(0), 0);
  lv_obj_remove_flag(clock_, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_t *b = box_(clock_, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_flex_align(b, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
  lv_obj_center(b);
  clock_time_ = text_(b, "", huge_, TEXT);
  clock_date_ = text_(b, "", title_, DIM);
  clock_values_ = text_(b, "", title_, MAIN);
}
void Screen::tell_time_() {
  time_t t = time(nullptr);
  if (t / 60 == minute_ || !data_) return;
  minute_ = t / 60;
  bool known = t > 1700000000;
  std::string now = known ? hour_text(t, data_->clock_12h, true) : "";
  if (state_ == State::Awake) { show_(header_time_, now); refresh_(); return; }
  static const char *const days[] = {"Sunday", "Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday"};
  static const char *const months[] = {"January", "February", "March", "April", "May", "June", "July", "August", "September", "October", "November", "December"};
  tm l;
  localtime_r(&t, &l);
  show_(clock_time_, now);
  show_(clock_date_, known ? t_(days[l.tm_wday]) + " " + std::to_string(l.tm_mday) + " " + t_(months[l.tm_mon]) : t_("The clock is not set yet"));
  // The first number of the first packages: the price, the temperature, the power.
  std::string s;
  int n = 0;
  for (const ScreenCard &c : data_->cards) {
    if (n == 3 || c.values.empty() || c.values[0].value.type != ValueType::Number) continue;
    s += (n++ ? "     " : "") + c.values[0].text;
  }
  show_(clock_values_, s);
}

}  // namespace kopplo
