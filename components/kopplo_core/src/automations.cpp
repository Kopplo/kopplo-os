#include "kopplo/automations.h"
#include <unistd.h>
#include <algorithm>
#include <cmath>
#include <ctime>
#include "kopplo/core.h"

namespace kopplo {

static Value from(JsonVariantConst v) {
  if (v.is<bool>()) return Value::boolean(v.as<bool>());
  if (v.is<double>()) return Value::number(json_number(v.as<double>()));
  if (v.is<const char *>()) return Value::string(v.as<const char *>());
  return Value();
}
static void put(JsonVariant o, const Value &v) {
  if (v.type == ValueType::Bool) o.set(v.num != 0);
  else if (v.type == ValueType::Number) o.set(v.num);
  else o.set(v.text);
}
static bool local(int64_t now, tm &t) {
  time_t x = (time_t) now;
  return now > 0 && localtime_r(&x, &t);
}
static int weekday(const tm &t) { return (t.tm_wday + 6) % 7; }      // 0 is Monday

// ---------------------------------------------------------------- reading and writing
bool Automations::parse_(JsonObjectConst j, Automation &a, std::string &err) const {
  a.name = j["name"] | "";
  a.on = j["on"] | true;
  a.replaces = j["replaces"] | "";
  if (a.name.empty() || a.name.size() > 80) { err = "Give it a name"; return false; }
  auto rules = [&](JsonVariantConst list, std::vector<Rule> &out, bool trigger) {
    if (list.size() > 10) { err = "At most 10 of each kind"; return false; }
    for (JsonObjectConst x : list.as<JsonArrayConst>()) {
      Rule r;
      r.type = x["type"] | "";
      r.op = x["op"] | "";
      if (r.type == "value") {
        r.entity = x["entity"] | "";
        r.value = from(x["value"]);
        r.for_s = trigger ? x["for"] | 0u : 0;
        bool number = r.op == "above" || r.op == "below";
        if (r.entity.empty() || r.entity.size() > 70) { err = "Choose a value"; return false; }
        if (!number && r.op != "is" && r.op != "not") { err = "Unknown comparison"; return false; }
        if (!r.value.available() || r.value.text.size() > 200 || (number && r.value.type != ValueType::Number)) { err = "Fill in what to compare with"; return false; }
        if (r.for_s > 86400) { err = "At most 24 hours"; return false; }
      } else if (r.type == "time") {
        r.at = x["at"] | -1;
        r.to = trigger ? 0 : x["to"] | -1;
        r.days = x["days"] | 0x7F;
        if (r.at < 0 || r.at > 1439 || r.to < 0 || r.to > 1439) { err = "Choose a time"; return false; }
        if (!r.days || r.days > 0x7F) { err = "Choose at least one day"; return false; }
      } else if (r.type == "sun") {
        r.offset = x["offset"] | 0;
        if (trigger ? r.op != "rise" && r.op != "set" : r.op != "up" && r.op != "down") { err = "Choose sunrise or sunset"; return false; }
        if (r.offset < -720 || r.offset > 720) { err = "At most 12 hours from the sun"; return false; }
      } else { err = "Unknown kind of rule"; return false; }
      out.push_back(std::move(r));
    }
    return true;
  };
  auto actions = [&](JsonVariantConst list, std::vector<Action> &out) {
    if (list.size() > 20) { err = "At most 20 steps"; return false; }
    for (JsonObjectConst x : list.as<JsonArrayConst>()) {
      Action s;
      s.type = x["type"] | "";
      if (s.type == "set") {
        s.entity = x["entity"] | "";
        s.value = from(x["value"]);
        if (s.entity.empty() || !s.value.available() || s.value.text.size() > 200) { err = "Choose what to change, and to what"; return false; }
      } else if (s.type == "wait") {
        s.seconds = x["seconds"] | 0u;
        if (s.seconds < 1 || s.seconds > 86400) { err = "A pause is 1 second to 24 hours"; return false; }
      } else { err = "Unknown kind of step"; return false; }
      out.push_back(std::move(s));
    }
    return true;
  };
  if (!rules(j["when"], a.when, true) || !rules(j["if"], a.only_if, false) || !actions(j["then"], a.then) || !actions(j["after"], a.after)) return false;
  if (a.when.empty()) { err = "Choose when it should happen"; return false; }
  if (a.then.empty()) { err = "Choose what it should do"; return false; }
  if (!a.after.empty() && std::none_of(a.when.begin(), a.when.end(), [](const Rule &r) { return r.type == "value"; })) { err = "\"Afterwards\" needs a value under \"When\""; return false; }
  a.seen.resize(a.when.size());
  return true;
}

void Automations::write_(const Automation &a, JsonObject o) const {
  o["name"] = a.name;
  o["on"] = a.on;
  if (!a.by.empty()) o["by"] = a.by;
  if (!a.replaces.empty()) o["replaces"] = a.replaces;
  auto rules = [](const std::vector<Rule> &list, JsonArray out, bool trigger) {
    for (auto &r : list) {
      JsonObject x = out.add<JsonObject>();
      x["type"] = r.type;
      if (!r.op.empty()) x["op"] = r.op;
      if (r.type == "value") { x["entity"] = r.entity; put(x["value"].to<JsonVariant>(), r.value); if (r.for_s) x["for"] = r.for_s; }
      if (r.type == "time") { x["at"] = r.at; if (!trigger) x["to"] = r.to; if (r.days != 0x7F) x["days"] = r.days; }
      if (r.type == "sun" && r.offset) x["offset"] = r.offset;
    }
  };
  auto actions = [](const std::vector<Action> &list, JsonArray out) {
    for (auto &s : list) {
      JsonObject x = out.add<JsonObject>();
      x["type"] = s.type;
      if (s.type == "set") { x["entity"] = s.entity; put(x["value"].to<JsonVariant>(), s.value); } else x["seconds"] = s.seconds;
    }
  };
  rules(a.when, o["when"].to<JsonArray>(), true);
  rules(a.only_if, o["if"].to<JsonArray>(), false);
  actions(a.then, o["then"].to<JsonArray>());
  actions(a.after, o["after"].to<JsonArray>());
}

bool Automations::store_(std::string &err) {
  JsonDocument d;
  d.to<JsonObject>();
  for (auto &kv : items_) write_(kv.second, d[kv.first].to<JsonObject>());
  std::string s;
  serializeJson(d, s);
  return write_file(root_ + "/automations.json", s, err);
}
// Which ones still owe their "afterwards", so a power cut does not leave something on for ever.
void Automations::store_active_() {
  std::string s, err;
  for (auto &kv : items_) if (kv.second.active) s += kv.first + "\n";
  write_file(root_ + "/automations.on", s, err);
}

void Automations::start() {
  std::string s, on;
  JsonDocument d;
  items_.clear();
  unsure_.clear();
  if (!read_file(root_ + "/automations.json", s, 262144) || deserializeJson(d, s)) return;
  read_file(root_ + "/automations.on", on, 4096);
  for (JsonPairConst kv : d.as<JsonObjectConst>()) {
    Automation a;
    std::string err;
    a.id = kv.key().c_str();
    if (!parse_(kv.value(), a, err)) { core_.log('E', "automations", a.id + ": " + err); continue; }
    a.by = kv.value()["by"] | "";
    a.active = ("\n" + on).find("\n" + a.id + "\n") != std::string::npos;
    std::string id = a.id;
    items_[id] = std::move(a);
  }
  for (auto &kv : items_) for (auto &r : kv.second.when) if (r.type == "value") changed_.push_back(r.entity);
}

bool Automations::save(std::string &id, JsonObjectConst j, const std::string &by, std::string &err) {
  Automation a;
  if (!parse_(j, a, err)) return false;
  auto it = items_.find(id);
  if (id.empty()) {
    if (items_.size() >= MAX) { err = "There are too many automations"; return false; }
    uint32_t n;
    char b[12];
    do { core_.platform().random(&n, sizeof(n)); snprintf(b, sizeof(b), "a%08x", (unsigned) n); } while (items_.count(b));
    id = b;
  } else if (it == items_.end()) { err = "No such automation"; return false; }
  a.id = id;
  a.by = by;
  // A change in the middle of what it does: do not leave the devices as they are.
  if (it != items_.end() && it->second.active) {
    if (!a.after.empty()) a.active = true;
    else for (auto &s : it->second.after) { std::string e; if (s.type == "set") core_.set_value(s.entity, s.value, a.name, e); }
  }
  if (it != items_.end() && a.replaces.empty()) a.replaces = it->second.replaces;
  a.last_run = it == items_.end() ? 0 : it->second.last_run;
  if (!a.on && a.active) {
    for (auto &s : a.after) { std::string e; if (s.type == "set") core_.set_value(s.entity, s.value, a.name, e); }
    a.active = false;
  }
  std::string before = a.on ? a.replaces : "";
  if (a.on) a.replaces.clear();
  items_[id] = std::move(a);
  if (!before.empty() && before != id && items_.count(before)) { std::string e; remove(before, e); }   // the better one takes its place
  store_active_();
  for (auto &r : items_[id].when) if (r.type == "value") changed_.push_back(r.entity);
  core_.touch();
  return store_(err);
}

bool Automations::turn(const std::string &id, bool on, std::string &err) {
  auto it = items_.find(id);
  if (it == items_.end()) { err = "No such automation"; return false; }
  JsonDocument d;
  write_(it->second, d.to<JsonObject>());
  d["on"] = on;
  std::string same = id, by = on ? "" : it->second.by;
  return save(same, d.as<JsonObjectConst>(), by, err);
}

bool Automations::remove(const std::string &id, std::string &err) {
  auto it = items_.find(id);
  if (it == items_.end()) { err = "No such automation"; return false; }
  if (it->second.active) for (auto &s : it->second.after) { std::string e; if (s.type == "set") core_.set_value(s.entity, s.value, it->second.name, e); }
  items_.erase(it);
  store_active_();
  core_.touch();
  return store_(err);
}
void Automations::clear() {
  items_.clear();
  for (const char *f : {"/automations.json", "/automations.on"}) unlink((root_ + f).c_str());
}

bool Automations::run(const std::string &id, std::string &err) {
  auto it = items_.find(id);
  if (it == items_.end()) { err = "No such automation"; return false; }
  begin_(it->second, it->second.then);
  return true;
}

std::set<std::string> Automations::others(const Automation &a) const {
  std::set<std::string> all;
  for (auto *steps : {&a.then, &a.after}) for (const Action &s : *steps) if (s.type == "set") {
    auto who = core_.controllers(s.entity, a.id);
    all.insert(who.begin(), who.end());
  }
  if (auto old = items_.find(a.replaces); old != items_.end()) all.erase(old->second.name);
  return all;
}

std::string Automations::json() const {
  JsonDocument d;
  JsonArray list = d.to<JsonArray>();
  for (auto &kv : items_) {
    const Automation &a = kv.second;
    JsonObject o = list.add<JsonObject>();
    o["id"] = a.id;
    write_(a, o);
    o["busy"] = a.running != nullptr;
    o["active"] = a.active;
    o["last_run"] = a.last_run;
    o["result"] = a.result;
    for (auto &x : others(a)) o["also"].add(x);
    if (auto *c = core_.clash(a.name)) { o["clash"]["with"] = c->a == a.name ? c->b : c->a; o["clash"]["entity"] = c->entity; }
  }
  std::string s;
  serializeJson(d, s);
  return s;
}

// ---------------------------------------------------------------- what is so
// Sunrise or sunset today at the owner's place, to within a few minutes (NOAA's short formula).
int Automations::sun_(bool rise) const {
  tm t;
  int64_t now = core_.platform().now();
  if (!placed_ || !local(now, t)) return -1;
  const double rad = M_PI / 180, g = 2 * M_PI / 365 * (t.tm_yday + (rise ? 0.25 : 0.75));
  const double eq = 229.18 * (0.000075 + 0.001868 * cos(g) - 0.032077 * sin(g) - 0.014615 * cos(2 * g) - 0.040849 * sin(2 * g));
  const double de = 0.006918 - 0.399912 * cos(g) + 0.070257 * sin(g) - 0.006758 * cos(2 * g) + 0.000907 * sin(2 * g) - 0.002697 * cos(3 * g) + 0.00148 * sin(3 * g);
  const double c = cos(90.833 * rad) / (cos(latitude_ * rad) * cos(de)) - tan(latitude_ * rad) * tan(de);
  if (!(c > -1 && c < 1)) return -1;                   // midnight sun, or no sun at all
  double utc = 720 - 4 * (longitude_ + (rise ? 1 : -1) * acos(c) / rad) - eq;
  // How far local time is from UTC today, without asking for more than localtime.
  time_t x = (time_t) now;
  tm u;
  gmtime_r(&x, &u);
  int off = (t.tm_hour - u.tm_hour) * 60 + t.tm_min - u.tm_min;
  if (off > 840) off -= 1440;
  if (off < -720) off += 1440;
  return (((int) std::lround(utc) + off) % 1440 + 1440) % 1440;
}

bool Automations::holds_(const Rule &r, bool &known) const {
  known = true;
  if (r.type == "value") {
    const Entity *e = core_.entities().find(r.entity);
    if (!e || !e->value.available()) { known = false; return false; }
    const Value &v = e->value;
    if (r.op == "above") return v.type == ValueType::Number && v.num > r.value.num;
    if (r.op == "below") return v.type == ValueType::Number && v.num < r.value.num;
    return (v == r.value) == (r.op == "is");
  }
  tm t;
  if (!local(core_.platform().now(), t)) { known = false; return false; }
  int now = t.tm_hour * 60 + t.tm_min;
  if (r.type == "time") {
    if (r.at <= r.to) return (r.days >> weekday(t) & 1) && now >= r.at && now < r.to;
    // Over midnight: after midnight it still belongs to the day it began.
    return now >= r.at ? r.days >> weekday(t) & 1 : now < r.to && (r.days >> (weekday(t) + 6) % 7 & 1);
  }
  int rise = sun_(true), set = sun_(false);
  if (rise < 0 || set < 0) { known = false; return false; }
  rise += r.offset;
  set += r.offset;
  bool up = rise < set ? now >= rise && now < set : now >= rise || now < set;
  return up == (r.op == "up");
}
bool Automations::conditions_(const Automation &a) const {
  bool known;
  return std::all_of(a.only_if.begin(), a.only_if.end(), [&](const Rule &r) { return holds_(r, known); });
}

// ---------------------------------------------------------------- doing it
void Automations::on_change(const Entity &e) {
  if (auto u = unsure_.find(e.id); u != unsure_.end()) {
    if (e.value == u->second.value) { u->second.shown = true; u->second.gone = false; }
    else if (!e.value.available()) u->second.gone = !u->second.shown;
    else if (u->second.gone) { u->second.gone = false; again_.push_back(e.id); }
  }
  if (std::find(changed_.begin(), changed_.end(), e.id) != changed_.end()) return;
  for (auto &kv : items_)
    for (auto &r : kv.second.when)
      if (r.type == "value" && r.entity == e.id) { changed_.push_back(e.id); return; }
}

void Automations::set_by(const std::string &entity, const std::string &who) {
  if (auto u = unsure_.find(entity); u != unsure_.end() && u->second.by != who) unsure_.erase(u);
}

void Automations::failed(const std::string &entity) {
  auto u = unsure_.find(entity);
  if (u == unsure_.end() || u->second.tries >= TRIES) return;
  u->second.shown = false;
  u->second.at = std::max<uint32_t>(1, core_.platform().millis() + std::min(10, 2 << std::min(4, u->second.tries++)) * 60000);
}

void Automations::tell_again_() {
  std::vector<std::string> list;
  list.swap(again_);
  for (auto &id : list) {
    auto u = unsure_.find(id);
    if (u == unsure_.end()) continue;
    u->second.at = 0;
    const Unsure x = u->second;
    // Only if it is still what the automation wants.
    bool wanted = false;
    for (auto &kv : items_) if (kv.second.name == x.by && kv.second.on)
      for (auto &s : kv.second.active ? kv.second.then : kv.second.after) wanted |= s.type == "set" && s.entity == id && s.value == x.value;
    std::string err;
    if (!wanted) { unsure_.erase(u); continue; }
    core_.log('I', x.by, id + " did not get the change, so it is told again");
    if (!core_.set_value(id, x.value, x.by, err)) unsure_.erase(id);
  }
}

// Has the value trigger just come true, or stopped being so?
void Automations::look_(Automation &a, size_t i) {
  Automation::Seen &s = a.seen[i];
  bool known, now = holds_(a.when[i], known);
  if (!known) return;                                  // a sensor that is gone for a while says nothing
  bool first = !s.known;
  s.known = true;
  if (now && !s.holds) {
    s.since = core_.platform().millis();
    // It was so already when the hub started: not a change. Unless it has an "afterwards": then it
    // describes a state, and the devices should be in it.
    s.fired = first && (a.after.empty() || a.active);
  }
  s.holds = now;
  if (now || !a.active) return;
  for (size_t k = 0; k < a.when.size(); k++) if (a.seen[k].holds) return;
  a.active = false;
  store_active_();
  begin_(a, a.after);
}

void Automations::fire_(Automation &a) {
  if (!conditions_(a)) { a.result = "The conditions were not met"; a.last_run = core_.platform().now(); core_.touch(); return; }
  if (a.running == &a.then) return;                    // still at it
  uint32_t now = core_.platform().millis();
  if (now - a.window > 60000 || !a.runs) { a.window = now; a.runs = 0; }
  if (++a.runs > RUNS_PER_MINUTE) {
    std::string err;
    a.on = false;
    a.running = nullptr;
    a.result = "It ran again and again, so it was turned off";
    core_.log('W', a.name, a.result);
    core_.touch();
    store_(err);
    return;
  }
  if (!a.after.empty() && !a.active) { a.active = true; store_active_(); }
  begin_(a, a.then);
}

void Automations::begin_(Automation &a, const std::vector<Action> &what) {
  a.running = &what;
  a.step = 0;
  a.resume_at = core_.platform().millis();
  a.last_run = core_.platform().now();
  a.result.clear();
  core_.log('I', a.name, &what == &a.after ? "afterwards" : "started");
  go_on_(a);
}

void Automations::go_on_(Automation &a) {
  while (a.running && a.step < a.running->size()) {
    const Action &s = (*a.running)[a.step++];
    if (s.type == "wait") {
      a.resume_at = core_.platform().millis() + s.seconds * 1000;
      core_.touch();
      return;
    }
    std::string err;
    if (!core_.set_value(s.entity, s.value, a.name, err)) {
      a.result = s.entity + ": " + err;                // the other steps still get their turn
      core_.log('W', a.name, a.result);
    } else if (!a.after.empty()) {
      const Entity *e = core_.entities().find(s.entity);
      if (e && unsure_.size() < 100) unsure_[s.entity] = {s.value, a.name, !e->value.available(), false, 0, 0};
    }
  }
  a.running = nullptr;
  if (a.result.empty()) a.result = "Done";
  core_.touch();
}

void Automations::minute_() {
  tm t;
  if (!local(core_.platform().now(), t)) return;
  int now = t.tm_hour * 60 + t.tm_min;
  int sun[2] = {-2, -2};
  for (auto &kv : items_) {
    Automation &a = kv.second;
    if (!a.on) continue;
    for (auto &r : a.when) {
      bool due = r.type == "time" && r.at == now && (r.days >> weekday(t) & 1);
      if (r.type == "sun") {
        int &m = sun[r.op == "set"];
        if (m == -2) m = sun_(r.op == "rise");
        due = m >= 0 && (m + r.offset + 1440) % 1440 == now;
      }
      if (due) { fire_(a); break; }
    }
  }
}

uint32_t Automations::loop() {
  if (items_.empty()) { changed_.clear(); return 60000; }
  uint32_t now = core_.platform().millis(), next = 60000;
  for (auto &u : unsure_) if (u.second.at) {
    const int32_t left = (int32_t) (u.second.at - now);
    if (left <= 0) again_.push_back(u.first); else next = std::min<uint32_t>(next, left);
  }
  if (!again_.empty()) tell_again_();
  std::vector<std::string> changed;
  changed.swap(changed_);
  bool clock = false;
  // First everyone gets to see what changed, then they act: an action changes values for the others.
  if (!changed.empty())
    for (auto &kv : items_)
      for (size_t i = 0; kv.second.on && i < kv.second.when.size(); i++) {
        const Rule &r = kv.second.when[i];
        if (r.type == "value" && std::find(changed.begin(), changed.end(), r.entity) != changed.end()) look_(kv.second, i);
      }
  for (auto &kv : items_) {
    Automation &a = kv.second;
    if (a.running) {
      int32_t left = (int32_t) (a.resume_at - now);
      if (left <= 0) go_on_(a);
      if (a.running) next = std::min<uint32_t>(next, std::max<int32_t>(1, (int32_t) (a.resume_at - now)));
    }
    if (!a.on) continue;
    for (size_t i = 0; i < a.when.size() && a.on; i++) {
      const Rule &r = a.when[i];
      if (r.type != "value") { clock = true; continue; }
      Automation::Seen &s = a.seen[i];
      if (!s.holds || s.fired) continue;
      uint32_t held = now - s.since;
      if (s.since == now || held >= r.for_s * 1000) {
        if (r.for_s && s.since == now) { next = std::min(next, r.for_s * 1000); continue; }
        bool known;
        holds_(r, known);
        if (!known) { s.holds = false; continue; }     // the sensor is gone: when it is back, the time begins again
        s.fired = true;
        fire_(a);
      } else {
        next = std::min(next, r.for_s * 1000 - held);
      }
    }
  }
  if (clock) {
    int64_t t = core_.platform().now();
    if (t > 0) {
      if (t / 60 != last_minute_) { last_minute_ = t / 60; minute_(); }
      next = std::min<uint32_t>(next, (uint32_t) (60 - t % 60) * 1000);
    } else {
      next = std::min<uint32_t>(next, 5000);
    }
  }
  return next;
}

}  // namespace kopplo
