// Automations on the screen: told in words on their cards, and made and changed on a panel.
// The rules themselves are JSON, as the web page sends them.
#include <array>
#include <cstring>
#include "parts.h"

namespace kopplo {

static std::string json(JsonVariantConst d) { std::string s; serializeJson(d, s); return s; }
static std::string clock_text(int m) { char b[8]; snprintf(b, sizeof(b), "%02d:%02d", m / 60 % 24, m % 60); return b; }

// `say` is t_ or tc_: the cards are written on the core's thread, the panel on the screen's.
static std::string span_text(const std::function<std::string(const char *)> &t, long s) {
  return s % 3600 == 0 ? fill(t("{0} h"), std::to_string(s / 3600)) : s % 60 == 0 ? fill(t("{0} min"), std::to_string(s / 60)) : fill(t("{0} s"), std::to_string(s));
}
std::vector<std::string> Screen::week_(bool core) const {
  auto t = [&](const char *s) { return core ? tc_(s) : t_(s); };
  return {t("Mon"), t("Tue"), t("Wed"), t("Thu"), t("Fri"), t("Sat"), t("Sun")};
}

// ---------------------------------------------------------------- in words, for the card
std::string Screen::story_(const Automation &a) {
  auto t = [this](const char *s) { return tc_(s); };
  auto name = [this](const std::string &id) { const Entity *e = core_.entities().find(id); return e ? core_.translate(e->package, e->name) : id; };
  auto say = [&](const std::string &id, const Value &v) {
    const Entity *e = core_.entities().find(id);
    return v.type == ValueType::Bool ? (v.num ? tc_("on") : tc_("off")) : v.type == ValueType::Number ? plain_number(v.num) + (e && !e->unit.empty() ? "\u00A0" + e->unit : "") : v.text;
  };
  auto rule = [&](const Rule &r, bool trigger) -> std::string {
    if (r.type == "time") {
      std::string s = trigger ? fill(tc_("at {0}"), clock_text(r.at)) : fill(tc_("it is between {0} and {1}"), {clock_text(r.at), clock_text(r.to)});
      if (r.days == 31) return s + " " + tc_("on weekdays");
      if (r.days == 96) return s + " " + tc_("at the weekend");
      auto week = week_(true);
      for (int i = 0, n = 0; r.days != 127 && i < 7; i++) if (r.days >> i & 1) s += (n++ ? ", " : " ") + week[i];
      return s;
    }
    if (r.type == "sun") {
      if (!trigger) return r.op == "up" ? tc_("the sun is up") : tc_("the sun is down");
      std::string sun = r.op == "rise" ? tc_("sunrise") : tc_("sunset");
      return !r.offset ? sun : fill(r.offset < 0 ? tc_("{0} before {1}") : tc_("{0} after {1}"), {span_text(t, std::abs(r.offset) * 60), sun});
    }
    std::string s = fill(r.op == "above" ? tc_("{0} is above {1}") : r.op == "below" ? tc_("{0} is below {1}") : r.op == "is" ? tc_("{0} is {1}") : tc_("{0} is not {1}"), {name(r.entity), say(r.entity, r.value)});
    return r.for_s ? s + " " + fill(tc_("for {0}"), span_text(t, r.for_s)) : s;
  };
  auto step = [&](const Action &s) {
    return s.type == "wait" ? fill(tc_("wait {0}"), span_text(t, s.seconds)) : s.value.type == ValueType::Bool ? fill(s.value.num ? tc_("turn on {0}") : tc_("turn off {0}"), name(s.entity)) : fill(tc_("set {0} to {1}"), {name(s.entity), say(s.entity, s.value)});
  };
  std::string s = tc_("When") + " ", part;
  auto add = [&part](const std::string &x, const std::string &between) { part += (part.empty() ? "" : between) + x; };
  auto end = [&](const std::string &before) { if (!part.empty()) s += before + part; part.clear(); };
  for (const Rule &r : a.when) add(rule(r, true), " " + tc_("or") + " ");
  end("");
  for (const Rule &r : a.only_if) add(rule(r, false), " " + tc_("and") + " ");
  end("\n" + tc_("and if") + " ");
  for (const Action &x : a.then) add(step(x), ", ");
  end("\n" + tc_("then") + " ");
  for (const Action &x : a.after) add(step(x), ", ");
  end("\n" + tc_("afterwards") + " ");
  return s;
}

// ---------------------------------------------------------------- the panel
struct Screen::Draft {
  JsonDocument a;                                      // the automation, as it will be sent
  std::map<std::string, ScreenValue> known;            // the values it uses
  std::string all, writable;                           // rows to choose from
  bool placed{false};
  uint32_t panel{0};
  lv_obj_t *name{nullptr}, *parts{nullptr};
};

void Screen::new_automation_() {
  ask_core_([this]() -> std::function<void()> {
    const Entity *sw = nullptr, *cheap = core_.entities().find("cheapest_hours.active"), *price = nullptr, *temp = nullptr;
    bool any = false;
    for (auto &kv : core_.entities().all()) {
      const Entity &e = kv.second;
      any |= e.writable;
      if (!sw && e.writable && (e.type == "switch" || e.value.type == ValueType::Bool)) sw = &e;
      if (!price && e.device_class == "monetary" && e.value.type == ValueType::Number) price = &e;
      if (!temp && e.device_class == "temperature") temp = &e;
    }
    auto near = [](const Entity *e) { return e && e->value.type == ValueType::Number ? std::round(e->value.num * 10) / 10 : 0; };
    auto ways = std::make_shared<std::vector<std::array<std::string, 3>>>();
    auto way = [&](const std::string &name, const std::string &below, const std::string &title, JsonDocument when, bool after) {
      JsonDocument d;
      d["on"] = true;
      d["name"] = title;
      d["when"].to<JsonArray>();
      if (!when.isNull()) d["when"].add(when);
      d["if"].to<JsonArray>();
      auto set = [&](const char *part, bool on) { JsonObject o = d[part].add<JsonObject>(); o["type"] = "set"; o["entity"] = sw ? sw->id : ""; o["value"] = on; };
      d["then"].to<JsonArray>();
      d["after"].to<JsonArray>();
      if (!when.isNull()) set("then", true);
      if (after) set("after", false);
      ways->push_back({name, below, json(d)});
    };
    JsonDocument w;
    w["type"] = "value"; w["entity"] = cheap ? cheap->id : price ? price->id : ""; w["op"] = cheap ? "is" : "below";
    if (cheap) w["value"] = true; else w["value"] = near(price);
    way(tc_("When electricity is cheap"), tc_("On in the cheap hours, off again afterwards"), tc_("Cheap electricity"), w, true);
    w.clear(); w["type"] = "time"; w["at"] = 420; w["days"] = 31;
    way(tc_("At a time of day"), tc_("For example every weekday morning"), tc_("Every morning"), w, false);
    w.clear(); w["type"] = "sun"; w["op"] = "set"; w["offset"] = 0;
    way(tc_("When the sun sets"), tc_("Lights on at dusk, wherever you live"), tc_("At dusk"), w, false);
    w.clear(); w["type"] = "value"; w["entity"] = temp ? temp->id : ""; w["op"] = "above"; w["value"] = near(temp) + 2; w["for"] = 60;
    way(tc_("When a value goes too high or too low"), tc_("Temperature, power, humidity and so on"), tc_("Too warm"), w, true);
    way(tc_("Start from nothing"), tc_("Build it step by step"), "", JsonDocument(), false);
    return [this, ways, any] {
      if (!any) { tell_(t_("Nothing to control yet"), t_("An automation needs something it can change, such as a switch. Add an integration that can control its device first.")); return; }
      Panel &p = panel_(t_("New automation"), false, "Cancel");
      for (auto &x : *ways) item_(p.body, x[0], x[1], "›", [this, a = x[2]] { edit_automation_(a); });
    };
  });
}
void Screen::change_automation_(const std::string &id) {
  ask_core_([this, id]() -> std::function<void()> {
    JsonDocument d;
    deserializeJson(d, core_.automations.json());
    for (JsonVariantConst a : d.as<JsonArrayConst>()) if (a["id"] == id) return [this, s = json(a)] { edit_automation_(s); };
    return nullptr;
  });
}
void Screen::edit_automation_(const std::string &from) {
  auto d = std::make_shared<Draft>();
  deserializeJson(d->a, from);
  ask_core_([this, d]() -> std::function<void()> {
    d->all = value_rows_([](const Entity &) { return true; });
    d->writable = value_rows_([](const Entity &e) { return e.writable; });
    for (const char *part : {"when", "if", "then", "after"}) for (JsonObjectConst x : d->a[part].as<JsonArrayConst>()) if (const Entity *e = core_.entities().find(x["entity"] | "")) d->known[e->id] = value_(*e);
    JsonDocument h;
    deserializeJson(h, api_on_the_core_("GET", "/api/hub", "").body);
    d->placed = !h["latitude"].isNull();
    return [this, d] {
      Panel &p = panel_(d->a["id"].isNull() ? t_("New automation") : t_("Change automation"), false, "Cancel");
      d->panel = p.number;
      d->name = field_(p, t_("Name"), d->a["name"] | "", Typing::Text, t_("For example: Fan when it is warm"));
      d->parts = box_(p.body, LV_FLEX_FLOW_COLUMN);
      lv_obj_set_style_pad_gap(d->parts, 14, 0);
      main_(p, t_("Save"), [this, d] {
        d->a["name"] = lv_textarea_get_text(d->name);
        for (const char *part : {"when", "if", "then", "after"}) for (JsonObjectConst x : d->a[part].as<JsonArrayConst>()) if (x["entity"].is<const char *>() && !*(x["entity"] | "")) { wrong_(t_("Something is still missing.")); return; }
        busy_(true);
        std::string id = d->a["id"] | "";
        send_("PUT", "/api/automations" + (id.empty() ? "" : "/" + id), json(d->a), [this] { leave_all_(); });
      });
      draw_draft_(d);
    };
  });
}

// Everything under the name again. Each part finds itself by its place in the list.
void Screen::draw_draft_(std::shared_ptr<Draft> d) {
  Panel *p = panel_at_(d->panel);
  if (!p) return;
  int at = lv_obj_get_scroll_y(p->page);
  lv_obj_clean(d->parts);
  auto again = [this, d] { later_(d->panel, [this, d] { draw_draft_(d); }); };       // never while one of its buttons is still at work
  auto t = [this](const char *s) { return t_(s); };

  // A button with what it is now, for a list, a number or a time.
  auto button = [this](lv_obj_t *r, const std::string &s, std::function<void()> fn) {
    lv_obj_t *b = button_(r, s, std::move(fn)), *l = lv_obj_get_child(b, 0);
    lv_obj_set_style_max_width(b, LV_PCT(100), 0);
    lv_label_set_long_mode(l, LV_LABEL_LONG_MODE_DOTS);
    lv_obj_set_style_max_height(l, lv_font_get_line_height(normal_), 0);
    return b;
  };
  auto choose = [this](const std::string &title, const std::string &rows, const std::string &now, std::function<void(const std::string &)> fn) {
    Pick q;
    q.title = title;
    q.rows = rows;
    q.chosen = {now};
    q.none = t_("Nothing to choose yet. Add an integration first.");
    q.done = [fn](const std::vector<std::string> &ids) { fn(ids[0]); };
    pick_(q);
  };
  auto value_text = [this](const ScreenValue *v, JsonVariantConst x) { return x.is<bool>() ? (x.as<bool>() ? t_("on") : t_("off")) : x.is<double>() ? plain_number(x) + (v && !v->unit.empty() ? " " + v->unit : "") : std::string(x | "–"); };
  auto set_value = [this, d, choose, again](const char *part, size_t i) {
    JsonObject x = d->a[part][i];
    std::string id = x["entity"] | "";
    auto k = d->known.find(id);
    const ScreenValue *v = k == d->known.end() ? nullptr : &k->second;
    if (x["value"].is<bool>() || (v && v->kind == 'b')) { x["value"] = !(x["value"] | false); again(); return; }
    if (v && !v->options.empty()) {
      std::string rows;
      for (const std::string &o : v->options) rows += row_text(o, "", o, "");
      choose(v->name, rows, x["value"] | "", [d, part, i, again](const std::string &o) { d->a[part][i]["value"] = o; again(); });
      return;
    }
    bool number = v ? v->kind == 'n' : x["value"].is<double>();
    type_(v ? v->name : t_("Value"), number ? plain_number(x["value"] | 0.0) : x["value"] | std::string(), number ? Typing::Number : Typing::Text, v ? fill(t_("Now: {0}"), v->text) : "", [this, d, part, i, number, again](const std::string &s, std::string &err) {
      if (number && s.find_first_of("0123456789") == std::string::npos) { err = t_("Type a number"); return false; }
      if (number) d->a[part][i]["value"] = atof(s.c_str()); else d->a[part][i]["value"] = s;
      again();
      return true;
    });
  };
  auto choose_entity = [this, d, choose, again](const char *part, size_t i, bool writable) {
    choose(writable ? t_("Change something") : t_("Value"), writable ? d->writable : d->all, d->a[part][i]["entity"] | "", [this, d, part, i, writable, again](const std::string &id) {
      ask_core_([this, d, part, i, writable, again, id]() -> std::function<void()> {
        const Entity *e = core_.entities().find(id);
        if (!e) return nullptr;
        return [d, part, i, writable, again, id, v = value_(*e)] {
          d->known[id] = v;
          JsonObject x = d->a[part][i];
          x["entity"] = id;
          if (!writable) x["op"] = v.kind == 'n' ? "above" : "is";
          if (v.kind == 'b') x["value"] = true;
          else if (!v.options.empty()) x["value"] = v.options[0];
          else if (v.kind == 'n') x["value"] = v.value.available() ? std::round(v.value.num * 10) / 10 : v.min;
          else x["value"] = v.value.text;
          again();
        };
      });
    });
  };
  auto minutes = [this, d, again](const char *part, size_t i, const char *key) { time_(d->a[part][i][key] | 0, [d, part, i, key, again](int m) { d->a[part][i][key] = m; again(); }); };
  auto name_of = [d, this](const std::string &id) {
    auto k = d->known.find(id);
    return id.empty() ? t_("Choose") : k == d->known.end() ? id + " (" + t_("gone") + ")" : k->second.name;
  };
  auto part_box = [&](const char *part, size_t i) {
    lv_obj_t *o = box_(d->parts, LV_FLEX_FLOW_ROW), *w = box_(o, LV_FLEX_FLOW_ROW_WRAP);
    card_look(o);
    lv_obj_set_style_pad_all(o, 16, 0);
    lv_obj_set_width(w, 1);
    lv_obj_set_flex_grow(w, 1);
    lv_obj_set_style_pad_gap(w, 10, 0);
    to_the_left(w);
    button_(o, "×", [d, part, i, again] { d->a[part].as<JsonArray>().remove(i); again(); });
    return w;
  };
  auto rules = [&](const char *part, bool trigger) {
    for (size_t i = 0; i < d->a[part].size(); i++) {
      JsonObject x = d->a[part][i];
      std::string type = x["type"] | "", op = x["op"] | "";
      lv_obj_t *w = part_box(part, i);
      if (type == "value") {
        std::string id = x["entity"] | "";
        auto k = d->known.find(id);
        const ScreenValue *v = k == d->known.end() ? nullptr : &k->second;
        button(w, name_of(id) + "  ▼", [choose_entity, part, i] { choose_entity(part, i, false); });
        if (id.empty()) continue;
        bool number = v ? v->kind == 'n' : x["value"].is<double>(), yes_no = v && v->kind == 'b';
        std::string say = op == "above" ? t_("is above") : op == "below" ? t_("is below") : op == "not" ? t_("is not") : t_("is");
        if (yes_no) text_(w, say, normal_, DIM);
        else button(w, say, [d, part, i, op, number, again] { d->a[part][i]["op"] = number ? (op == "above" ? "below" : "above") : op == "is" ? "not" : "is"; again(); });
        button(w, value_text(v, x["value"]), [set_value, part, i] { set_value(part, i); });
        if (trigger) button(w, (x["for"] | 0) ? fill(t_("for {0}"), span_text(t, x["for"])) : t_("Only when it lasts a while"), [this, d, part, i, choose, again] {
          std::string rows = row_text("0", "", t_("At once"), "");
          for (int s : {60, 120, 300, 600, 900, 1800, 3600, 7200}) rows += row_text(std::to_string(s), "", span_text([this](const char *s) { return t_(s); }, s), "");
          choose(t_("for at least"), rows, std::to_string(d->a[part][i]["for"] | 0), [d, part, i, again](const std::string &s) { d->a[part][i]["for"] = atoi(s.c_str()); again(); });
        });
        if (v) text_(w, fill(t_("Now: {0}"), v->text), small_, DIM);
      } else if (type == "time") {
        button(w, clock_text(x["at"] | 0), [minutes, part, i] { minutes(part, i, "at"); });
        if (!trigger) { text_(w, t_("to"), normal_, DIM); button(w, clock_text(x["to"] | 0), [minutes, part, i] { minutes(part, i, "to"); }); }
        auto week = week_(false);
        int days = x["days"] | 127;
        for (int k = 0; k < 7; k++) {
          lv_obj_t *b = button_(w, week[k], [d, part, i, k, days, again] { if (days != 1 << k) d->a[part][i]["days"] = days ^ 1 << k; again(); }, days >> k & 1);
          lv_obj_set_style_pad_hor(b, 14, 0);
        }
      } else {
        const char *a = trigger ? "set" : "down", *b = trigger ? "rise" : "up";
        button(w, op == a ? (trigger ? t_("Sunset") : t_("The sun is down")) : trigger ? t_("Sunrise") : t_("The sun is up"), [d, part, i, op, a, b, again] { d->a[part][i]["op"] = op == a ? b : a; again(); });
        int offset = x["offset"] | 0;
        auto when = [this, t](int o) { return o ? fill(o < 0 ? t_("{0} before") : t_("{0} after"), span_text(t, std::abs(o) * 60)) : t_("exactly then"); };
        if (trigger) button(w, when(offset), [this, d, part, i, offset, choose, when, again] {
          std::string rows;
          for (int o : {-120, -60, -30, -15, 0, 15, 30, 60, 120}) rows += row_text(std::to_string(o), "", when(o), "");
          choose(t_("Time"), rows, std::to_string(offset), [d, part, i, again](const std::string &s) { d->a[part][i]["offset"] = atoi(s.c_str()); again(); });
        });
        if (!d->placed) text_(w, t_("The hub does not know your town yet. Set it in Settings."), small_, WARN);
      }
    }
  };
  auto actions = [&](const char *part) {
    for (size_t i = 0; i < d->a[part].size(); i++) {
      JsonObject x = d->a[part][i];
      lv_obj_t *w = part_box(part, i);
      if (x["type"] == "wait") {
        text_(w, t_("Wait"), normal_, DIM);
        button(w, span_text(t, x["seconds"] | 60), [this, d, part, i, again] {
          type_(t_("Minutes to wait"), plain_number((d->a[part][i]["seconds"] | 60) / 60.0), Typing::Number, "", [this, d, part, i, again](const std::string &s, std::string &err) {
            long n = std::lround(atof(s.c_str()) * 60);
            if (n < 1 || n > 86400) { err = t_("From 1 second to 24 hours"); return false; }
            d->a[part][i]["seconds"] = n;
            again();
            return true;
          });
        });
        continue;
      }
      std::string id = x["entity"] | "";
      button(w, name_of(id) + "  ▼", [choose_entity, part, i] { choose_entity(part, i, true); });
      if (id.empty()) continue;
      auto k = d->known.find(id);
      text_(w, t_("to"), normal_, DIM);
      button(w, value_text(k == d->known.end() ? nullptr : &k->second, x["value"]), [set_value, part, i] { set_value(part, i); });
    }
  };
  auto section = [&](const std::string &title, const std::string &hint) {
    lv_obj_t *h = words_(d->parts, title, TEXT, title_);
    lv_obj_set_style_margin_top(h, 16, 0);
    words_(d->parts, hint, DIM, small_);
  };
  auto adders = [&](const char *part, std::initializer_list<std::pair<std::string, const char *>> what) {
    lv_obj_t *r = box_(d->parts, LV_FLEX_FLOW_ROW_WRAP);
    to_the_left(r);
    for (auto &x : what) button_(r, "+ " + x.first, [d, part, x, again, choose_entity] {
      JsonDocument n;
      deserializeJson(n, x.second);
      d->a[part].add(n);
      size_t i = d->a[part].size() - 1;
      again();
      if (n["entity"].is<const char *>()) choose_entity(part, i, n["type"] == "set");           // the first thing that is needed
    });
  };
  const char *value = R"({"type":"value","entity":"","op":"is","value":""})", *set = R"({"type":"set","entity":"","value":""})", *wait = R"({"type":"wait","seconds":300})";
  section(t_("When"), d->a["when"].size() > 1 ? t_("Any of these starts it.") : t_("What starts it?"));
  rules("when", true);
  adders("when", {{t_("Value"), value}, {t_("Time"), R"({"type":"time","at":420})"}, {t_("Sun"), R"({"type":"sun","op":"set","offset":0})"}});
  section(t_("Only if"), t_("Optional. All of these must be so at that moment."));
  rules("if", false);
  adders("if", {{t_("Value"), value}, {t_("Time"), R"({"type":"time","at":420,"to":1320})"}, {t_("Sun"), R"({"type":"sun","op":"down","offset":0})"}});
  section(t_("Then"), t_("What it does, from top to bottom."));
  actions("then");
  adders("then", {{t_("Change something"), set}, {t_("Pause"), wait}});
  bool state = false;
  for (JsonObjectConst x : d->a["when"].as<JsonArrayConst>()) state |= x["type"] == "value";
  if (state) {
    section(t_("Afterwards"), t_("Optional. When it is no longer so, for example to turn it off again."));
    actions("after");
    adders("after", {{t_("Change something"), set}, {t_("Pause"), wait}});
  } else d->a["after"].to<JsonArray>();
  lv_obj_update_layout(p->screen);
  lv_obj_scroll_to_y(p->page, at, LV_ANIM_OFF);
}

// A time of day, on two wheels.
void Screen::time_(int now, std::function<void(int)> done) {
  Panel &p = panel_(t_("Time"), false, "Cancel");
  lv_obj_t *r = box_(p.body, LV_FLEX_FLOW_ROW), *wheel[2];
  lv_obj_set_flex_align(r, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER, LV_FLEX_ALIGN_CENTER);
  for (int k = 0; k < 2; k++) {
    std::string s;
    for (int i = 0; i < (k ? 60 : 24); i++) { char b[8]; snprintf(b, sizeof(b), i ? "\n%02d" : "%02d", i); s += b; }
    lv_obj_t *w = wheel[k] = lv_roller_create(r);
    lv_roller_set_options(w, s.c_str(), LV_ROLLER_MODE_INFINITE);
    lv_roller_set_visible_row_count(w, 5);
    lv_roller_set_selected(w, k ? now % 60 : now / 60, LV_ANIM_OFF);
    lv_obj_set_width(w, 190);
    lv_obj_set_style_text_font(w, big_, 0);
    lv_obj_set_style_text_color(w, lv_color_hex(DIM), 0);
    lv_obj_set_style_bg_color(w, lv_color_hex(CARD), 0);
    lv_obj_set_style_border_width(w, 0, 0);
    lv_obj_set_style_radius(w, 20, 0);
    lv_obj_set_style_bg_color(w, lv_color_hex(LINE), LV_PART_SELECTED);
    lv_obj_set_style_text_color(w, lv_color_hex(TEXT), LV_PART_SELECTED);
  }
  uint32_t n = p.number;
  main_(p, t_("Save"), [this, n, done, h = wheel[0], m = wheel[1]] { int t = lv_roller_get_selected(h) * 60 + lv_roller_get_selected(m); leave_(n); done(t); });
}

}  // namespace kopplo
