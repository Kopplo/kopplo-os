#include "kopplo/screen.h"
#include <algorithm>
#include <cmath>
#include <ctime>
#include "parts.h"

extern "C" const uint8_t kopplo_font_normal[], kopplo_font_bold[], kopplo_font_end[];

namespace kopplo {

static std::string find_text(const Texts *texts, const char *text) {
  if (!texts) return text;
  auto it = texts->find(text);
  return it == texts->end() ? text : it->second;
}
std::string Screen::t_(const char *text) const { return find_text(data_ ? data_->texts.get() : nullptr, text); }
std::string Screen::tc_(const char *text) const { return find_text(texts_.get(), text); }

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
    bool down = s.board_.touch(s.x_, s.y_);
    if (down && s.pressed_) s.follow_();
    else if (down) { s.at_x_ = s.x_; s.at_y_ = s.y_; }
    s.pressed_ = down;
    if (down && s.state_ != State::Awake) s.swallow_ = true;
    if (s.swallow_) {
      if (down) lv_display_trigger_activity(s.display_);
      else s.swallow_ = false;
      down = false;
    }
    d->point.x = std::lround(s.at_x_);
    d->point.y = std::lround(s.at_y_);
    d->state = down ? LV_INDEV_STATE_PRESSED : LV_INDEV_STATE_RELEASED;
  });
  // Read by loop(), right before a picture is drawn, so that it shows where the finger is now. A picture
  // waits for the glass by itself, so the timer that starts it need not.
  finger_ = finger;
  lv_timer_pause(lv_indev_get_read_timer(finger));
  lv_timer_set_period(lv_display_get_refr_timer(display), 4);
  glide_.start(finger);
  clock_page_();
  board_.backlight(settings_.brightness);
}

void Screen::use(const ScreenSettings &s) {
  std::lock_guard<std::mutex> l(mu_);
  new_settings_ = s;
  have_settings_ = true;
}

uint32_t Screen::loop() {
  bool changed, turned = false;
  { std::lock_guard<std::mutex> l(mu_);
    changed = have_settings_ && (settings_.brightness != new_settings_.brightness || settings_.clock_after != new_settings_.clock_after ||
                                 settings_.off_after != new_settings_.off_after || settings_.rotation != new_settings_.rotation || !data_);
    turned = changed && settings_.rotation != new_settings_.rotation;
    if (changed) settings_ = new_settings_;
    have_settings_ = false; }
  if (changed) {
    if (turned) leave_all_();                          // panels are made for one shape
    board_.rotate(settings_.rotation);
    if (state_ == State::Awake) board_.backlight(settings_.brightness);
    redraw_ = true;
    went_ = lv_tick_get() - 3000;                      // the old page has the wrong shape now: don't wait for the answer
  }
  if (state_ == State::Off) {                          // nothing is drawn: only look for a finger
    if (!board_.touch(x_, y_)) return 80;
    swallow_ = true;
    lv_display_trigger_activity(display_);
  }
  uint32_t idle = lv_display_get_inactive_time(display_) / 1000, least = panels_.empty() ? 0 : 600;       // time to go and find a password
  auto over = [idle, least](int limit) { return limit > 0 && idle >= std::max<uint32_t>(limit, least); };
  // While the hub is being set up there is something to read, so the picture stays.
  bool stay = data_ && data_->setup;
  state_to_(stay ? State::Awake : over(settings_.off_after) ? State::Off : over(settings_.clock_after) ? State::Clock : State::Awake);
  if (state_ == State::Off) return 80;

  uint32_t now = lv_tick_get();
  if (!moving_ || state_ != State::Awake) still_at_ = now;
  // New values can wait while the page is in motion: building it anew takes several pictures' time. A finger
  // that just rests there does not hold them back for ever.
  spent[0] = spent[1] = 0;
  if (now - still_at_ < 10000 && now != still_at_) return move_();
  take_();
  do_inbox_();
  uint32_t pace = state_ == State::Clock ? 5000 : 1000;
  if (!waiting_ && (!asked_ || now - asked_ >= pace)) { asked_ = now | 1; ask_(); }
  tell_time_();
  spent[0] = lv_tick_get() - now;
  if (redraw_ && data_ && state_ == State::Awake && panels_.empty()) {
    // The answer comes in an instant. Until then the page stays, and only the menu shows that the finger was felt.
    if (data_->page != wanted_() && now - went_ < 3000 && body_) light_menu_(); else { redraw_ = false; draw_(); }
  }
  spent[1] = lv_tick_get() - now - spent[0];
  if (spent[1] > 400) core_.post([this, ms = spent[1], page = wanted_()] { core_.log('I', "screen", "The page " + (page.empty() ? "home" : page) + " took " + std::to_string(ms) + " ms to build"); });
  uint32_t wait = move_(idle >= 3 ? 40 : 8);
  if (moving_ && state_ == State::Awake) return wait;
  if (state_ == State::Clock) return 60;
  return wait >= 10 && idle >= 3 ? 40 : wait;
}

uint32_t Screen::move_(uint32_t pace_of_touch) {
  if (moving_ || lv_tick_get() - felt_at_ >= pace_of_touch) {
    uint32_t at = moving_ ? board_.next_picture() : lv_tick_get() * 1000;
    felt_at_ = lv_tick_get();
    passed_ = std::clamp<int32_t>(at - made_for_, 1000, 100000) / 1e6f;
    made_for_ = at;
    lv_indev_read(finger_);
    moving_ = glide_.step(at, y_, board_.reach());
  }
  uint32_t begin = lv_tick_get(), wait = lv_timer_handler();                  // "never" when LVGL has nothing to do, but a finger can come
  spent[2] = lv_tick_get() - begin;
  return moving_ ? 0 : std::clamp<uint32_t>(wait, 1, 10);
}

// The chip tells of the finger in steps of its own, which do not fit the pictures. So the page follows it
// a little softly, and never by more than can be drawn in time: then it is behind for a moment, but does not jump.
void Screen::follow_() {
  float share = 1 - std::exp(-passed_ / 0.015f), most = board_.reach();
  auto near = [&](float &at, int to) {
    at += std::clamp((to - at) * share, -most, most);
    if (std::fabs(to - at) < 0.6f) at = to;
  };
  near(at_x_, x_);
  near(at_y_, y_);
}

void Screen::state_to_(State s) {
  if (s == state_) return;
  State before = state_;
  state_ = s;
  if (s == State::Off) { board_.backlight(0); return; }
  if (s == State::Clock) {
    leave_all_();
    open_until_ = 0;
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
    menu_buttons_.clear();
    body_ = header_time_ = header_state_ = flow_ = nullptr;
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
    case Page::History: return (energy_ ? "/energy/" : "/history/") + span_ + "/" + std::to_string(back_);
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
  above_ = p == Page::Package && page_ == p && package_.find('/') == std::string::npos && package.find('/') != std::string::npos ? package_ : "";
  page_ = p;
  package_ = package;
  asked_ = 0;
  went_ = lv_tick_get();
  redraw_ = true;
}

// What decides which objects there are; everything else can be changed in place.
std::string Screen::structure_() const {
  const ScreenData &d = *data_;
  std::string s = std::to_string((int) page_) + package_ + d.page + (d.setup ? "S" + d.setup_name + d.address : "") + (d.safe_mode ? "!" : "") + std::to_string(d.proposals) + d.name + (d.new_versions ? "N" : "") + std::to_string(d.searched);
  if (page_ == Page::Settings) return s + d.shape;
  if (page_ == Page::Automations) s += lab_ ? "L" : "A";
  if (d.energy) s += "\n" + std::to_string((uintptr_t) d.energy->used.get()) + (d.energy->solar ? "s" : "") + (d.energy->grid ? "g" : "") + (d.energy->battery ? "b" : "");
  if (d.curves) s += "\n" + std::to_string((uintptr_t) d.curves.get());
  for (const ScreenFound &f : d.found) s += "\n" + f.id + f.devices + (f.installed ? "1" : "");
  for (const ScreenItem &i : d.items) s += "\n" + i.id + "\t" + i.name + "\t" + i.state + "\t" + i.text + "\t" + i.note + "\t" + i.small + "\t" + i.update + (i.on ? '1' : '0');
  for (const ScreenCard &c : d.cards) {
    s += "\n" + c.id + c.name + c.over + c.room + c.note + std::to_string(c.total);
    for (const ScreenValue &v : c.values) s += "\t" + v.id + v.name + v.control + (v.beside.empty() ? "" : "+") + std::to_string(v.options.size());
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
  body_ = header_time_ = header_state_ = flow_ = nullptr;
  menu_buttons_.clear();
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
  if (data_->page != wanted_()) {}                     // the answer is on its way
  else if (page_ == Page::Settings) settings_page_();
  else if (page_ == Page::History) { if (energy_) energy_page_(); else history_(); }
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
    to_the_left(m);
  }
  const std::pair<Page, std::string> all[] = {{Page::Home, t_("Home")}, {Page::History, t_("History")}, {Page::Integrations, t_("Integrations")}, {Page::Automations, t_("Automations")}, {Page::Addons, t_("Add-ons")}, {Page::Settings, t_("Settings")}};
  for (auto &[page, name] : all) {
    Page to = page;
    lv_obj_t *b = button_(m, name, [this, to] { back_ = 0; go_(to); });
    lv_obj_t *l = lv_obj_get_child(b, 0);
    lv_obj_set_style_text_font(l, font, 0);
    lv_obj_set_style_bg_color(b, lv_color_hex(LINE), 0);
    menu_buttons_.push_back({page, b});
    if (page == Page::Settings && data_->new_versions) {         // a dot: there are updates
      lv_obj_t *dot = lv_obj_create(b);
      lv_obj_remove_style_all(dot);
      lv_obj_add_flag(dot, LV_OBJ_FLAG_IGNORE_LAYOUT);
      lv_obj_set_size(dot, 12, 12);
      lv_obj_set_style_radius(dot, 6, 0);
      lv_obj_set_style_bg_color(dot, lv_color_hex(MAIN), 0);
      lv_obj_set_style_bg_opa(dot, LV_OPA_COVER, 0);
      lv_obj_align(dot, LV_ALIGN_TOP_RIGHT, 0, 0);
    }
    lv_obj_set_style_pad_hor(b, wide_() ? 16 : 4, 0);
  }
  light_menu_();
}
void Screen::light_menu_() {
  Page here = page_ == Page::Package ? from_ : page_;
  for (auto &[page, b] : menu_buttons_) {
    lv_opa_t opa = page == here ? LV_OPA_COVER : LV_OPA_TRANSP;
    if (lv_obj_get_style_bg_opa(b, LV_PART_MAIN) == opa && lv_obj_has_flag(b, LV_OBJ_FLAG_USER_1)) continue;
    lv_obj_add_flag(b, LV_OBJ_FLAG_USER_1);
    lv_obj_set_style_text_color(lv_obj_get_child(b, 0), lv_color_hex(page == here ? MAIN : DIM), 0);
    lv_obj_set_style_bg_opa(b, opa, 0);
  }
}

// So many columns as there is room for, up to `most`. A card goes into the shortest.
std::vector<lv_obj_t *> Screen::columns_(int most) {
  std::vector<lv_obj_t *> all;
  for (int i = 0; i < (wide_() ? most : 1); i++) {
    lv_obj_t *c = box_(body_, LV_FLEX_FLOW_COLUMN);
    if (most == 1) lv_obj_set_width(c, LV_PCT(100)); else { lv_obj_set_width(c, 1); lv_obj_set_flex_grow(c, 1); }
    lv_obj_set_style_pad_gap(c, GAP, 0);
    all.push_back(c);
  }
  return all;
}
// Something that is done at once. Only a mistake is told.
void Screen::act_(const std::string &method, const std::string &path, const std::string &body) {
  call_(method, path, body, [this](int status, JsonDocument &d) { asked_ = 0; if (status != 200) tell_(t_("That did not work"), t_(d["error"] | "")); });
}

// Integrations, automations or add-ons, with the same buttons as on the web page.
void Screen::list_() {
  bool automations = page_ == Page::Automations, addons = page_ == Page::Addons;
  lv_obj_set_flex_flow(body_, LV_FLEX_FLOW_ROW_WRAP);
  lv_obj_t *top = box_(body_, LV_FLEX_FLOW_ROW);
  if (automations) {
    lv_obj_t *tabs = box_(top, LV_FLEX_FLOW_ROW);
    as_wide_as_needed(tabs);
    button_(tabs, t_("Automations"), [this] { lab_ = false; go_(Page::Automations); }, !lab_);
    button_(tabs, t_("Lab"), [this] { lab_ = true; go_(Page::Automations); }, lab_);
  } else text_(top, addons ? t_("Add-ons") : t_("Integrations"), title_, TEXT);
  if (automations && !lab_) button_(top, "+ " + t_("New automation"), [this] { new_automation_(); }, true);
  if (!automations) button_(top, "+ " + (addons ? t_("Add add-on") : t_("Add integration")), [this, addons] { add_(addons ? "addon" : "integration"); }, true);
  int searched = data_->searched;
  if (!data_->found.empty() || (page_ == Page::Integrations && searched > -3)) {     // adding these needs no typing
    lv_obj_t *c = box_(body_, LV_FLEX_FLOW_COLUMN);
    card_look(c);
    if (!data_->found.empty()) text_(c, t_("Found on your network"), title_, TEXT);
    for (const ScreenFound &f : data_->found) {
      lv_obj_t *r = box_(c, LV_FLEX_FLOW_ROW), *names = box_(r, LV_FLEX_FLOW_COLUMN);
      lv_obj_set_flex_grow(names, 1);
      lv_obj_set_style_pad_gap(names, 2, 0);
      text_(names, f.name, normal_, TEXT);
      words_(names, f.devices, DIM);
      std::string id = f.id;
      button_(r, t_("Ignore"), [this, id] { act_("POST", "/api/found", "{\"id\":\"" + id + "\",\"ignore\":true}"); });
      button_(r, t_("Add"), [this, id, there = f.installed] { if (there) act_("POST", "/api/found", "{\"id\":\"" + id + "\"}"); else install_(id); }, true);
    }
    if (page_ == Page::Integrations && searched > -3) {
      lv_obj_t *r = box_(c, LV_FLEX_FLOW_ROW);
      std::string say = searched == -2 ? t_("Asking every address on your network. This takes up to a minute.")
                      : searched == -1 ? t_("Is something missing? Not every device makes itself known.")
                      : (searched == 1 ? t_("1 device answered.") : fill(t_("{0} devices answered."), std::to_string(searched))) + " " + t_("Those with a battery sleep most of the time: press their button, then search again. Devices on a guest network cannot be seen.");
      lv_obj_t *l = words_(r, say, DIM);
      lv_obj_set_flex_grow(l, 1);
      if (searched != -2) button_(r, searched >= 0 ? t_("Search again") : t_("Search the network"), [this] { act_("POST", "/api/found", "{\"search\":true}"); });
    }
  }
  if (data_->items.empty() || lab_ || addons) {
    lv_obj_t *c = box_(body_, LV_FLEX_FLOW_COLUMN);
    card_look(c);
    words_(c, lab_ ? t_("Small programs in Lua, written by you or by your own AI, for anything the automations cannot do. They are written on the hub's web page.")
             : automations ? t_("Let the hub do things by itself: when electricity is cheap, when it gets dark, or when a room is too warm.")
             : addons ? t_("An integration connects to a device or a service. An add-on connects to nothing: it works something out from the values you already have, such as the cheapest hours of the day.")
             : t_("Integrations connect the hub to your devices and to services such as weather and electricity prices."), DIM);
  }
  auto column = columns_(2);
  std::vector<int> height(column.size());
  for (const ScreenItem &i : data_->items) {
    size_t c = std::min_element(height.begin(), height.end()) - height.begin();
    card_of_(column[c], i);
    auto lines = [](const std::string &s) { return (int) (s.size() + 37) / 38; };
    height[c] += 230 + 36 * (lines(i.text) + lines(i.note)) + (i.update.empty() ? 0 : 84);
  }
}
void Screen::card_of_(lv_obj_t *parent, const ScreenItem &i) {
  std::string id = i.id, name = i.name;
  lv_obj_t *o = box_(parent, LV_FLEX_FLOW_COLUMN), *r = box_(o, LV_FLEX_FLOW_ROW);
  card_look(o);
  lv_obj_set_style_pad_gap(o, 12, 0);
  lv_obj_set_flex_grow(text_(r, name, title_, TEXT), 1);
  if (i.package) {
    text_(r, i.state, normal_, color_of(i.look));
    lv_obj_add_flag(o, LV_OBJ_FLAG_CLICKABLE);         // its values
    on_(o, LV_EVENT_CLICKED, [this, id](lv_event_t *) { go_(Page::Package, id); });
  } else {
    lv_obj_t *s = lv_switch_create(r);
    switch_look(s);
    if (i.on) lv_obj_add_state(s, LV_STATE_CHECKED);
    on_(s, LV_EVENT_VALUE_CHANGED, [this, id](lv_event_t *e) {
      bool on = lv_obj_has_state((lv_obj_t *) lv_event_get_target(e), LV_STATE_CHECKED);
      if (!look_only) core_.post([this, id, on] { std::string err; if (!core_.automations.turn(id, on, err)) core_.log('W', "screen", err); core_.touch(); });
      asked_ = 0;
    });
  }
  if (!i.text.empty()) words_(o, i.text, i.package ? DIM : TEXT);
  if (!i.note.empty()) words_(o, i.note, i.note_look == 'm' ? MAIN : color_of(i.note_look));
  if (!i.small.empty()) words_(o, i.small, DIM, small_);
  lv_obj_t *b = box_(o, LV_FLEX_FLOW_ROW_WRAP);
  to_the_left(b);
  auto remove = [&](std::function<void()> fn) { lv_obj_set_style_text_color(lv_obj_get_child(button_(b, t_("Remove"), std::move(fn)), 0), lv_color_hex(BAD), 0); };
  if (i.package) {
    if (!i.update.empty()) button_(b, fill(t_("Update to {0}"), i.update), [this, id] { install_(id); }, true);
    if (i.settings) button_(b, t_("Settings"), [this, id] { package_settings_(id, false); }, i.needs_settings);
    button_(b, i.on ? t_("Turn off") : t_("Turn on"), [this, id, on = i.on] { act_("POST", "/api/packages/" + id + (on ? "/disable" : "/enable")); });
    if (i.settings && !i.needs_settings) button_(b, t_("Add another"), [this, id] {
      owner_([this, id] {
        call_("POST", "/api/packages/" + id + "/again", "", [this](int status, JsonDocument &d) {
          asked_ = 0;
          if (status != 200) return tell_(t_("That did not work"), t_(d["error"] | ""));
          leave_all_();
          package_settings_(d["id"] | "", true);
        });
      });
    });
    remove([this, id, name] { remove_(id, name); });
    return;
  }
  button_(b, t_("Change"), [this, id] { change_automation_(id); });
  button_(b, t_("Run now"), [this, id] { act_("POST", "/api/automations/" + id + "/run"); });
  remove([this, id, name, active = i.active] {
    owner_([this, id, name, active] { confirm_(fill(t_("Remove {0}?"), name), active ? t_("It is active now, so it first does what it does afterwards.") : t_("It is deleted from the hub."), t_("Remove"), true, [this, id] { send_("DELETE", "/api/automations/" + id, "", [this] { leave_all_(); }); }); });
  });
}

void Screen::home_() {
  bool all = page_ == Page::Package;
  bool several = all && (data_->cards.size() > 1 || (!data_->cards.empty() && data_->cards[0].id.find('/') == std::string::npos));     // the devices of one package
  lv_obj_set_flex_flow(body_, LV_FLEX_FLOW_ROW_WRAP);
  auto column = columns_(all ? 1 : 2);
  std::vector<int> height(column.size());
  auto notice = [&](const std::string &s, uint32_t color) {
    lv_obj_t *c = box_(column[0], LV_FLEX_FLOW_COLUMN);
    card_look(c);
    lv_obj_t *l = text_(c, s, normal_, color);
    lv_obj_set_width(l, LV_PCT(100));
    height[0] += 130;
  };
  if (all) {
    lv_obj_t *r = box_(column[0], LV_FLEX_FLOW_ROW);
    button_(r, "‹  " + t_("Back"), [this] { if (above_.empty()) go_(from_); else go_(Page::Package, std::string(above_)); });
    lv_obj_set_flex_grow(text_(r, data_->cards.empty() ? "" : several ? data_->title : data_->cards[0].name, title_, TEXT), 1);
    if (data_->cards.size() == 1 && data_->cards[0].total) button_(r, t_("Names and room"), [this, id = data_->cards[0].id] { names_(id); });
  }
  if (data_->safe_mode) notice(t_("Safe mode: the hub restarted several times, so packages are not running. Remove the one you added last, under Integrations."), BAD);
  if (data_->proposals) notice(t_("Your AI has made something. Open the hub's web page to look at it and decide."), MAIN);
  if (data_->cards.empty()) notice(all ? t_("Nothing to show. It is off, or it has no values yet.") : t_("Nothing here yet. Add your first integration, and its values are shown here."), TEXT);
  if (data_->cards.empty() && !all) button_(column[0], "+ " + t_("Add integration"), [this] { go_(Page::Integrations); add_("integration"); }, true);
  if (several) { column = columns_(2); height.assign(column.size(), 0); }
  for (const ScreenCard &c : data_->cards) {
    size_t i = std::min_element(height.begin(), height.end()) - height.begin();
    draw_card_(column[i], c, all && !several);
    height[i] += 160 + 58 * (int) c.values.size() + 240 * (int) c.charts.size();
  }
  if (!all && data_->cards.size() > 1) {
    lv_obj_t *r = box_(body_, LV_FLEX_FLOW_ROW);
    to_the_left(r);
    button_(r, t_("Arrange"), [this] { arrange_(); });
  }
}

void Screen::draw_card_(lv_obj_t *parent, const ScreenCard &c, bool all) {
  lv_obj_t *o = box_(parent, LV_FLEX_FLOW_COLUMN);
  card_look(o);
  if (!all) {
    lv_obj_t *names = c.over.empty() ? o : box_(o, LV_FLEX_FLOW_COLUMN);
    if (!c.over.empty()) { lv_obj_set_style_pad_gap(names, 0, 0); text_(names, c.over, small_, DIM); }
    text_(names, c.name, title_, TEXT);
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
  std::string id = v.id, name = v.name;
  auto narrow = [&v](lv_obj_t *b) {                     // where the temperature stands beside it
    lv_obj_set_style_min_width(b, v.beside.empty() ? 76 : 64, 0);
    if (!v.beside.empty()) lv_obj_set_style_pad_hor(b, 0, 0);
  };
  if (!v.beside.empty()) { lv_label_set_long_mode(n, LV_LABEL_LONG_MODE_DOTS); lv_obj_set_height(n, lv_font_get_line_height(normal_)); }
  if (!v.beside.empty()) lv_obj_set_style_pad_gap(r, 8, 0);
  if (!v.beside.empty()) shown_["~" + id] = {text_(r, "", normal_, TEXT), nullptr, "", 0};
  if (!v.card.empty()) {
    lv_obj_add_flag(r, LV_OBJ_FLAG_CLICKABLE);         // the room's own page
    on_(r, LV_EVENT_CLICKED, [this, card = v.card](lv_event_t *) { go_(Page::Package, card); });
  } else if (page_ == Page::Package && (v.kind == 'n' || v.kind == 'b') && v.control != "button") {
    lv_obj_add_flag(r, LV_OBJ_FLAG_CLICKABLE);         // how it has been
    on_(r, LV_EVENT_CLICKED, [this, id, name](lv_event_t *) { info_(id, name); });
  }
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
    narrow(button_(r, "−", [step] { step(-1); }));
    lv_obj_t *type = button_(r, "", [this, id] {
      const ScreenValue *x = find_(id);
      if (!x) return;
      std::string from = plain(x->min) + " – " + plain(x->max) + " " + x->unit;
      type_(x->name, x->value.available() ? plain_number(x->value.num) : "", Typing::Number, x->max > x->min ? from : "", [this, id](const std::string &s, std::string &err) {
        const ScreenValue *x = find_(id);
        double v = atof(s.c_str());
        if (!x || s.find_first_of("0123456789") == std::string::npos || (x->max > x->min && (v < x->min || v > x->max))) { err = t_("That is outside what it can be."); return false; }
        change_(id, Value::number(v));
        return true;
      });
    });
    lv_obj_set_style_bg_opa(type, LV_OPA_TRANSP, 0);
    lv_obj_set_style_pad_hor(type, 6, 0);
    if (!v.beside.empty()) lv_obj_set_style_min_width(type, 112, 0);
    s.label = lv_obj_get_child(type, 0);
    narrow(button_(r, "+", [step] { step(1); }));
  } else if (v.control == "text") {
    s.label = lv_obj_get_child(button_(r, "", [this, id] {
      const ScreenValue *x = find_(id);
      if (x) type_(x->name, x->value.text, Typing::Text, "", [this, id](const std::string &s, std::string &) { change_(id, Value::string(s)); return true; });
    }), 0);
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
  auto told = std::make_shared<int>(-1);               // the same again would only be drawn again
  on_(o, LV_EVENT_PRESSING, [describe, under, told](lv_event_t *e) { if (int i = under(e); i != *told) describe(*told = i); });
  auto leave = [describe, told](lv_event_t *) { if (*told != -1) describe(*told = -1); };
  on_(o, LV_EVENT_RELEASED, leave);
  on_(o, LV_EVENT_PRESS_LOST, leave);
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
static constexpr int PLOT = 250, STATE = 44, LEFT = 92;

// Values or energy, the length of time, and which one.
void Screen::history_tabs_() {
  lv_obj_set_flex_flow(body_, LV_FLEX_FLOW_COLUMN);
  lv_obj_t *r = box_(body_, LV_FLEX_FLOW_ROW);
  to_the_left(r);
  button_(r, t_("Values"), [this] { energy_ = false; back_ = 0; go_(Page::History); }, !energy_);
  button_(r, t_("Energy"), [this] { energy_ = true; back_ = 0; go_(Page::History); }, energy_);
  lv_obj_set_flex_grow(box_(r, LV_FLEX_FLOW_ROW), 1);
  if (!wide_()) { r = box_(body_, LV_FLEX_FLOW_ROW); to_the_left(r); }
  for (auto &x : spans_()) {
    std::string to = x.first;
    button_(r, x.second, [this, to] { span_ = to; back_ = 0; go_(Page::History); }, span_ == to);
  }
  const auto curves = energy_ ? data_->energy && data_->energy->used ? data_->energy->used->curves : nullptr : data_->curves;
  std::string when = energy_ ? "" : t_("Last 24 hours");
  if (curves && !curves->empty() && (energy_ || back_ || span_ != "day")) {
    auto day = [this](int64_t t) { time_t x = (time_t) t; tm l; localtime_r(&x, &l); return std::to_string(l.tm_mday) + "/" + std::to_string(l.tm_mon + 1) + (span_ == "year" ? " " + std::to_string(l.tm_year + 1900) : ""); };
    const ScreenCurves &c = curves->front();
    when = day(c.at[0]);
    if (day(c.end - 1) != when) when += " – " + day(c.end - 1);
  }
  r = box_(body_, LV_FLEX_FLOW_ROW);
  button_(r, "‹", [this] { if (back_ < 400) back_++; go_(Page::History); });
  text_(r, when, small_, DIM);
  lv_obj_t *later = button_(r, "›", [this] { if (back_) back_--; go_(Page::History); });
  if (!back_) lv_obj_add_state(later, LV_STATE_DISABLED);
  lv_obj_set_flex_grow(box_(r, LV_FLEX_FLOW_ROW), 1);  // the rest to the right
  if (!energy_) button_(r, t_("Choose values"), [this] { choose_values_(); }, true);
}

void Screen::history_() {
  history_tabs_();
  if (!data_->curves || data_->curves->empty()) {
    lv_obj_t *c = box_(body_, LV_FLEX_FLOW_COLUMN);
    card_look(c);
    lv_obj_set_width(text_(c, t_("Choose the values you want to see as curves."), normal_, TEXT), LV_PCT(100));
    return;
  }
  for (size_t i = 0; i < data_->curves->size(); i++) curves_(body_, data_->curves, i);
}
std::vector<std::pair<std::string, std::string>> Screen::spans_() const { return {{"day", t_("Day")}, {"week", t_("Week")}, {"month", t_("Month")}, {"year", t_("Year")}}; }

void Screen::curves_(lv_obj_t *parent, std::shared_ptr<const std::vector<ScreenCurves>> all, size_t which) {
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
    if (c.stacked && !(x.sum > 0)) continue;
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
    if (c.stacked) for (int i = 0; i < n; i++) {
      double up = 0, down = 0;
      for (const ScreenCurves::Line &l : c.lines) if (l.v[i] > 0) (l.below ? down : up) += l.v[i];
      hi = std::max(hi, up); lo = std::min(lo, -down);
    }
    if (lo > hi) { write(t_("Nothing was recorded in this time."), a.x1, a.y1 + height / 2 - 16, width, LV_TEXT_ALIGN_LEFT); return; }
    if (hi - lo < 1e-6) { double pad = std::fabs(hi) * .05; if (!pad) pad = 1; hi += pad; if (!c.meter) lo -= pad; }
    double raw = (hi - lo) / 4, p = std::pow(10, std::floor(std::log10(raw))), step = p * (raw <= p ? 1 : raw <= 2 * p ? 2 : raw <= 5 * p ? 5 : 10);
    lo = std::floor(lo / step + 1e-6) * step;
    hi = std::ceil(hi / step - 1e-6) * step;
    auto y = [&](double v) { return a.y1 + 12 + (int32_t) std::lround((hi - v) / (hi - lo) * (height - 20)); };
    for (double v = lo; v < hi + step / 2; v += step) {
      box(a.x1 + left, y(v), a.x2, y(v), LINE);
      char b[24];
      snprintf(b, sizeof(b), "%.5g", std::fabs(v) < step / 1000 ? 0 : c.stacked ? std::fabs(v) : v);
      write(b, a.x1, y(v) - 15, left - 14, LV_TEXT_ALIGN_RIGHT);
    }
    int count = (int) c.lines.size();
    if (c.stacked) {
      for (int i = 0; i < n; i++) {
        const int32_t x1 = x(c.at[i]), room = x(end(i)) - x1, w = std::min<int32_t>(36, std::max<int32_t>(2, room - 4)), from = x1 + (room - w) / 2;
        double up = 0, down = 0;
        for (const ScreenCurves::Line &l : c.lines) {
          if (!(l.v[i] > 0)) continue;
          double &base = l.below ? down : up;
          const double top = base + (l.below ? -l.v[i] : l.v[i]);
          int32_t y1 = std::min(y(top), y(base)), y2 = std::max(y(top), y(base)) - 1;
          if (y2 - y1 > 4 && base != 0) (l.below ? y1 : y2) += l.below ? 2 : -2;      // a small space between them
          if (y2 >= y1) box(from, y1, from + w - 1, y2, COLORS[l.color & 7], at < 0 || at == i ? LV_OPA_COVER : LV_OPA_50);
          base = top;
        }
      }
      box(a.x1 + left, y(0), a.x2, y(0), DIM);
      return;
    }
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
  for (const ScreenFact &f : data_->facts) {
    auto it = shown_.find("=" + f.key);
    if (it == shown_.end()) continue;
    Shown &s = it->second;
    show_(s.label, f.text);
    if (s.look != f.look) { s.look = f.look; lv_obj_set_style_text_color(s.label, lv_color_hex(color_of(f.look)), 0); }
    if (s.control && lv_bar_get_value(s.control) != f.part) lv_bar_set_value(s.control, f.part, LV_ANIM_OFF);
  }
  if (flow_ && data_->energy) {
    const Energy::Now &n = data_->energy->now;
    char b[120];
    snprintf(b, sizeof(b), "%.0f %.0f %.0f %.0f %.0f", n.solar, n.grid, n.battery, n.level, n.home);
    std::string s = b;
    for (auto &p : data_->energy->powers) s += p.name + std::to_string((int) p.value);
    if (s != flow_seen_) { flow_seen_ = s; lv_obj_invalidate(flow_); }
  }
  for (const ScreenCard &c : data_->cards) {
    for (const ScreenValue &v : c.values) {
      if (auto b = v.beside.empty() ? shown_.end() : shown_.find("~" + v.id); b != shown_.end()) {
        show_(b->second.label, v.beside);
        if (b->second.look != v.beside_look) { b->second.look = v.beside_look; lv_obj_set_style_text_color(b->second.label, lv_color_hex(color_of(v.beside_look)), 0); }
      }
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

// The same cards in the same order as on the web page.
void Screen::settings_page_() {
  auto column = columns_(2);
  std::vector<int> height(column.size());
  lv_obj_t *c = nullptr;
  size_t at = 0;
  auto card = [&](const std::string &title, int high) {
    at = std::min_element(height.begin(), height.end()) - height.begin();
    height[at] += high;
    c = box_(column[at], LV_FLEX_FLOW_COLUMN);
    card_look(c);
    text_(c, title, title_, TEXT);
  };
  auto have = [this](const char *key) { for (const ScreenFact &f : data_->facts) if (f.key == key) return true; return false; };
  auto fact = [&](const char *key, const std::string &name) {
    if (!have(key)) return;
    lv_obj_t *f = box_(c, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_grow(text_(f, name, normal_, DIM), 1);
    lv_obj_t *l = text_(f, "", normal_, TEXT);
    lv_obj_set_style_max_width(l, LV_PCT(65), 0);
    lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_RIGHT, 0);
    shown_["=" + std::string(key)] = {l, nullptr, "", 0};
  };
  auto gauge = [&](const char *key, const std::string &name) {
    if (!have(key)) return;
    fact(key, name);
    lv_obj_t *b = lv_bar_create(c);
    lv_obj_set_size(b, LV_PCT(100), 10);
    lv_obj_set_style_bg_color(b, lv_color_hex(LINE), 0);
    lv_obj_set_style_bg_opa(b, LV_OPA_COVER, 0);
    lv_obj_set_style_bg_color(b, lv_color_hex(MAIN), LV_PART_INDICATOR);
    shown_["=" + std::string(key)].control = b;
  };
  auto buttons = [&] {
    lv_obj_t *r = box_(c, LV_FLEX_FLOW_ROW_WRAP);
    to_the_left(r);
    return r;
  };
  auto line = [&](const std::string &name) {
    lv_obj_t *r = box_(c, LV_FLEX_FLOW_ROW);
    lv_obj_set_style_min_height(r, 72, 0);
    lv_obj_set_flex_grow(text_(r, name, normal_, DIM), 1);
    return r;
  };

  std::vector<ScreenUpdate> fresh, skipped;
  bool busy = false;
  for (const ScreenUpdate &u : data_->updates) { (u.skipped ? skipped : fresh).push_back(u); busy |= u.busy; }
  card(t_("Updates"), 230 + 150 * (int) data_->updates.size());
  if (fresh.empty()) text_(c, t_("Everything is up to date"), normal_, OK);
  auto version = [&](const ScreenUpdate &u) {
    text_(c, u.name, normal_, TEXT);
    words_(c, u.text, DIM, small_);
    if (!u.error.empty()) words_(c, u.error, BAD, small_);
    lv_obj_t *r = buttons();
    if (u.busy) { text_(r, t_("One moment"), normal_, MAIN); return; }
    std::string id = u.id;
    bool on = !u.skipped;
    if (on) button_(r, t_("Update"), [this, u] { update_({u}); }, true);
    button_(r, on ? t_("Skip") : t_("Show again"), [this, id, on] { act_("POST", "/api/updates", "{\"skip\":\"" + id + "\",\"on\":" + (on ? "true}" : "false}")); });
  };
  for (const ScreenUpdate &u : fresh) version(u);
  if (fresh.size() > 1 && !busy) button_(buttons(), t_("Update all"), [this, fresh] { update_(fresh); }, true);
  if (!skipped.empty()) text_(c, fill(t_("Skipped: {0}"), std::to_string(skipped.size())), normal_, DIM);
  for (const ScreenUpdate &u : skipped) version(u);
  on_(tick_(c, t_("Update by itself at night"), data_->update_alone), LV_EVENT_VALUE_CHANGED, [this](lv_event_t *e) {
    act_("POST", "/api/updates", lv_obj_has_state((lv_obj_t *) lv_event_get_target(e), LV_STATE_CHECKED) ? "{\"auto\":true}" : "{\"auto\":false}");
  });
  words_(c, t_("Only packages from Kopplo that do not ask to be allowed more than before."), DIM, small_);

  card(t_("Your home"), 380);
  fact("name", t_("Name"));
  fact("town", t_("Town"));
  fact("country", t_("Country"));
  fact("clock", t_("Clock"));
  button_(buttons(), t_("Change"), [this] { home_form_(); });

  card(t_("Wi-Fi"), 330);
  fact("network", t_("Network"));
  fact("signal", t_("Signal"));
  fact("address", t_("Address"));
  button_(buttons(), t_("Change"), [this] { wifi_(); });

  card(t_("Screen"), 440);
  lv_obj_t *s = lv_slider_create(line(t_("Brightness")));
  lv_obj_set_size(s, 260, 18);
  lv_obj_set_style_margin_right(s, 16, 0);
  lv_obj_set_ext_click_area(s, 24);
  lv_slider_set_range(s, 5, 100);
  lv_slider_set_value(s, settings_.brightness, LV_ANIM_OFF);
  on_(s, LV_EVENT_VALUE_CHANGED, [this](lv_event_t *e) { settings_.brightness = lv_slider_get_value((lv_obj_t *) lv_event_get_target(e)); board_.backlight(settings_.brightness); });
  on_(s, LV_EVENT_RELEASED, [this](lv_event_t *) { save_(); });
  times_(line(t_("Show a clock after")), {0, 60, 120, 300, 600, 1800}, settings_.clock_after, [this](int v) { settings_.clock_after = v; save_(); });
  times_(line(t_("Turn off after")), {0, 300, 600, 900, 1800, 3600}, settings_.off_after, [this](int v) { settings_.off_after = v; save_(); });
  button_(line(t_("Direction")), t_("Turn the picture"), [this] {
    ScreenSettings n = settings_;
    n.rotation = (n.rotation + 90) % 360;
    use(n);
    core_.post([this, n] { std::string err; api_.set_screen(n, err); });
  });

  card(t_("Resources"), 430);
  gauge("processor", t_("Processor"));
  gauge("memory", t_("Memory"));
  gauge("fast", t_("Fast memory"));
  gauge("storage", t_("Storage"));
  button_(buttons(), t_("Show every package"), [this] { resources_(); });

  card(t_("This hub"), 420);
  fact("version", t_("Version"));
  fact("uptime", t_("Running for"));
  if (!data_->address.empty()) {
    lv_obj_t *q = box_(c, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_grow(text_(q, t_("The same on your phone or computer. Scan this:") + "\n\nhttp://" + data_->address, normal_, DIM), 1);
    qr(q, "http://" + data_->address, 200);
  }

  card(t_("AI access"), 260);
  words_(c, t_("Let your own AI read the hub and write integrations for you."), DIM);
  if (have("proposals")) shown_["=proposals"] = {words_(c, "", WARN), nullptr, "", 0};
  button_(buttons(), t_("Open"), [this] { ai_(); });

  card(t_("History"), 460);
  words_(c, t_("The hub remembers every hour for five weeks and every day for a year. On a memory card it keeps every five minutes, for years."), DIM);
  fact("card", t_("Memory card"));
  fact("card_free", t_("Free"));
  fact("card_since", t_("Recorded since"));
  if (have("card_help")) shown_["=card_help"] = {words_(c, "", DIM), nullptr, "", 0};
  if (have("card")) {
    lv_obj_t *r = buttons();
    if (have("card_help")) button_(r, t_("Look again"), [this] { act_("POST", "/api/card", "{\"do\":\"again\"}"); });
    auto is = [this](const char *state) { return data_->shape.find(state) != std::string::npos; };
    if (is("ready") || is("format,") || is("broken")) button_(r, t_("Erase and format"), [this] { erase_card_(); });
  }

  if (data_->shape[0] == 'T' || data_->shape[0] == 't') {
    card(t_("Access from outside"), 280);
    words_(c, t_("Reach the hub when you are away, through your own Tailscale network."), DIM);
    fact("tailscale", "Tailscale");
    button_(buttons(), data_->shape[0] == 'T' ? t_("Open") : t_("Set up"), [this] { tailscale_(); });
  }

  card(t_("Care"), 280);
  words_(c, t_("Backups are files, so they are made and restored on the hub's web page."), DIM);
  lv_obj_t *r = buttons();
  button_(r, t_("Log"), [this] { log_(); });
  button_(r, t_("Restart"), [this] { restart_(); });

  card(t_("Account"), 180);
  r = buttons();
  button_(r, t_("Change password"), [this] { password_(); });
  lv_obj_set_style_text_color(lv_obj_get_child(button_(r, t_("Start over"), [this] { start_over_(); }), 0), lv_color_hex(BAD), 0);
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
    to_the_left(s);
    lv_obj_t *l = text_(s, words, normal_, DIM);
    lv_obj_set_width(l, LV_PCT(100));
    lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_CENTER, 0);
    qr(s, code, 290);
    text_(s, below, normal_, TEXT);
  };
  if (!data_->setup_name.empty()) {
    step(t_("1. Join the hub's Wi-Fi with your phone"), "WIFI:T:nopass;S:" + data_->setup_name + ";;", data_->setup_name);
    step(t_("2. Then open this page"), "http://192.168.4.1", "http://192.168.4.1");
    button_(p, t_("Or choose your Wi-Fi here"), [this] { wifi_(); });
  } else if (!data_->address.empty()) step(t_("Open this page on your phone or computer, in the same Wi-Fi"), "http://" + data_->address, "http://" + data_->address);
  else text_(steps, t_("Starting"), normal_, DIM);
}

// ---------------------------------------------------------------- the clock
void Screen::clock_page_() {
  clock_ = lv_obj_create(nullptr);
  lv_obj_set_style_bg_color(clock_, lv_color_hex(0), 0);
  lv_obj_remove_flag(clock_, LV_OBJ_FLAG_SCROLLABLE);
  lv_obj_t *b = clock_box_ = box_(clock_, LV_FLEX_FLOW_COLUMN);
  as_wide_as_needed(b);
  lv_obj_set_flex_align(b, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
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
  // Every minute somewhere else and now and then another colour and shape, so nothing is left behind on the glass.
  static const uint32_t colours[] = {0x3AC9DD, 0x7FB2FF, 0xB79CFF, 0xF2A65A, 0x6FD08C};
  static const lv_flex_align_t sides[] = {LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_START, LV_FLEX_ALIGN_END};
  uint32_t m = (uint32_t) minute_, turn = m / 5;
  lv_color_t colour = lv_color_hex(colours[turn % 5]);
  lv_obj_set_style_text_color(clock_values_, colour, 0);
  lv_obj_set_style_text_color(clock_time_, turn % 2 ? lv_color_mix(colour, lv_color_hex(TEXT), 110) : lv_color_hex(TEXT), 0);
  lv_obj_set_flex_align(clock_box_, LV_FLEX_ALIGN_CENTER, sides[turn % 3], LV_FLEX_ALIGN_CENTER);
  lv_obj_move_to_index(clock_time_, turn % 4 == 3 ? 1 : 0);      // sometimes the date is on top
  lv_obj_update_layout(clock_);
  int wide = lv_display_get_horizontal_resolution(display_) - lv_obj_get_width(clock_box_), high = lv_display_get_vertical_resolution(display_) - lv_obj_get_height(clock_box_);
  // Steps that share no factor with each other: after a while it has been everywhere.
  auto place = [](int room, uint32_t step, uint32_t of) { return room <= 48 ? room / 2 : 24 + (int) ((room - 48) * (step % of) / (of - 1)); };
  lv_obj_set_pos(clock_box_, place(wide, m * 5, 13), place(high, m * 4, 11));
  lv_obj_fade_in(clock_box_, 700, 0);
}

}  // namespace kopplo
