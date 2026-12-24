#include "kopplo/updates.h"
#include <ArduinoJson.h>
#include <unistd.h>
#include <algorithm>
#include <ctime>
#include "kopplo/core.h"

namespace kopplo {

void Updates::start() {
  std::string s;
  JsonDocument d;
  skipped_.clear();
  auto_ = false;
  if (!read_file(root_ + "/updates.json", s, 16384) || deserializeJson(d, s)) return;
  auto_ = d["auto"] | false;
  for (JsonPairConst kv : d["skipped"].as<JsonObjectConst>()) skipped_[kv.key().c_str()] = kv.value() | "";
}
bool Updates::save_(std::string &err) {
  JsonDocument d;
  d["auto"] = auto_;
  d["skipped"].to<JsonObject>();
  for (auto &x : skipped_) if (core_.packages().count(x.first) || x.first == Firmware::ID) d["skipped"][x.first] = x.second;
  std::string s;
  serializeJson(d, s);
  return write_file(root_ + "/updates.json", s, err);
}
void Updates::clear() {
  skipped_.clear();
  errors_.clear();
  auto_ = false;
  unlink((root_ + "/updates.json").c_str());
}

const std::vector<Updates::Update> &Updates::list() {
  core_.firmware.look();
  // Every six hours in any case, which also asks the internet.
  std::string seen = core_.language() + std::to_string(core_.catalog.edition()) + "/" + std::to_string(core_.platform().micros() / 21600000000ULL);
  seen += " " + core_.firmware.found();
  for (auto &kv : core_.packages()) seen += " " + kv.first + kv.second.manifest.version;
  for (auto &s : skipped_) seen += " " + s.first + s.second;
  if (seen == seen_) return list_;
  seen_ = seen;
  std::vector<Update> &out = list_;
  int before = count_;
  out.clear();
  count_ = 0;
  if (core_.firmware.newer()) {
    auto s = skipped_.find(Firmware::ID);
    out.push_back({Firmware::ID, "Kopplo OS", core_.firmware.version, core_.firmware.found(), {}, s != skipped_.end() && s->second == core_.firmware.found()});
    count_ += !out.back().skipped;
  }
  auto &all = core_.catalog.all();
  for (auto &kv : core_.packages()) {
    const Manifest &m = kv.second.manifest;
    auto e = m.type == "script" ? all.end() : all.find(base_of(kv.first));
    if (e == all.end() || e->second.api > CORE_API || compare_versions(e->second.version, m.version) <= 0) continue;
    auto s = skipped_.find(kv.first);
    Update u{kv.first, core_.translate(kv.first, m.name), m.version, e->second.version, more_than(e->second.permissions, m.permissions), s != skipped_.end() && s->second == e->second.version};
    count_ += !u.skipped;
    out.push_back(std::move(u));
  }
  core_.catalog.forget();
  if (count_ != before) core_.touch();
  return out;
}

bool Updates::skip(const std::string &id, bool on, std::string &err) {
  for (const Update &u : list()) if (u.id == id) {     // it is not used after this
    if (on) skipped_[id] = u.version; else skipped_.erase(id);
    list();
    core_.touch();
    return save_(err);
  }
  err = "Not found";
  return false;
}
void Updates::went_back(const std::string &id, const std::string &from) {
  std::string err;
  skipped_[id] = from;
  save_(err);
  list();
  core_.touch();
}
bool Updates::set_auto(bool on, std::string &err) {
  auto_ = on;
  core_.touch();
  return save_(err);
}

bool Updates::begin_(std::vector<std::string> ids, bool agreed, bool alone, std::string &err) {
  if (busy()) { err = "Updates are being installed already"; return false; }
  auto hub = std::find(ids.begin(), ids.end(), Firmware::ID);
  const bool hub_too = hub != ids.end();
  if (hub_too && !core_.firmware.newer()) { err = "Not found"; return false; }
  if (hub_too) ids.erase(hub);
  for (auto &id : ids) if (!core_.packages().count(id)) { err = "Not installed"; return false; }
  hub_too_ = hub_too;
  todo_ = std::move(ids);
  std::reverse(todo_.begin(), todo_.end());
  agreed_ = agreed;
  by_itself_ = alone;
  errors_.clear();
  core_.touch();
  next_();
  return true;
}

// One after the other. Between them the hub goes on with its other work.
void Updates::next_() {
  if (todo_.empty()) {
    now_.clear();
    list();
    core_.catalog.forget();
    core_.touch();
    std::string err;
    if (hub_too_ && !core_.firmware.install(err)) errors_[Firmware::ID] = err;
    hub_too_ = false;
    return;
  }
  now_ = todo_.back();
  todo_.pop_back();
  std::string id = now_;
  bool agreed = agreed_, alone = by_itself_;
  core_.catalog.file(base_of(id), [this, id, agreed, alone](std::string file, std::string err) {
    Package p;
    auto have = core_.packages().find(id);
    if (err.empty() && have == core_.packages().end()) err = "Not installed";
    // What counts is what is in the file itself, not what the list said about it.
    if (err.empty() && core_.inspect(file, p, err)) {
      if (p.manifest.id != base_of(id)) err = "Not found";
      else if (!agreed && !more_than(p.manifest.permissions, have->second.manifest.permissions).empty()) err = "It wants to be allowed more than before";
      else if ((alone || have->second.is_signed) && !p.is_signed) err = "It is not signed by Kopplo";
      else core_.install(file, true, err, id);
    }
    if (!err.empty()) { errors_[id] = err; core_.log('W', id, "not updated: " + err); }
    core_.touch();
    core_.post([this] { next_(); });
  });
}

bool Updates::busy() const { return !now_.empty() || !todo_.empty() || core_.firmware.busy(); }
std::string Updates::error(const std::string &id) const {
  if (id == Firmware::ID && !core_.firmware.error().empty()) return core_.firmware.error();
  auto e = errors_.find(id);
  return e == errors_.end() ? "" : e->second;
}
bool Updates::busy(const std::string &id) const { return id == Firmware::ID ? hub_too_ || core_.firmware.busy() : now_ == id || std::find(todo_.begin(), todo_.end(), id) != todo_.end(); }

uint32_t Updates::loop() {
  uint32_t now = core_.platform().millis();
  if (minute_ && now - minute_ < 60000) return 60000 - (now - minute_);
  bool first = !minute_;
  minute_ = now | 1;
  if (first) return 60000;                             // not while the hub is starting
  core_.firmware.look();
  if (core_.packages().empty() && !core_.firmware.newer()) return 60000;
  list();
  time_t t = (time_t) core_.platform().now();
  tm l;
  if (!auto_ || t <= 0 || core_.safe_mode() || !localtime_r(&t, &l) || l.tm_hour != NIGHT || l.tm_yday == night_) return 60000;
  night_ = l.tm_yday;
  if (busy()) return 60000;
  std::vector<std::string> ids;
  for (const Update &u : list()) if (!u.skipped && u.more.empty() && u.id != Firmware::ID) ids.push_back(u.id);
  std::string err;
  if (!ids.empty()) begin_(std::move(ids), false, true, err);
  return 60000;
}

std::string Updates::json() {
  JsonDocument d;
  JsonArray a = d["updates"].to<JsonArray>();
  for (const Update &u : list()) {
    JsonObject o = a.add<JsonObject>();
    o["id"] = u.id;
    o["name"] = u.name;
    o["have"] = u.have;
    o["version"] = u.version;
    for (auto &x : u.more) o["more"].add(x);
    if (u.skipped) o["skipped"] = true;
    if (std::string e = error(u.id); !e.empty()) o["error"] = e;
    if (busy(u.id)) o["busy"] = true;
    if (u.id == Firmware::ID && core_.firmware.busy()) o["percent"] = core_.firmware.percent();
  }
  d["busy"] = busy();
  d["auto"] = auto_;
  std::string s;
  serializeJson(d, s);
  return s;
}

}  // namespace kopplo
