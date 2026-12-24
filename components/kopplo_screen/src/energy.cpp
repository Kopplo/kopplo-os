// The energy page: what flows now, and what was used and paid, as on the web page.
#include <algorithm>
#include <cmath>
#include "parts.h"

namespace kopplo {

static constexpr int R = 60, STEP = 146;               // the circles, and from the house to the one above it

static std::string watts(double v) {
  if (std::isnan(v)) return "–";
  char b[32];
  if (std::fabs(v) < 999.5) snprintf(b, sizeof(b), "%.0f W", v == 0 ? 0.0 : v); else snprintf(b, sizeof(b), "%.1f kW", v / 1000);
  return b;
}
static std::string amount(double v, const std::string &unit) {
  if (std::isnan(v)) return "–";
  char b[48];
  snprintf(b, sizeof(b), std::fabs(v) >= 100 ? "%.0f " : "%.1f ", v);
  return b + unit;
}

// ---------------------------------------------------------------- on the core's thread
void Screen::energy_on_the_core_(ScreenData &d, const std::string &span, int back) {
  auto e = std::make_shared<ScreenEnergy>();
  const Energy::Setup s = core_.energy.setup();
  e->now = core_.energy.now();
  e->solar = !s.solar.empty();
  e->grid = !s.grid.empty();
  e->battery = !s.battery.empty();
  auto say = [&](const char *text) { auto it = texts_->find(text); return it == texts_->end() ? std::string(text) : it->second; };
  auto name = [&](const std::string &id) { const Entity *x = core_.entities().find(id); return x ? core_.device_name(x->package, x->device) : id; };
  for (auto &p : s.parts) {
    const Entity *x = core_.entities().find(core_.energy.power_of(p));
    if (x && x->value.type == ValueType::Number) e->powers.push_back({name(p), (float) (x->unit == "kW" ? x->value.num * 1000 : x->value.num)});
  }
  std::stable_sort(e->powers.begin(), e->powers.end(), [](auto &a, auto &b) { return a.value > b.value; });
  if (e->powers.size() > 2) e->powers.resize(2);

  const int64_t now = core_.platform().now();
  std::string of = span + std::to_string(back) + core_.language();
  for (auto *l : {&s.made, &s.bought, &s.sold, &s.charged, &s.discharged, &s.parts}) for (auto &x : *l) of += "," + x;
  of += s.price + std::to_string(s.fee);
  if (!energy_now_ || of != energy_of_ || now - energy_at_ < 0 || now - energy_at_ >= 60) {
    energy_of_ = of;
    energy_at_ = now;
    auto u = std::make_shared<ScreenEnergy::Used>();
    Energy::Use use;
    std::string err;
    if ((!s.made.empty() || !s.bought.empty()) && core_.energy.use(span, back, use, err)) {
      const size_t n = use.at.size();
      auto zero = [](float v) { return std::isnan(v) ? 0 : v; };
      ScreenCurves c;
      c.unit = "kWh"; c.meter = c.stacked = true; c.at = use.at; c.end = use.end;
      const std::vector<float> none(n, NAN);
      c.lines = {{say("From the grid"), 0, none, 0, 0, 0, false}, {say("From the battery"), 2, none, 0, 0, 0, false}, {say("From the sun"), 3, none, 0, 0, 0, false}, {say("To the battery"), 5, none, 0, 0, 0, true}, {say("Sold"), 4, none, 0, 0, 0, true}};
      for (size_t i = 0; i < n; i++) {
        if (std::isnan(use.home[i])) continue;
        // What was made and not sent away was used at once. The rest of what went into the battery came from the grid.
        const float in = zero(use.charged[i]), out = zero(use.sold[i]);
        float sun = zero(use.made[i]) - in - out, battery = zero(use.discharged[i]), grid = zero(use.bought[i]);
        if (sun < 0) { const float g = std::min(grid, -sun); grid -= g; battery = std::max(0.f, battery + sun + g); sun = 0; }
        const float all[] = {grid, battery, sun, in, out};
        for (int k = 0; k < 5; k++) { c.lines[k].v[i] = all[k]; c.lines[k].sum += all[k]; }
      }
      const double home = Energy::total(use.home), paid = Energy::total(use.paid), earned = Energy::total(use.earned), made = Energy::total(use.made);
      const std::string money = core_.energy.money();
      u->facts.push_back({say("Home used"), amount(home, "kWh")});
      if (!std::isnan(paid)) { const double net = paid - (std::isnan(earned) ? 0 : earned); u->facts.push_back({say(net < 0 ? "Earned" : "Cost"), amount(std::fabs(net), money)}); }
      if (!std::isnan(made)) u->facts.push_back({say("Made by the sun"), amount(made, "kWh")});
      if (home > 0 && (!std::isnan(made) || !s.discharged.empty())) u->facts.push_back({say("Self-sufficient"), amount(std::max(0.0, 100 * (1 - c.lines[0].sum / home)), "%")});
      auto curves = std::make_shared<std::vector<ScreenCurves>>();
      curves->push_back(std::move(c));
      if (paid > 0) {
        ScreenCurves p;
        p.unit = money; p.meter = true; p.at = use.at; p.end = use.end;
        p.lines.push_back({say("Cost of what was bought"), 0, use.paid, 0, 0, (float) paid});
        curves->push_back(std::move(p));
      }
      u->curves = curves;
      std::vector<std::pair<double, std::string>> parts;
      double rest = home;
      for (size_t i = 0; i < use.parts.size(); i++) if (const double v = Energy::total(use.parts[i]); v > 0) { parts.push_back({v, name(s.parts[i])}); rest -= v; }
      std::sort(parts.begin(), parts.end(), [](auto &a, auto &b) { return a.first > b.first; });
      for (auto &p : parts) u->parts.push_back({p.second, amount(p.first, "kWh")});
      if (!parts.empty() && rest > 0) u->parts.push_back({say("Everything else"), amount(rest, "kWh")});
    }
    energy_now_ = u;
  }
  e->used = energy_now_;
  d.energy = e;
}

// ---------------------------------------------------------------- on the screen's thread
void Screen::energy_page_() {
  history_tabs_();
  const ScreenEnergy &e = *data_->energy;
  const bool now = e.grid || e.solar, used = e.used && e.used->curves;
  if (!now && !used) {
    lv_obj_t *c = box_(body_, LV_FLEX_FLOW_COLUMN);
    card_look(c);
    words_(c, t_("Here you see where your energy comes from and what it costs. It needs an integration that knows the sun, the grid or the meter of your home, such as an inverter or a meter reader."));
    return;
  }
  if (now) {
    lv_obj_t *c = box_(body_, LV_FLEX_FLOW_COLUMN);
    card_look(c);
    flow_ = lv_obj_create(c);
    lv_obj_remove_style_all(flow_);
    lv_obj_set_size(flow_, LV_PCT(100), std::max(2 * R + (e.solar ? STEP : 0) + (e.battery ? STEP : 0), e.powers.size() > 1 ? 4 * R + 40 : 2 * R));
    lv_obj_remove_flag(flow_, (lv_obj_flag_t) (LV_OBJ_FLAG_SCROLLABLE | LV_OBJ_FLAG_CLICKABLE));
    on_(flow_, LV_EVENT_DRAW_MAIN, [this](lv_event_t *ev) { draw_flow_(ev); });
  }
  if (!used) return;
  lv_obj_t *facts = nullptr;
  int n = 0;
  for (auto &f : e.used->facts) {
    if (n++ % (wide_() ? 4 : 2) == 0) to_the_left(facts = box_(body_, LV_FLEX_FLOW_ROW));
    lv_obj_t *c = box_(facts, LV_FLEX_FLOW_COLUMN);
    card_look(c);
    lv_obj_set_flex_grow(c, 1);
    text_(c, f.first, small_, DIM);
    text_(c, f.second, title_, TEXT);
  }
  for (size_t i = 0; i < e.used->curves->size(); i++) curves_(body_, e.used->curves, i);
  if (e.used->parts.empty()) return;
  lv_obj_t *c = box_(body_, LV_FLEX_FLOW_COLUMN);
  card_look(c);
  text_(c, t_("What used it"), title_, TEXT);
  for (auto &p : e.used->parts) {
    lv_obj_t *r = box_(c, LV_FLEX_FLOW_ROW);
    lv_obj_set_flex_grow(text_(r, p.first, normal_, TEXT), 1);
    text_(r, p.second, normal_, DIM);
  }
}

// The house in the middle and everything around it. A line has the colour of what flows, and an arrow the way it goes.
void Screen::draw_flow_(lv_event_t *ev) {
  if (!data_->energy) return;
  const ScreenEnergy &e = *data_->energy;
  lv_layer_t *layer = lv_event_get_layer(ev);
  lv_area_t a, clip = layer->_clip_area;
  lv_obj_get_coords((lv_obj_t *) lv_event_get_target(ev), &a);
  const int X = (a.x1 + a.x2) / 2 - (e.powers.empty() ? 0 : 20), Y = a.y1 + std::max(R + (e.solar ? STEP : 0), e.powers.size() > 1 ? 2 * R + 18 : R), side = std::min<int>(300, lv_area_get_width(&a) / 2 - R - 24);
  auto line = [&](float x1, float y1, float x2, float y2, double v, uint32_t color) {
    const bool on = std::fabs(v) >= 10;                 // not when it is NAN
    if (v < 0) { std::swap(x1, x2); std::swap(y1, y2); }
    lv_draw_line_dsc_t l;
    lv_draw_line_dsc_init(&l);
    l.color = lv_color_hex(on ? color : LINE);
    l.width = on ? 4 : 3;
    l.p1.x = x1; l.p1.y = y1; l.p2.x = x2; l.p2.y = y2;
    lv_draw_line(layer, &l);
    if (!on) return;
    const float len = std::max(1.f, std::hypot(x2 - x1, y2 - y1)), dx = (x2 - x1) / len, dy = (y2 - y1) / len, mx = (x1 + x2) / 2, my = (y1 + y2) / 2;
    lv_draw_triangle_dsc_t t;
    lv_draw_triangle_dsc_init(&t);
    t.color = lv_color_hex(color);
    t.p[0].x = mx + dx * 13; t.p[0].y = my + dy * 13;
    t.p[1].x = mx - dx * 9 - dy * 12; t.p[1].y = my - dy * 9 + dx * 12;
    t.p[2].x = mx - dx * 9 + dy * 12; t.p[2].y = my - dy * 9 - dx * 12;
    lv_draw_triangle(layer, &t);
  };
  auto write = [&](const std::string &s, int x, int y, const lv_font_t *font, uint32_t color, int w) {
    lv_area_t r{x - w / 2, y, x + w / 2, y + lv_font_get_line_height(font)};
    if (s.empty() || r.y2 < clip.y1 || r.y1 > clip.y2) return;
    lv_draw_label_dsc_t l;
    lv_draw_label_dsc_init(&l);
    l.font = font; l.color = lv_color_hex(color); l.text = s.c_str(); l.text_local = 1; l.align = LV_TEXT_ALIGN_CENTER;
    lv_draw_label(layer, &l, &r);
  };
  const int tall = lv_font_get_line_height(small_);
  auto node = [&](int x, int y, const std::string &name, const std::string &value, uint32_t color, const std::string &more = "") {
    if (y + R < clip.y1 || y - R > clip.y2) return;
    lv_draw_rect_dsc_t c;
    lv_draw_rect_dsc_init(&c);
    c.radius = LV_RADIUS_CIRCLE; c.bg_color = lv_color_hex(CARD); c.border_color = lv_color_hex(color); c.border_width = 4;
    lv_area_t r{x - R, y - R, x + R, y + R};
    lv_draw_rect(layer, &c, &r);
    const int lines = more.empty() ? 2 : 3, top = y - lines * tall / 2;
    write(name, x, top, small_, DIM, 2 * R - 14);
    write(value, x, top + tall, small_, TEXT, 2 * R - 8);
    write(more, x, top + 2 * tall, small_, DIM, 2 * R - 20);
  };
  const Energy::Now &n = e.now;
  const int size = (int) e.powers.size(), off = size > 1 ? R + 12 : 0;
  if (e.solar) line(X, Y - STEP + R, X, Y - R, n.solar, COLORS[3]);
  if (e.grid) line(X - side + R, Y, X - R, Y, n.grid, COLORS[0]);
  if (e.battery) line(X, Y + STEP - R, X, Y + R, n.battery, COLORS[2]);
  for (int i = 0; i < size; i++) line(X + R, Y + (size > 1 ? (i ? 14 : -14) : 0), X + side - R, Y + (i ? off : -off), e.powers[i].value, COLORS[6]);
  if (e.solar) node(X, Y - STEP, t_("Solar"), watts(n.solar), COLORS[3]);
  if (e.grid) node(X - side, Y, t_(n.grid <= -10 ? "Selling" : n.grid >= 10 ? "Buying" : "Grid"), watts(std::fabs(n.grid)), COLORS[0]);
  if (e.battery) node(X, Y + STEP, t_("Battery"), watts(std::fabs(n.battery)), COLORS[2], std::isnan(n.level) ? "" : std::to_string((int) std::lround(n.level)) + " %");
  for (int i = 0; i < size; i++) {
    std::string s = e.powers[i].name;
    for (size_t k; (k = s.find(' ')) != std::string::npos; ) s.replace(k, 1, "\u00A0");      // on one line
    auto wide = [&](const std::string &t) { lv_point_t p; lv_text_get_size(&p, t.c_str(), small_, 0, 0, LV_COORD_MAX, LV_TEXT_FLAG_NONE); return p.x; };
    if (wide(s) > 2 * R - 20) {
      do { while (s.size() && ((unsigned char) s.back() & 0xC0) == 0x80) s.pop_back(); if (s.size()) s.pop_back(); } while (s.size() && wide(s + "…") > 2 * R - 20);
      s += "…";
    }
    node(X + side, Y + (i ? off : -off), s, watts(e.powers[i].value), COLORS[6]);
  }
  node(X, Y, t_("Home"), watts(n.home), DIM);
}

}  // namespace kopplo
