// What the screen shows, collected on the core's thread. Only what is on the page, to keep it small.
#include <algorithm>
#include <cmath>
#include <cstring>
#include "kopplo/screen.h"

namespace kopplo {

static std::string number(double v) {
  char b[48];
  snprintf(b, sizeof(b), std::fabs(v) >= 100 ? "%.1f" : "%.2f", v);
  std::string s = b;
  while (s.back() == '0') s.pop_back();
  if (s.back() == '.') s.pop_back();
  if (s == "-0") s = "0";
  size_t point = std::min(s.find('.'), s.size()), first = s[0] == '-';
  if (point - first > 4) for (size_t i = point; i > first + 3; ) s.insert(i -= 3, "\u00A0");
  return s;
}

ScreenValue Screen::value_(const Entity &e) {
  ScreenValue v;
  v.id = e.id;
  v.name = core_.translate(e.package, e.name);
  v.value = e.value;
  if (e.writable && e.type != "text") {
    v.control = e.type;
    v.min = e.min; v.max = e.max; v.step = e.step > 0 ? e.step : 1;
    v.options = e.options;
  }
  if (!e.value.available()) { v.text = e.updated ? tc_("Unavailable") : "…"; v.look = 'd'; }
  else if (e.device_class == "timestamp") {
    time_t t = (time_t) e.value.num, now = time(nullptr);
    tm x, y;
    localtime_r(&t, &x);
    localtime_r(&now, &y);
    char b[24];
    strftime(b, sizeof(b), x.tm_yday == y.tm_yday && x.tm_year == y.tm_year ? "%H:%M" : "%Y-%m-%d %H:%M", &x);
    v.text = b;
  } else if (e.value.type == ValueType::Bool) {
    bool on = e.value.num != 0;
    if (e.device_class == "problem") { v.text = on ? tc_("Problem") : tc_("No"); v.look = on ? 'b' : 'o'; }
    else if (e.device_class == "connectivity") { v.text = on ? tc_("Yes") : tc_("No"); v.look = on ? 'o' : 'w'; }
    else { v.text = on ? tc_("On") : tc_("Off"); v.look = on ? 'o' : 0; }
  } else if (e.value.type == ValueType::Number) {
    bool kilo = e.unit == "W" && std::fabs(e.value.num) >= 1000;
    v.text = number(kilo ? e.value.num / 1000 : e.value.num);
    if (!e.unit.empty()) v.text += "\u00A0" + (kilo ? "kW" : e.unit);
  } else v.text = core_.translate(e.package, e.value.text);
  return v;
}

ScreenCard Screen::card_(const Installed &p, bool all) {
  static constexpr size_t FEW = 6;                     // on the home page
  ScreenCard c;
  c.id = p.manifest.id;
  c.name = p.manifest.name;
  if (p.state == PackageState::Error) { c.note = p.error; c.bad = true; }
  else if (p.script && !p.script->status().empty()) c.note = core_.translate(c.id, p.script->status());
  std::vector<const Entity *> mine;
  for (auto it = core_.entities().all().lower_bound(c.id + "."); it != core_.entities().all().end() && it->second.package == c.id; ++it) mine.push_back(&it->second);
  std::sort(mine.begin(), mine.end(), [](const Entity *a, const Entity *b) { return a->order < b->order; });
  c.total = mine.size();
  for (const Entity *e : mine) {
    if (all || c.values.size() < FEW) c.values.push_back(value_(*e));
    if (!e->series.empty() && c.charts.size() < (all ? 4 : 1)) c.charts.push_back({e->id, core_.translate(c.id, e->name), e->unit, e->series_rev, e->series});
  }
  return c;
}

// Installed packages of one kind, or the automations and the owner's own scripts.
void Screen::items_on_the_core_(ScreenData &d, const std::string &page) {
  bool automations = page == "/automation";
  if (automations) for (auto &kv : core_.automations.all()) {
    const Automation &a = kv.second;
    ScreenItem i;
    i.id = a.id;
    i.name = a.name;
    i.on = a.on;
    // What an AI has written is looked at on the web page first: there is room for all of it there.
    i.can_turn = a.on || a.by.empty();
    i.can_run = a.by.empty();
    if (!i.can_turn) { i.below = tc_("Suggested by your AI. Look at it on the web page, then turn it on there."); i.look = 'w'; }
    else if (a.running) i.below = tc_("Running now");
    else if (a.active) { i.below = tc_("Active now"); i.look = 'o'; }
    else if (!a.last_run) i.below = tc_("Has not run yet");
    else {
      char b[24];
      time_t t = (time_t) a.last_run;
      tm x;
      localtime_r(&t, &x);
      strftime(b, sizeof(b), "%Y-%m-%d %H:%M", &x);
      i.below = std::string(b) + (a.result.empty() ? "" : "  ·  " + tc_(a.result.c_str()));
    }
    d.items.push_back(std::move(i));
  }
  for (auto &kv : core_.packages()) {
    const Installed &p = kv.second;
    if (p.manifest.type != (automations ? "script" : page.substr(1))) continue;
    ScreenItem i;
    i.id = kv.first;
    i.name = p.manifest.name;
    i.script = true;
    i.on = p.enabled;
    if (!p.enabled) i.below = tc_("Off");
    else if (p.state == PackageState::Error) { i.below = p.error; i.look = 'b'; }
    else if (p.state == PackageState::NeedsSetup) { i.below = tc_("Needs its settings. Open the hub's web page."); i.look = 'w'; }
    else if (p.script && !p.script->status().empty()) { i.below = core_.translate(kv.first, p.script->status()); i.look = 'w'; }
    else { i.below = tc_("Running"); i.look = 'o'; }
    d.items.push_back(std::move(i));
  }
}

// Worked out again once a minute, or when something else is asked for.
std::shared_ptr<const std::vector<ScreenCurves>> Screen::curves_on_the_core_(const std::string &span) {
  static constexpr size_t POINTS = 240;                // more than that nobody sees
  auto chosen = core_.history.chosen();
  std::string of = span;
  for (auto &c : chosen) of += "," + c.first + std::to_string(c.second);
  int64_t now = core_.platform().now();
  if (curves_now_ && of == curves_of_ && now - curves_at_ >= 0 && now - curves_at_ < 60) return curves_now_;
  auto out = std::make_shared<std::vector<ScreenCurves>>();
  for (auto &c : chosen) {
    const Entity *e = core_.entities().find(c.first);
    History::Line l;
    if (!e || !core_.history.line(c.first, span, 0, l) || l.at.empty()) continue;
    if (l.meter && span == "year") {                   // a bar for each month
      std::vector<int64_t> at;
      std::vector<float> v;
      for (size_t i = 0, month = 99; i < l.at.size(); i++) {
        time_t t = (time_t) l.at[i];
        tm x;
        localtime_r(&t, &x);
        if ((size_t) x.tm_mon != month) { month = x.tm_mon; at.push_back(l.at[i]); v.push_back(NAN); }
        if (!std::isnan(l.mean[i])) v.back() = (std::isnan(v.back()) ? 0 : v.back()) + l.mean[i];
      }
      l.at = at;
      l.mean = v;
    }
    ScreenCurves::Line x{core_.translate(e->package, e->name), c.second, {}, NAN, NAN, 0};
    int n = 0;
    for (size_t i = 0; i < l.mean.size(); i++) {
      if (std::isnan(l.mean[i])) continue;
      float lo = l.min.empty() ? l.mean[i] : l.min[i], hi = l.max.empty() ? l.mean[i] : l.max[i];
      x.lo = n ? std::min(x.lo, lo) : lo;
      x.hi = n ? std::max(x.hi, hi) : hi;
      x.sum += l.mean[i];
      n++;
    }
    if (n && !l.meter) x.sum /= n;
    std::vector<int64_t> at;
    size_t step = (l.at.size() + POINTS - 1) / POINTS;
    for (size_t i = 0; i < l.at.size(); i += step) {
      float s = 0;
      int k = 0;
      for (size_t j = i; j < std::min(i + step, l.at.size()); j++) if (!std::isnan(l.mean[j])) { s += l.mean[j]; k++; }
      at.push_back(l.at[i]);
      x.v.push_back(k ? s / k : NAN);
    }
    auto same = std::find_if(out->begin(), out->end(), [&](const ScreenCurves &o) { return o.meter == l.meter && o.yes_no == l.yes_no && (l.yes_no || o.unit == e->unit) && o.at.size() == at.size(); });
    if (same == out->end()) {
      out->emplace_back();
      same = out->end() - 1;
      same->unit = e->unit; same->meter = l.meter; same->yes_no = l.yes_no; same->at = at; same->end = l.end;
    }
    same->lines.push_back(std::move(x));
  }
  curves_of_ = of;
  curves_at_ = now;
  return curves_now_ = out;
}

// Null when nothing has changed since the last time.
std::shared_ptr<const ScreenData> Screen::look_(const std::string &package) {
  std::string network = api_.network_info ? "{" + api_.network_info() + "}" : "{}";
  JsonDocument n;
  deserializeJson(n, network);
  const ScreenSettings &s = api_.screen();
  std::string address = n["address"] | "", load;
  if (package == "/settings" && api_.board_load) {     // moves all the time, so only when it is on the page
    JsonDocument b;
    deserializeJson(b, "{" + api_.board_load() + "}");
    int busy = 0;
    for (JsonVariantConst v : b["processor"].as<JsonArrayConst>()) busy = std::max(busy, v | 0);
    double total = b["memory_total"] | 0.0;
    load = std::to_string(busy) + " % · " + std::to_string((int) (total ? 100 - core_.platform().big_free_bytes() * 100.0 / total : 0)) + " %";
  }
  char rest[64];
  snprintf(rest, sizeof(rest), "/%d/%d/%d/%d/%u/%d", s.brightness, s.clock_after, s.off_after, s.rotation, (unsigned) api_.mcp.proposals().size(), api_.needs_setup());
  // Not the signal strength: it is never the same twice.
  std::string seen = package + "|" + address + "|" + (n["online"] | false ? "1" : "0") + (n["setup_name"] | "") + "|" + (n["ssid"] | "") + load + rest;
  std::shared_ptr<const std::vector<ScreenCurves>> curves;
  if (package.compare(0, 9, "/history/") == 0) {       // its values have no other use for the page, so it waits for new curves only
    curves = curves_on_the_core_(package.substr(9));
    seen += "|" + std::to_string(curves_at_) + "|" + std::to_string((uintptr_t) curves.get());
    seen_rev_ = core_.entities().rev();
  }
  if (core_.entities().rev() == seen_rev_ && core_.shape() == seen_shape_ && seen == seen_) return nullptr;
  seen_rev_ = core_.entities().rev();
  seen_shape_ = core_.shape();
  seen_ = seen;

  if (!texts_ || texts_language_ != core_.language()) {
    auto texts = std::make_shared<Texts>();
    JsonDocument all, only;
    only[core_.language()] = true;
    deserializeJson(all, languages, DeserializationOption::Filter(only));
    for (JsonPairConst kv : all[core_.language()].as<JsonObjectConst>()) if (*(kv.value() | "")) (*texts)[kv.key().c_str()] = kv.value() | "";
    texts_ = texts;
    texts_language_ = core_.language();
  }
  auto d = std::make_shared<ScreenData>();
  d->texts = texts_;
  d->name = api_.name();
  d->setup = api_.needs_setup();
  d->online = n["online"] | false;
  d->address = address;
  d->network = n["ssid"] | "";
  d->setup_name = n["setup_name"] | "";
  d->load = load;
  d->safe_mode = core_.safe_mode();
  d->proposals = api_.mcp.proposals().size();
  d->settings = s;
  for (const char *c : {"US", "CA", "AU", "NZ", "IN", "PH"}) if (api_.country() == c) d->clock_12h = true;
  if (api_.hub_info) {
    JsonDocument h;
    deserializeJson(h, "{" + api_.hub_info() + "}");
    d->version = h["version"] | "";
  }
  d->page = package;
  if (package == "/settings") return d;
  d->curves = curves;
  if (curves) return d;
  if (package[0] == '/') { items_on_the_core_(*d, package); return d; }
  for (auto &kv : core_.packages()) {
    if (!package.empty() && package != kv.first) continue;
    ScreenCard c = card_(kv.second, !package.empty());
    if (c.total || c.bad) d->cards.push_back(std::move(c));
  }
  return d;
}

}  // namespace kopplo
