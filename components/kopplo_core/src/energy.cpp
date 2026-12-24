#include "kopplo/energy.h"
#include <unistd.h>
#include <algorithm>
#include <cmath>
#include <ctime>
#include <map>
#include "kopplo/core.h"

namespace kopplo {

static double value_of(Core &core, const std::string &id) {
  const Entity *e = id.empty() ? nullptr : core.entities().find(id);
  if (!e || e->value.type != ValueType::Number) return NAN;
  return e->unit == "kW" ? e->value.num * 1000 : e->value.num;
}
static bool is_power(const Entity &e) { return e.unit == "W" || e.unit == "kW"; }
static bool is_energy(const Entity &e) { return e.unit == "kWh" || e.unit == "Wh" || e.unit == "MWh"; }
static double in_kwh(const std::string &unit) { return unit == "Wh" ? 0.001 : unit == "MWh" ? 1000 : 1; }

// ---------------------------------------------------------------- what is what
// The integrations use the same keys for the same things, see docs/packages.md. The first name in a list that a package has is used.
void Energy::find_() {
  std::map<std::string, std::map<std::string, const Entity *>> all;
  for (auto &kv : core_.entities().all()) all[kv.second.package][kv.second.key] = &kv.second;
  Setup s;
  std::string grid_from;
  auto any = [](const std::map<std::string, const Entity *> &p, std::initializer_list<const char *> keys, bool (*fits)(const Entity &)) -> const Entity * {
    for (const char *k : keys) if (auto it = p.find(k); it != p.end() && fits(*it->second)) return it->second;
    return nullptr;
  };
  auto percent = [](const Entity &e) { return e.unit == "%"; };
  auto price = [](const Entity &e) { return e.unit.size() > 4 && e.unit.compare(e.unit.size() - 4, 4, "/kWh") == 0; };
  for (auto &[id, p] : all) {
    const Entity *sun = any(p, {"solar_power", "solar"}, is_power), *made = any(p, {"solar_total", "solar_energy"}, is_energy);
    if (!made && sun) made = any(p, {"energy_total"}, is_energy);
    if (sun && s.solar.size() < MAX_SOURCES) s.solar.push_back(sun->id);
    if (made && s.made.size() < MAX_SOURCES) s.made.push_back(made->id);
    // One meter for the grid, although an inverter and a meter may both tell it: one that knows both ways comes first.
    const Entity *in = any(p, {"bought_total", "bought", "imported"}, is_energy), *out = any(p, {"sold_total", "sold", "exported"}, is_energy), *grid = any(p, {"grid_power", "grid"}, is_power);
    if (in && (s.bought.empty() || (s.sold.empty() && out))) {
      s.bought = {in->id};
      s.sold.clear();
      if (out) s.sold = {out->id};
      if (!grid) grid = any(p, {"power"}, is_power);
      if (grid || !s.grid.empty()) s.grid = grid ? grid->id : s.grid;
    } else if (grid && s.grid.empty()) s.grid = grid->id;
    if (const Entity *b = any(p, {"battery_power"}, is_power); b && s.battery.empty()) {
      s.battery = b->id;
      if (const Entity *l = any(p, {"battery_level", "battery"}, percent)) s.level = l->id;
      s.battery_turned = b->name.find("plus: charging") != std::string::npos;
      const Entity *c = any(p, {"charged", "charged_total", "battery_charged", "battery_charged_total", "battery_charged_today"}, is_energy);
      const Entity *d = any(p, {"discharged", "discharged_total", "battery_discharged", "battery_discharged_total", "battery_discharged_today"}, is_energy);
      if (c && d) { s.charged = {c->id}; s.discharged = {d->id}; }
    }
    if (s.price.empty()) if (const Entity *e = any(p, {"price"}, price)) s.price = e->id;
  }
  // What single devices use: the first meter of each that counts for ever. Not where the sun or a battery is: those are counted already.
  std::map<std::string, const Entity *> meters;
  for (auto &[id, p] : all) {
    auto pack = core_.packages().find(id);
    if (any(p, {"solar_power", "solar", "battery_power"}, is_power) || (pack != core_.packages().end() && pack->second.manifest.type == "addon")) continue;
    for (auto &[key, e] : p) {
      if (!is_energy(*e) || e->device_class != "energy" || e->type != "sensor") continue;
      bool usable = key.find("energy") != std::string::npos || key.find("consum") != std::string::npos || key.find("used") != std::string::npos;
      for (const char *no : {"session", "today", "day", "month", "year", "week", "bought", "sold", "import", "export", "return", "produc", "solar", "last"}) usable &= key.find(no) == std::string::npos;
      if (!usable) continue;
      const Entity *&m = meters[id + "/" + e->device];
      if (!m || e->order < m->order) m = e;
    }
  }
  for (auto &m : meters) if (s.parts.size() < MAX_PARTS) s.parts.push_back(m.second->id);
  setup_ = std::move(s);
}

// The power that belongs to a meter: of the same device, and of the same part of it when it has several, such as switch0_energy and switch0_power.
std::string Energy::power_of(const std::string &meter) {
  const Entity *m = core_.entities().find(meter), *best = nullptr;
  if (!m) return "";
  size_t same = 0;
  for (auto &kv : core_.entities().all()) {
    const Entity &e = kv.second;
    if (e.package != m->package || e.device != m->device || e.writable || !is_power(e) || e.key == "grid_power") continue;
    size_t n = 0;
    while (n < e.key.size() && n < m->key.size() && e.key[n] == m->key[n]) n++;
    if (!best || n > same || (n == same && e.order < best->order)) { best = &e; same = n; }
  }
  return best ? best->id : "";
}

static void read_list(JsonVariantConst v, std::vector<std::string> &to, size_t most) {
  for (JsonVariantConst x : v.as<JsonArrayConst>()) if (x.is<const char *>() && to.size() < most) to.push_back(x.as<std::string>());
}
static Energy::Setup parse(JsonObjectConst j) {
  Energy::Setup s;
  const size_t n = Energy::MAX_SOURCES;
  read_list(j["made"], s.made, n); read_list(j["bought"], s.bought, n); read_list(j["sold"], s.sold, n);
  read_list(j["charged"], s.charged, n); read_list(j["discharged"], s.discharged, n); read_list(j["solar"], s.solar, n);
  read_list(j["parts"], s.parts, Energy::MAX_PARTS);
  s.grid = j["grid"] | ""; s.battery = j["battery"] | ""; s.level = j["level"] | ""; s.price = j["price"] | ""; s.sell = j["sell"] | "";
  s.grid_turned = j["grid_turned"] | false; s.battery_turned = j["battery_turned"] | false;
  s.fee = j["fee"] | 0.0;
  return s;
}
static void write(const Energy::Setup &s, JsonObject o) {
  auto list = [&](const char *key, const std::vector<std::string> &v) { JsonArray a = o[key].to<JsonArray>(); for (auto &x : v) a.add(x); };
  list("made", s.made); list("bought", s.bought); list("sold", s.sold); list("charged", s.charged); list("discharged", s.discharged);
  list("solar", s.solar); list("parts", s.parts);
  o["grid"] = s.grid; o["battery"] = s.battery; o["level"] = s.level; o["price"] = s.price; o["sell"] = s.sell;
  o["grid_turned"] = s.grid_turned; o["battery_turned"] = s.battery_turned; o["fee"] = s.fee;
}

const Energy::Setup &Energy::setup() {
  if (!read_) {
    read_ = true;
    std::string s;
    JsonDocument d;
    if (read_file(root_ + "/energy.json", s, 8192) && !deserializeJson(d, s) && d.is<JsonObject>()) { setup_ = parse(d.as<JsonObjectConst>()); chosen_ = true; }
  }
  const uint32_t t = core_.platform().millis();
  if (!chosen_ && (!found_at_ || t - found_at_ > 10000)) { find_(); found_at_ = t ? t : 1; }
  return setup_;
}

bool Energy::choose(JsonObjectConst j, std::string &err) {
  if (j.size() == 0) { forget(); return true; }
  Setup s = parse(j);
  auto meters = {&s.made, &s.bought, &s.sold, &s.charged, &s.discharged, &s.parts};
  // A value that is away just now may have been chosen before.
  auto check = [&](const std::string &id, bool (*fits)(const Entity &), const char *what) {
    const Entity *e = core_.entities().find(id);
    if (id.size() > 100 || (e && !fits(*e))) { err = id + " " + what; return false; }
    return true;
  };
  for (auto *m : meters) for (auto &id : *m) if (!check(id, is_energy, "is not a meter in kWh")) return false;
  for (auto &id : s.solar) if (!check(id, is_power, "is not a power in W")) return false;
  for (auto *id : {&s.grid, &s.battery}) if (!id->empty() && !check(*id, is_power, "is not a power in W")) return false;
  if (!(s.fee >= -1000 && s.fee <= 1000)) { err = "The fee is not right"; return false; }
  JsonDocument d;
  write(s, d.to<JsonObject>());
  std::string text;
  serializeJson(d, text);
  if (!write_file(root_ + "/energy.json", text, err)) return false;
  setup_ = std::move(s);
  chosen_ = read_ = true;
  return true;
}
void Energy::forget() {
  unlink((root_ + "/energy.json").c_str());
  setup_ = {};
  chosen_ = false;
  read_ = true;
  found_at_ = 0;
}

// ---------------------------------------------------------------- now
Energy::Now Energy::now() {
  const Setup &s = setup();
  Now n{NAN, value_of(core_, s.grid), value_of(core_, s.battery), value_of(core_, s.level), NAN};
  for (auto &id : s.solar) if (const double v = value_of(core_, id); !std::isnan(v)) n.solar = (std::isnan(n.solar) ? 0 : n.solar) + v;
  if (s.grid_turned) n.grid = -n.grid;
  if (s.battery_turned) n.battery = -n.battery;
  // What the home uses is what comes in from everywhere. When one of them is missing the sum would be wrong.
  const bool missing = (!s.solar.empty() && std::isnan(n.solar)) || std::isnan(n.grid) || (!s.battery.empty() && std::isnan(n.battery));
  if (!missing) n.home = std::max(0.0, (std::isnan(n.solar) ? 0 : n.solar) + n.grid + (std::isnan(n.battery) ? 0 : n.battery));
  return n;
}

// ---------------------------------------------------------------- hours, days and months
double Energy::total(const std::vector<float> &v) {
  double sum = NAN;
  for (float x : v) if (!std::isnan(x)) sum = (std::isnan(sum) ? 0 : sum) + x;
  return sum;
}
static int64_t midnight(int64_t now, int days, int months, bool first_of_month, bool first_of_year) {
  time_t t = (time_t) now;
  tm l;
  localtime_r(&t, &l);
  l.tm_hour = l.tm_min = l.tm_sec = 0;
  if (first_of_month) l.tm_mday = 1;
  if (first_of_year) l.tm_mon = 0;
  l.tm_mday += days;
  l.tm_mon += months;
  l.tm_isdst = -1;
  return mktime(&l);
}
std::string Energy::money() {
  const Entity *e = setup().price.empty() ? nullptr : core_.entities().find(setup().price);
  return e && e->unit.find('/') != std::string::npos ? e->unit.substr(0, e->unit.find('/')) : "";
}

bool Energy::use(const std::string &span, int back, Use &u, std::string &err) {
  const int64_t now = core_.platform().now();
  u = Use{};
  if (back < 0 || back > 400 || (span != "day" && span != "week" && span != "month" && span != "year")) { err = "The span is day, week, month or year"; return false; }
  if (now <= 0) { err = "The clock is not set yet"; return false; }
  const Setup &s = setup();
  int64_t from, to;
  if (span == "day") { from = midnight(now, -back, 0, false, false); to = midnight(now, 1 - back, 0, false, false); }
  else if (span == "week") {
    time_t t = (time_t) now; tm l; localtime_r(&t, &l);
    const int monday = -((l.tm_wday + 6) % 7) - 7 * back;
    from = midnight(now, monday, 0, false, false); to = midnight(now, monday + 7, 0, false, false);
  }
  else if (span == "month") { from = midnight(now, 0, -back, true, false); to = midnight(now, 0, 1 - back, true, false); }
  else { from = midnight(now, 0, -12 * back, true, true); to = midnight(now, 0, 12 - 12 * back, true, true); }
  u.end = to;
  for (int64_t t = from; t < to; ) {
    u.at.push_back(t);
    if (span == "day") t += 3600; else if (span == "year") t = midnight(t, 0, 1, false, false); else t = midnight(t, 1, 0, false, false);
  }
  const size_t n = u.at.size();
  auto slot = [&](int64_t t) { return (size_t) (std::upper_bound(u.at.begin(), u.at.end(), t) - u.at.begin()) - 1; };
  // Hours for a day, and for the cost as far back as there are hours; days for the rest.
  const int level = span == "day" ? 1 : 2;
  auto sum = [&](const std::vector<std::string> &ids, std::vector<float> &out) {
    out.assign(n, NAN);
    for (auto &id : ids) {
      const Entity *e = core_.entities().find(id);
      const float k = e ? in_kwh(e->unit) : 1;
      for (auto &c : core_.history.cells(id, level, from, std::min(to, now + 1))) if (!std::isnan(c.used)) { float &x = out[slot(c.at)]; x = (std::isnan(x) ? 0 : x) + c.used * k; }
    }
  };
  sum(s.made, u.made); sum(s.bought, u.bought); sum(s.sold, u.sold); sum(s.charged, u.charged); sum(s.discharged, u.discharged);
  for (auto &id : s.parts) { u.parts.emplace_back(); sum({id}, u.parts.back()); }
  u.home.assign(n, NAN);
  auto zero = [](float v) { return std::isnan(v) ? 0 : v; };
  for (size_t i = 0; i < n; i++) if (!std::isnan(u.bought[i]) || !std::isnan(u.made[i]))
    u.home[i] = std::max(0.f, zero(u.made[i]) + zero(u.bought[i]) + zero(u.discharged[i]) - zero(u.sold[i]) - zero(u.charged[i]));
  // The cost of each hour with the price of that hour. Where there are no hours any more: the whole day with its mean price.
  auto cost = [&](const std::vector<std::string> &ids, const std::string &price, double fee, std::vector<float> &out) {
    out.assign(n, NAN);
    if (price.empty() || ids.empty()) return;
    const int64_t hours_from = std::max(from, midnight(now, 1 - History::KEEP[1] / 24, 0, false, false));
    for (int l : {1, 2}) {
      const int64_t a = l == 1 ? hours_from : from, b = l == 1 ? std::min(to, now + 1) : std::min(to, hours_from);
      if (a >= b) continue;
      std::map<int64_t, float> prices;
      for (auto &c : core_.history.cells(price, l, a, b)) if (!std::isnan(c.mean)) prices[c.at] = c.mean;
      if (prices.empty()) continue;
      for (auto &id : ids) {
        const Entity *e = core_.entities().find(id);
        const double k = e ? in_kwh(e->unit) : 1;
        for (auto &c : core_.history.cells(id, l, a, b)) {
          if (std::isnan(c.used)) continue;
          // An hour without its price, as after a break: the mean of that day, or nothing.
          double p = NAN;
          if (auto x = prices.find(c.at); x != prices.end()) p = x->second;
          else {
            const int64_t day = midnight(c.at, 0, 0, false, false);
            double sum = 0; int count = 0;
            for (auto y = prices.lower_bound(day); y != prices.end() && y->first < day + 86400; ++y) { sum += y->second; count++; }
            if (count) p = sum / count;
          }
          if (std::isnan(p)) continue;
          float &x = out[slot(c.at)];
          x = zero(x) + (float) (c.used * k * (p + fee));
        }
      }
    }
  };
  cost(s.bought, s.price, s.fee, u.paid);
  cost(s.sold, s.sell.empty() ? s.price : s.sell, 0, u.earned);
  return true;
}

// ---------------------------------------------------------------- JSON
static void number(std::string &s, double v) {
  char b[24] = "null";
  if (std::isfinite(v)) snprintf(b, sizeof(b), "%.6g", v);
  s += b;
}
std::string Energy::json() {
  const Setup s = setup();
  JsonDocument d;
  write(s, d["setup"].to<JsonObject>());
  d["chosen"] = chosen_;
  d["money"] = money();
  for (auto &p : s.parts) d["powers"].add(power_of(p));     // what each of the parts uses now
  std::string out;
  serializeJson(d, out);
  const Now n = now();
  out.pop_back();
  out += ",\"now\":{";
  const std::pair<const char *, double> all[] = {{"solar", n.solar}, {"grid", n.grid}, {"battery", n.battery}, {"level", n.level}, {"home", n.home}};
  for (auto &x : all) { out += std::string(out.back() == '{' ? "\"" : ",\"") + x.first + "\":"; number(out, x.second); }
  return out + "}}";
}
bool Energy::use_json(const std::string &span, int back, std::string &out, std::string &err) {
  Use u;
  if (!use(span, back, u, err)) return false;
  out = "{\"end\":" + std::to_string(u.end) + ",\"at\":[";
  for (size_t i = 0; i < u.at.size(); i++) out += (i ? "," : "") + std::to_string(u.at[i]);
  out += "]";
  auto add = [&](const std::string &name, const std::vector<float> &v) {
    out += ",\"" + name + "\":[";
    for (size_t i = 0; i < v.size(); i++) { if (i) out += ","; number(out, v[i]); }
    out += "]";
  };
  add("made", u.made); add("bought", u.bought); add("sold", u.sold); add("charged", u.charged); add("discharged", u.discharged);
  add("home", u.home); add("paid", u.paid); add("earned", u.earned);
  std::string parts;
  for (auto &p : u.parts) { std::string keep; keep.swap(out); add("x", p); parts += (parts.empty() ? "" : ",") + out.substr(5); out.swap(keep); }
  out += ",\"parts\":[" + parts + "],\"total\":{";
  const std::pair<const char *, const std::vector<float> *> all[] = {{"made", &u.made}, {"bought", &u.bought}, {"sold", &u.sold}, {"charged", &u.charged}, {"discharged", &u.discharged}, {"home", &u.home}, {"paid", &u.paid}, {"earned", &u.earned}};
  for (auto &x : all) { out += std::string(out.back() == '{' ? "\"" : ",\"") + x.first + "\":"; number(out, total(*x.second)); }
  out += "}}";
  return true;
}

}  // namespace kopplo
