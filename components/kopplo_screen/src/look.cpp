// What the screen shows, collected on the core's thread. Only what is on the page, to keep it small.
#include <algorithm>
#include <cmath>
#include <cstring>
#include "parts.h"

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
  v.name = core_.value_name(e);
  v.value = e.value;
  v.unit = e.unit;
  v.kind = e.value.type == ValueType::Bool || e.type == "switch" || e.type == "binary_sensor" ? 'b' : !e.options.empty() ? 'o' : e.value.type == ValueType::Text || e.type == "text" ? 't' : 'n';
  if (e.writable) {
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

// A card for every device, and one for what belongs to the package itself.
void Screen::cards_of_(const Installed &p, const std::string &only, bool all, std::vector<ScreenCard> &to) {
  static constexpr size_t FEW = 6;                     // on the home page
  const std::string &id = p.manifest.id;
  std::vector<const Entity *> mine;
  for (auto it = core_.entities().all().lower_bound(id + "."); it != core_.entities().all().end() && it->second.package == id; ++it) mine.push_back(&it->second);
  std::sort(mine.begin(), mine.end(), [](const Entity *a, const Entity *b) { return a->order < b->order; });
  size_t first = to.size();
  auto card = [&](const std::string &device) -> ScreenCard & {
    for (size_t i = first; i < to.size(); i++) if (to[i].id.compare(id.size() + 1, std::string::npos, device) == 0) return to[i];
    ScreenCard c;
    c.id = id + "/" + device;
    c.name = core_.device_name(id, device);
    c.room = core_.room_of(id, device);
    to.push_back(std::move(c));
    return to.back();
  };
  for (const Entity *e : mine) {
    if (!only.empty() && only != "/" + e->device) continue;
    if (!all && core_.look(id, e->key).hidden) continue;
    ScreenCard &c = card(e->device);
    c.total++;
    if (all || c.values.size() < FEW) c.values.push_back(value_(*e));
    if (!e->series.empty() && c.charts.size() < (all ? 4 : 1)) c.charts.push_back({e->id, core_.value_name(*e), e->unit, e->series_rev, e->series});
  }
  std::string note = p.state == PackageState::Error ? p.error : p.script ? core_.translate(id, p.script->status()) : "";
  if (note.empty() || (to.size() == first && p.state != PackageState::Error)) return;
  ScreenCard &c = to.size() == first ? card(only.empty() ? "" : only.substr(1)) : to[first];
  c.note = note;
  c.bad = p.state == PackageState::Error;
}

// By room, in the order of their names; without a room last.
static bool by_room(const ScreenCard &a, const ScreenCard &b) { return a.room.empty() != b.room.empty() ? b.room.empty() : a.room < b.room; }

// As the owner has arranged them, here or on the web page. What is new comes last.
void Screen::home_cards_(std::vector<ScreenCard> &cards, bool hidden_too) {
  std::stable_sort(cards.begin(), cards.end(), by_room);
  thermostats_(cards);
  const HomeCards &h = core_.home_cards();
  if (!hidden_too) cards.erase(std::remove_if(cards.begin(), cards.end(), [&](const ScreenCard &c) { return h.hidden.count(key_of(c)); }), cards.end());
  if (!h.order.empty()) std::stable_sort(cards.begin(), cards.end(), [&](const ScreenCard &a, const ScreenCard &b) { return core_.home_place(key_of(a)) < core_.home_place(key_of(b)); });
  for (ScreenCard &c : cards) {
    c.over = c.room;
    if (c.id.find('/') == std::string::npos && !c.room.empty()) { c.over = c.name; c.name = c.room; }        // a floor
  }
}

// Several thermostats of one package, on the same floor: one card with a line for each, as on the web page.
void Screen::thermostats_(std::vector<ScreenCard> &cards) {
  struct Parts { const ScreenValue *now{nullptr}, *target{nullptr}, *heating{nullptr}; };
  auto parts = [](const ScreenCard &c, Parts &p) {
    if (c.total != c.values.size() || c.values.size() < 2 || c.values.size() > 3 || !c.charts.empty()) return false;
    for (const ScreenValue &v : c.values) {
      const bool degrees = v.unit == "°C" || v.unit == "°F";
      const ScreenValue *&to = v.control == "number" && degrees ? p.target : v.control.empty() && degrees ? p.now : p.heating;
      if (to || (&to == &p.heating && (v.kind != 'b' || !v.control.empty()))) return false;
      to = &v;
    }
    return p.now && p.target;
  };
  auto package = [](const ScreenCard &c) { return c.id.substr(0, c.id.find('/')); };
  std::vector<ScreenCard> out;
  for (size_t i = 0; i < cards.size(); i++) {
    Parts p;
    if (cards[i].id.empty()) continue;                 // is in an earlier card
    if (!parts(cards[i], p)) { out.push_back(std::move(cards[i])); cards[i].id.clear(); continue; }
    ScreenCard all;
    all.id = package(cards[i]);
    all.name = core_.device_name(all.id, "");
    all.room = cards[i].room;
    std::vector<size_t> used;
    for (size_t k = i; k < cards.size(); k++) {
      Parts q;
      if (cards[k].id.empty() || package(cards[k]) != all.id || cards[k].room != all.room || !parts(cards[k], q)) continue;
      ScreenValue v = *q.target;
      v.name = cards[k].name;
      v.card = cards[k].id;
      v.beside = q.now->text;
      v.beside_look = q.heating && q.heating->value.available() && q.heating->value.num ? 'w' : 0;
      all.values.push_back(std::move(v));
      if (all.note.empty()) { all.note = cards[k].note; all.bad = cards[k].bad; }
      used.push_back(k);
    }
    if (used.size() < 2) { out.push_back(std::move(cards[i])); cards[i].id.clear(); continue; }
    for (size_t k : used) cards[k].id.clear();
    all.total = all.values.size();
    out.push_back(std::move(all));
  }
  cards = std::move(out);
}

// Installed packages of one kind, or the automations and the owner's own scripts.
void Screen::items_on_the_core_(ScreenData &d, const std::string &page) {
  auto moment = [this](int64_t s) {
    time_t t = (time_t) s, now = time(nullptr);
    tm x, y;
    localtime_r(&t, &x);
    localtime_r(&now, &y);
    std::string day = x.tm_yday == y.tm_yday && x.tm_year == y.tm_year ? "" : std::to_string(x.tm_mday) + "/" + std::to_string(x.tm_mon + 1) + " ";
    return day + hour_text(s, api_.clock_12h(), true);
  };
  if (page == "/automation") for (auto &kv : core_.automations.all()) {
    const Automation &a = kv.second;
    ScreenItem i;
    i.id = a.id;
    i.name = a.name;
    i.on = a.on;
    i.active = a.active;
    i.by_ai = !a.by.empty();
    i.text = story_(a);
    if (i.by_ai) {
      i.note = fill(tc_("Suggested by {0}"), a.by) + (a.on ? "" : ". " + tc_("Look at it, then turn it on."));
      i.note_look = 'm';
      auto old = core_.automations.all().find(a.replaces);
      if (old != core_.automations.all().end()) i.note += " " + fill(tc_("It then takes the place of “{0}”."), old->second.name);
    }
    if (auto *c = core_.clash(a.name)) { i.note = clash_(*c, a.name); i.note_look = 'w'; }
    std::string also;
    if (a.on && i.note.empty()) for (auto &x : core_.automations.others(a)) also += (also.empty() ? "" : ", ") + x;
    std::string last = a.last_run ? moment(a.last_run) : "";
    if (a.running) i.small = tc_("Running now");
    else if (a.active) i.small = fill(tc_("Active since {0}"), last);
    else if (last.empty()) i.small = tc_("Has not run yet");
    else i.small = fill(tc_("Last time {0}"), last) + (a.result.empty() ? "" : ": " + tc_(a.result.c_str()));
    if (!also.empty()) i.small += "\n" + fill(tc_("Also controlled by: {0}"), also);
    d.items.push_back(std::move(i));
  }
  else for (auto &kv : core_.packages()) {
    const Installed &p = kv.second;
    if (p.manifest.type != page.substr(1)) continue;
    ScreenItem i;
    i.id = kv.first;
    i.package = true;
    i.name = core_.translate(kv.first, p.manifest.name);
    i.text = core_.translate(kv.first, p.manifest.description);
    i.on = p.enabled;
    i.settings = !p.manifest.settings.empty();
    switch (p.state) {
      case PackageState::Running: i.state = tc_("Running"); i.look = 'o'; break;
      case PackageState::Off: i.state = tc_("Off"); i.look = 'd'; break;
      case PackageState::NeedsSetup: i.state = tc_("Needs settings"); i.look = 'w'; i.needs_settings = true; break;
      default: i.state = tc_("Error"); i.look = 'b';
    }
    if (!p.error.empty()) { i.note = p.error; i.note_look = 'b'; }
    else if (p.script && !p.script->status().empty()) {
      i.note = core_.translate(kv.first, p.script->status());
      if (std::string other = core_.same_address(p); !other.empty()) i.note += ". " + fill(tc_("{0} has the same address."), other);
      i.note_look = 'w';
    }
    else if (auto *c = core_.clash(kv.first)) { i.note = clash_(*c, kv.first); i.note_look = 'w'; }
    size_t many = 0;
    for (auto &x : core_.entities().devices()) many += x.second.package == kv.first;
    i.small = fill(p.is_signed ? tc_("Version {0}") : tc_("Version {0}, not signed by Kopplo"), p.manifest.version);
    if (size_t values = core_.entities().count(kv.first)) i.small += "  ·  " + (many ? fill(many == 1 ? tc_("1 device") : tc_("{0} devices"), std::to_string(many)) + ", " : "") + fill(values == 1 ? tc_("1 value") : tc_("{0} values"), std::to_string(values));
    if (p.manifest.type != "script") i.update = core_.catalog.newer(kv.first, p.manifest.version);
    d.items.push_back(std::move(i));
  }
}

std::string Screen::clash_(const Core::Clash &c, const std::string &who) const {
  std::string other = c.a == who ? c.b : c.a;
  auto p = core_.packages().find(other);
  const Entity *e = core_.entities().find(c.entity);
  return fill(tc_("Conflict: this and “{0}” set {1} to different things within a minute. The last one wins."), {p == core_.packages().end() ? other : core_.translate(other, p->second.manifest.name), e ? core_.full_name(*e) : c.entity});
}

// The settings page: the same facts as on the web page.
void Screen::facts_on_the_core_(ScreenData &d) {
  auto fact = [&d](const char *key, const std::string &text, char look = 0, int part = -1) { d.facts.push_back({key, text, look, part}); };
  JsonDocument h, b, c;
  deserializeJson(h, api_on_the_core_("GET", "/api/hub", "").body);
  std::string name = h["name"] | "", place = h["place"] | "", country = h["country"] | "", tail = h["tailscale"]["state"] | "";
  fact("name", name.empty() ? tc_("Home") : name);
  fact("town", place.empty() ? tc_("Not set") : place, place.empty() ? 'd' : 0);
  fact("country", country.empty() ? tc_("Not set") : country_name(country), country.empty() ? 'd' : 0);
  time_t now = (time_t) core_.platform().now();
  char day[16] = "";
  tm l;
  localtime_r(&now, &l);
  strftime(day, sizeof(day), "%Y-%m-%d ", &l);
  fact("clock", now ? day + hour_text(now, d.clock_12h, true) : tc_("Not set"), now ? 0 : 'w');
  bool online = h["online"] | false;
  int signal = h["signal"] | 0;
  fact("network", online ? h["ssid"] | "" : tc_("Not connected"), online ? 0 : 'w');
  if (signal) fact("signal", signal >= -60 ? tc_("Strong signal") : signal >= -75 ? tc_("Good signal") : tc_("Weak signal"), signal >= -75 ? 0 : 'w');
  if (!d.address.empty()) fact("address", d.address);
  if (api_.board_load) {
    deserializeJson(b, "{" + api_.board_load() + "}");
    double cpu = 0;
    for (JsonVariantConst v : b["processor"].as<JsonArrayConst>()) cpu += v.as<double>() / b["processor"].size();
    auto gauge = [&](const char *key, double used, double total) { if (total > 0) fact(key, std::to_string((int) std::lround(used / total * 100)) + " %", used / total > .9 ? 'b' : used / total > .75 ? 'w' : 0, (int) std::lround(used / total * 100)); };
    gauge("processor", cpu, 100);
    double memory = b["memory_total"] | 0.0, fast = b["fast_total"] | 0.0;
    gauge("memory", memory - core_.platform().big_free_bytes(), memory);
    gauge("fast", fast - (b["fast_free"] | 0.0), fast);
    gauge("storage", b["storage_used"] | 0.0, b["storage_total"] | 0.0);
  }
  long up = h["uptime"] | 0L;
  fact("version", h["version"] | tc_("Simulator"));
  fact("uptime", fill(tc_("{0} d {1} h"), {std::to_string(up / 86400), std::to_string(up / 3600 % 24)}));
  if (d.proposals) fact("proposals", fill(tc_("{0} waiting for your approval"), std::to_string(d.proposals)), 'w');
  deserializeJson(c, core_.history.card_json());
  std::string card = c["state"] | "no_slot";
  if (card != "no_slot") {
    auto size = [](double n) { char b[24]; if (n >= 1e9) snprintf(b, sizeof(b), "%.1f GB", n / 1e9); else snprintf(b, sizeof(b), "%.0f MB", n / 1e6); return std::string(b); };
    if (card == "ready") {
      fact("card", tc_("Recording"), 'o');
      fact("card_free", fill(tc_("{0} of {1}"), {size(c["free"] | 0.0), size(c["total"] | 0.0)}));
      std::string since = c["since"] | "";
      fact("card_since", since.size() < 8 ? tc_("Just started") : since.substr(0, 4) + "-" + since.substr(4, 2) + "-" + since.substr(6));
    } else if (card == "none") { fact("card", tc_("No card"), 'd'); fact("card_help", tc_("Put in a microSD card to keep more. One of 4 to 32 GB is right as it comes from the shop."), 'd'); }
    else if (card == "checking") fact("card", tc_("Looking at it"), 'd');
    else if (card == "formatting") fact("card", tc_("Erasing"), 'd');
    else if (card == "format") { fact("card", tc_("Wrong format"), 'w'); fact("card_help", tc_("The card is not in the FAT32 format. The hub can erase it and give it the right one."), 'd'); }
    else if (card == "stopped") { fact("card", tc_("Not in use"), 'w'); fact("card_help", tc_("The hub restarted while it looked at this card, so it leaves it alone now."), 'd'); }
    else { fact("card", tc_("Does not work"), 'b'); fact("card_help", tc_("The hub cannot read and write this card reliably. Try another card."), 'd'); }
  }
  if (!h["tailscale"].isNull()) {
    bool on = h["tailscale"]["on"] | false;
    if (on) fact("tailscale", tail == "connected" ? h["tailscale"]["address"] | "" : tail == "connecting" ? tc_("Connecting") : tc_("Not connected"), tail == "connected" ? 'o' : 'w');
    d.shape = on ? "T" : "t";
  }
  d.shape += card;
  d.update_alone = core_.updates.is_auto();
  d.shape += d.update_alone ? "N" : "n";
  for (const Updates::Update &u : core_.updates.list()) {
    ScreenUpdate x{u.id, u.name, fill(tc_("{0} is installed, {1} is new"), {u.have, u.version}), core_.updates.error(u.id), u.more, core_.updates.busy(u.id), u.skipped};
    if (u.id == Firmware::ID && core_.firmware.busy()) x.text = fill(tc_("Installing, {0} %. The hub restarts afterwards."), std::to_string(core_.firmware.percent() / 5 * 5));
    if (!x.error.empty()) x.error = tc_(x.error.c_str());
    d.shape += "\n" + u.id + u.version + (x.busy ? "b" + x.text : "") + (x.skipped ? "s" : "") + x.error;
    d.updates.push_back(std::move(x));
  }
  for (const ScreenFact &f : d.facts) d.shape += "," + f.key;
}

// Worked out again once a minute, or when something else is asked for.
std::shared_ptr<const std::vector<ScreenCurves>> Screen::curves_on_the_core_(const std::string &span, int back) {
  auto chosen = core_.history.chosen();
  std::string of = span + std::to_string(back);
  for (auto &c : chosen) of += "," + c.first + std::to_string(c.second);
  int64_t now = core_.platform().now();
  if (curves_now_ && of == curves_of_ && now - curves_at_ >= 0 && now - curves_at_ < 60) return curves_now_;
  curves_of_ = of;
  curves_at_ = now;
  return curves_now_ = std::make_shared<const std::vector<ScreenCurves>>(curves_of_the_(chosen, span, back));
}
std::vector<ScreenCurves> Screen::curves_of_the_(const History::Chosen &chosen, const std::string &span, int back) {
  static constexpr size_t POINTS = 240;                // more than that nobody sees
  std::vector<ScreenCurves> all, *out = &all;
  for (auto &c : chosen) {
    const Entity *e = core_.entities().find(c.first);
    History::Line l;
    if (!e || !core_.history.line(c.first, span, back, l) || l.at.empty()) continue;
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
    ScreenCurves::Line x{core_.full_name(*e), c.second, {}, NAN, NAN, 0};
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
  return all;
}

// Null when nothing has changed since the last time.
std::shared_ptr<const ScreenData> Screen::look_(const std::string &package) {
  std::string network = api_.network_info ? "{" + api_.network_info() + "}" : "{}";
  JsonDocument n;
  deserializeJson(n, network);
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
  const ScreenSettings &s = api_.screen();
  d->texts = texts_;
  d->name = api_.name();
  d->setup = api_.needs_setup();
  d->online = n["online"] | false;
  d->address = n["address"] | "";
  d->setup_name = n["setup_name"] | "";
  d->safe_mode = core_.safe_mode();
  d->proposals = api_.mcp.proposals().size();
  d->new_versions = core_.updates.count();
  d->settings = s;
  d->clock_12h = api_.clock_12h();
  d->page = package;
  bool settings = package == "/settings";
  if (settings) facts_on_the_core_(*d);
  if (package.empty()) core_.catalog.forget();

  char rest[64];
  snprintf(rest, sizeof(rest), "/%d/%d/%d/%d/%u/%d%d", s.brightness, s.clock_after, s.off_after, s.rotation, (unsigned) d->proposals, d->setup, d->online);
  // Not the signal strength: it is never the same twice.
  std::string seen = package + "|" + d->address + "|" + d->setup_name + "|" + d->name + core_.language() + rest;
  for (const ScreenFact &f : d->facts) seen += "|" + f.text;
  if (package.compare(0, 9, "/history/") == 0) {       // its values have no other use for the page, so it waits for new curves only
    size_t slash = package.find('/', 9);
    d->curves = curves_on_the_core_(package.substr(9, slash - 9), slash == std::string::npos ? 0 : atoi(package.c_str() + slash + 1));
    seen += "|" + std::to_string(curves_at_) + "|" + std::to_string((uintptr_t) d->curves.get());
  }
  const bool energy = package.compare(0, 8, "/energy/") == 0;
  if (energy) {
    size_t slash = package.find('/', 8);
    energy_on_the_core_(*d, package.substr(8, slash - 8), slash == std::string::npos ? 0 : atoi(package.c_str() + slash + 1));
    seen += "|" + std::to_string((uintptr_t) d->energy->used.get());
  }
  if (d->curves || settings) seen_rev_ = core_.entities().rev();
  if (core_.entities().rev() == seen_rev_ && core_.shape() == seen_shape_ && seen == seen_) return nullptr;
  seen_rev_ = core_.entities().rev();
  seen_shape_ = core_.shape();
  seen_ = seen;
  if (settings || d->curves || energy) return d;
  if (package[0] == '/') {
    items_on_the_core_(*d, package);
    if (package == "/integration") for (const Finder::Match &m : core_.finder.matches()) {
      ScreenFound f{m.id, m.name, "", m.installed};
      for (const Neighbour &x : m.devices) f.devices += (f.devices.empty() ? "" : ", ") + x.name;
      d->found.push_back(std::move(f));
    }
    if (package == "/integration") d->searched = !core_.finder.ask_all ? -3 : core_.finder.searching() ? -2 : core_.finder.searched();
    return d;
  }
  for (auto &kv : core_.packages()) {
    if (!package.empty() && package.substr(0, package.find('/')) != kv.first) continue;
    size_t dev = package.find('/');
    std::set<std::string> devices;                     // one with several shows them as cards, to choose from
    if (!package.empty() && dev == std::string::npos) for (auto &e : core_.entities().all()) if (e.second.package == kv.first) devices.insert(e.second.device);
    cards_of_(kv.second, dev == std::string::npos ? "" : package.substr(dev), !package.empty() && devices.size() < 2, d->cards);
  }
  if (package.empty()) home_cards_(d->cards, false);
  else if (package.find('/') == std::string::npos) {
    std::stable_sort(d->cards.begin(), d->cards.end(), by_room);
    thermostats_(d->cards);
    if (!package.empty() && core_.packages().count(package)) d->title = core_.device_name(package, "");
    // All of them belong to this package, so the floor is a better name for the card.
    if (!package.empty()) for (ScreenCard &c : d->cards) if (c.id == package && !c.room.empty()) c.name = c.room;
  }
  return d;
}

}  // namespace kopplo
