#include "kopplo/core.h"
#include <ArduinoJson.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>

namespace kopplo {

const char *to_string(PackageState s) {
  switch (s) {
    case PackageState::Off: return "off";
    case PackageState::NeedsSetup: return "needs_setup";
    case PackageState::Running: return "running";
    default: return "error";
  }
}

// ---------------------------------------------------------------- files
static bool exists(const std::string &p) { struct stat st; return stat(p.c_str(), &st) == 0; }
bool read_file(const std::string &p, std::string &out, size_t max) {
  FILE *f = fopen(p.c_str(), "rb");
  if (!f) return false;
  out.clear();
  char b[1024];
  size_t n;
  while ((n = fread(b, 1, sizeof(b), f)) > 0 && out.size() <= max) out.append(b, n);
  bool ok = !ferror(f) && out.size() <= max;
  fclose(f);
  return ok;
}
bool write_file(const std::string &p, const std::string &data, std::string &err) {
  std::string tmp = p + ".tmp";
  FILE *f = fopen(tmp.c_str(), "wb");
  bool ok = f && fwrite(data.data(), 1, data.size(), f) == data.size() && fflush(f) == 0 && fsync(fileno(f)) == 0;
  if (f && fclose(f) != 0) ok = false;
  if (ok) ok = rename(tmp.c_str(), p.c_str()) == 0;
  if (!ok) { unlink(tmp.c_str()); err = "could not save (storage full?)"; }
  return ok;
}

void remove_files(const std::string &dir) {
  std::vector<std::string> all;
  if (DIR *d = opendir(dir.c_str())) {
    while (dirent *e = readdir(d)) if (strcmp(e->d_name, ".") != 0 && strcmp(e->d_name, "..") != 0) all.push_back(dir + "/" + e->d_name);
    closedir(d);
  }
  for (auto &p : all) {
    struct stat st;
    if (stat(p.c_str(), &st) != 0) continue;
    if (S_ISDIR(st.st_mode)) remove_files(p); else unlink(p.c_str());
  }
}

static Value json_value(JsonVariantConst v) {
  if (v.is<bool>()) return Value::boolean(v.as<bool>());
  if (v.is<double>()) return Value::number(json_number(v.as<double>()));
  if (v.is<const char *>()) return Value::string(v.as<const char *>());
  return Value();
}
static void put_value(JsonVariant out, const Value &v) {
  switch (v.type) {
    case ValueType::Number: out.set(v.num); break;
    case ValueType::Bool: out.set(v.num != 0); break;
    case ValueType::Text: out.set(v.text); break;
    default: out.set(nullptr);
  }
}

// ---------------------------------------------------------------- start and loop
Core::~Core() { for (auto &p : packages_) stop_package_(p.second); }

static bool read_home(HomeCards &to, const std::string &json) {
  JsonDocument d;
  if (deserializeJson(d, json) || !d["order"].is<JsonArray>() || !d["hidden"].is<JsonArray>()) return false;
  auto card = [](JsonVariantConst v) { std::string s = v | ""; return s.size() > 160 || s.find_first_of("/@") == std::string::npos ? std::string() : s; };
  for (JsonVariantConst v : d["order"].as<JsonArrayConst>()) if (std::string s = card(v); s.empty() || to.order.size() >= 300) return false; else to.order.push_back(s);
  for (JsonVariantConst v : d["hidden"].as<JsonArrayConst>()) if (std::string s = card(v); s.empty() || to.hidden.size() >= 300) return false; else to.hidden.insert(s);
  return true;
}
bool Core::start(std::string &err) {
  for (const char *d : {"", "/pkg", "/set"}) mkdir((root_ + d).c_str(), 0755);
  started_ = platform_.millis();
  entities_.on_change([this](const Entity &e) { changed_(e); });

  std::string s;
  int boots = read_file(root_ + "/boot", s, 16) ? atoi(s.c_str()) : 0;
  safe_mode_ = boots >= CRASHES_BEFORE_SAFE_MODE;
  journal.load();
  const std::string why = platform_.start_reason();
  if (!why.empty()) { platform_.log('W', "hub", why); journal.add('W', "hub", why); }
  if (!write_file(root_ + "/boot", std::to_string(boots + 1), err)) return false;
  if (safe_mode_) log('W', "core", "safe mode: packages are not started");

  if (read_file(root_ + "/state.json", s, 8192)) {
    JsonDocument doc;
    if (!deserializeJson(doc, s)) for (JsonVariantConst v : doc["off"].as<JsonArrayConst>()) if (v.is<const char *>()) disabled_[v.as<const char *>()] = true;
  }

  if (read_file(root_ + "/home.json", s, 65536) && !read_home(home_cards_, s)) home_cards_ = {};

  std::vector<std::string> ids;
  if (DIR *d = opendir((root_ + "/pkg").c_str())) {
    while (dirent *e = readdir(d)) {
      std::string n = e->d_name;
      size_t dot = n.find('.');
      if (dot == std::string::npos || !valid_id(base_of(n.substr(0, dot)))) continue;
      std::string id = n.substr(0, dot), ext = n.substr(dot);
      if (ext == ".new" || (ext.size() > 4 && ext.compare(ext.size() - 4, 4, ".tmp") == 0)) { unlink(path_("pkg", n).c_str()); continue; }
      if (ext == ".kpkg" || ext == ".prev") ids.push_back(id);
    }
    closedir(d);
  }
  std::sort(ids.begin(), ids.end());
  ids.erase(std::unique(ids.begin(), ids.end()), ids.end());
  for (auto &id : ids) {
    // The power went between the two renames of an update: the previous version is still there.
    if (!exists(path_("pkg", id + ".kpkg"))) rename(path_("pkg", id + ".prev").c_str(), path_("pkg", id + ".kpkg").c_str());
    std::string e;
    if (!load_package_(id, e)) log('E', id, "could not be loaded: " + e);
  }
  for (auto &id : ids) start_package_(id);
  updates.start();
  if (!safe_mode_) automations.start();
  return true;
}

void Core::before_restart() {
  std::string err;
  write_file(root_ + "/boot", "0", err);
  journal.save();
  platform_.hang_up();
}

void Core::post(std::function<void()> fn) {
  { std::lock_guard<std::mutex> l(mu_); queue_.push_back(std::move(fn)); }
  if (wake_) wake_();
}

uint32_t Core::loop() {
  std::vector<std::function<void()>> todo;
  { std::lock_guard<std::mutex> l(mu_); todo.swap(queue_); }
  for (auto &f : todo) f();

  uint32_t now = platform_.millis();
  if (!healthy_ && now - started_ > HEALTHY_AFTER_MS) {
    healthy_ = true;
    std::string err;
    write_file(root_ + "/boot", "0", err);
  }
  uint32_t next = healthy_ ? 60000 : 5000;
  std::vector<std::string> restart;
  for (auto &kv : packages_) {
    Installed &p = kv.second;
    if (p.script) {
      p.script->run_due();
      if (p.script->dead()) { fail_(p, p.script->error()); continue; }
      next = std::min(next, p.script->next_due_ms());
    } else if (p.state == PackageState::Error && p.retry_at) {
      int32_t left = (int32_t) (p.retry_at - now);
      if (left <= 0) restart.push_back(kv.first); else next = std::min<uint32_t>(next, left);
    }
  }
  for (auto &id : restart) { start_package_(id); next = 0; }
  next = std::min(next, automations.loop());
  next = std::min(next, hear_());
  next = std::min(next, history.loop());
  next = std::min(next, updates.loop());
  measure_();
  next = std::min(next, journal.work());
  std::lock_guard<std::mutex> l(mu_);
  return queue_.empty() ? next : 0;
}

// Bluetooth: the radio listens only while a package wants it.
uint32_t Core::hear_() {
  if (listen_) {
    listen_ = false;
    deaf_told_ = false;
    std::set<uint16_t> services, companies;
    for (auto &kv : packages_) if (auto *s = kv.second.script.get()) {
      services.insert(s->services().begin(), s->services().end());
      companies.insert(s->companies().begin(), s->companies().end());
    }
    hears_ = !services.empty() || !companies.empty();
    ble.want(std::move(services), std::move(companies));
  }
  if (!hears_ && ble.state() == Ble::State::Off) return 60000;
  ble.work();
  if (hears_ && ble.state() == Ble::State::Silent && !deaf_told_) {
    deaf_told_ = true;
    for (auto &kv : packages_) if (kv.second.script) kv.second.script->on_ble(nullptr);
  }
  return ble.state() == Ble::State::Listening ? 10000 : 1000;
}

Script *Core::script(const std::string &id, uint32_t generation) {
  auto it = packages_.find(id);
  if (it == packages_.end() || !it->second.script || it->second.script->generation() != generation || it->second.script->dead()) return nullptr;
  return it->second.script.get();
}

// ---------------------------------------------------------------- one package
static bool read_looks(std::map<std::string, Look> &to, const std::string &json) {
  JsonDocument d;
  if (deserializeJson(d, json) || !d.is<JsonObject>()) return false;
  for (JsonPairConst kv : d.as<JsonObjectConst>()) {
    std::string key = kv.key().c_str();
    if (!valid_key(key[0] == '/' ? key.substr(1) : key) && key != "/") return false;
    Look l = to[key];
    if (kv.value()["name"].is<const char *>()) l.name = kv.value()["name"].as<std::string>();
    if (kv.value()["room"].is<const char *>()) l.room = kv.value()["room"].as<std::string>();
    if (kv.value()["hidden"].is<bool>()) l.hidden = kv.value()["hidden"];
    if (l.name.size() > 60 || l.room.size() > 40) return false;
    if (l.name.empty() && l.room.empty() && !l.hidden) to.erase(key); else to[key] = std::move(l);
  }
  return to.size() <= 400;
}
std::string Core::looks_json(const std::string &package) const {
  JsonDocument d;
  d.to<JsonObject>();
  auto p = packages_.find(package);
  if (p != packages_.end()) for (auto &kv : p->second.looks) {
    JsonObject o = d[kv.first].to<JsonObject>();
    if (!kv.second.name.empty()) o["name"] = kv.second.name;
    if (!kv.second.room.empty()) o["room"] = kv.second.room;
    if (kv.second.hidden) o["hidden"] = true;
  }
  std::string s;
  serializeJson(d, s);
  return s;
}
bool Core::set_home_cards(const std::string &json, std::string &err) {
  HomeCards next;
  if (!read_home(next, json)) { err = "Unknown cards"; return false; }
  std::swap(home_cards_, next);
  if (!save_home_(err)) { std::swap(home_cards_, next); return false; }
  touch();
  return true;
}
bool Core::save_home_(std::string &err) {
  if (home_cards_.order.empty() && home_cards_.hidden.empty()) { unlink((root_ + "/home.json").c_str()); return true; }
  JsonDocument d;
  d["order"].to<JsonArray>();
  d["hidden"].to<JsonArray>();
  for (auto &c : home_cards_.order) d["order"].add(c);
  for (auto &c : home_cards_.hidden) d["hidden"].add(c);
  std::string s;
  serializeJson(d, s);
  return write_file(root_ + "/home.json", s, err);
}
size_t Core::home_place(const std::string &card) const {
  return std::find(home_cards_.order.begin(), home_cards_.order.end(), card) - home_cards_.order.begin();
}
bool Core::set_looks(const std::string &package, const std::string &json, std::string &err) {
  auto p = packages_.find(package);
  if (p == packages_.end()) { err = "not installed"; return false; }
  auto next = p->second.looks;
  if (!read_looks(next, json)) { err = "Names can have at most 60 characters"; return false; }
  std::swap(p->second.looks, next);
  if (!write_file(path_("set", package + ".look"), looks_json(package), err)) { std::swap(p->second.looks, next); return false; }
  touch();
  return true;
}
const Look &Core::look(const std::string &package, const std::string &key) const {
  static const Look none;
  auto p = packages_.find(package);
  if (p == packages_.end()) return none;
  auto l = p->second.looks.find(key);
  return l == p->second.looks.end() ? none : l->second;
}
std::string Core::value_name(const Entity &e) const {
  const std::string &own = look(e.package, e.key).name;
  if (!own.empty()) return own;
  std::string s = translate(e.package, e.name);
  if (!e.device.empty() && !s.empty()) s[0] = toupper((unsigned char) s[0]);
  return s;
}
std::string Core::same_address(const Installed &p) const {
  auto find = [](const Installed &x) {
    for (auto &d : x.manifest.settings) if (d.type == "text" && (d.key == "address" || d.suggest == "address")) {
      auto v = x.settings.find(d.key);
      if (v != x.settings.end()) return v->second.text;
    }
    return std::string();
  };
  const std::string mine = find(p);
  if (!mine.empty()) for (auto &kv : packages_) if (&kv.second != &p && find(kv.second) == mine) return translate(kv.first, kv.second.manifest.name);
  return "";
}
std::string Core::room_of(const std::string &package, const std::string &device) const {
  const std::string &own = look(package, "/" + device).room;
  if (!own.empty() || device.empty()) return own;
  auto d = entities_.devices().find(package + "/" + device);
  return d == entities_.devices().end() ? "" : d->second.room;
}
std::string Core::device_name(const std::string &package, const std::string &device) const {
  const std::string &own = look(package, "/" + device).name;
  if (!own.empty()) return own;
  auto d = entities_.devices().find(package + "/" + device);
  if (d != entities_.devices().end()) return d->second.name;
  auto p = packages_.find(package);
  return p == packages_.end() ? package : translate(package, p->second.manifest.name);
}
std::string Core::full_name(const Entity &e) const {
  return (e.device.empty() ? "" : device_name(e.package, e.device) + ", ") + value_name(e);
}

// "Sonos 2", in the owner's language too.
static void name_copy(Package &p, const std::string &id) {
  auto word = p.words.find(p.manifest.name);
  const std::string more = std::string(" ") + id.back(), said = word == p.words.end() ? "" : word->second + more;
  p.manifest.id = id;
  p.manifest.name += more;
  if (!said.empty()) p.words[p.manifest.name] = said;
}

bool Core::load_package_(const std::string &id, std::string &err) {
  std::string file, s;
  Package pkg;
  if (!read_file(path_("pkg", id + ".kpkg"), file, MAX_PACKAGE_BYTES)) { err = "the file cannot be read"; return false; }
  if (!parse_package(file, platform_, pkg, err, language_)) return false;
  if (pkg.manifest.id != base_of(id)) { err = "the file name and the package id differ"; return false; }
  if (pkg.manifest.id != id) name_copy(pkg, id);
  Installed &p = packages_[id];
  p.manifest = std::move(pkg.manifest);
  p.is_signed = pkg.is_signed;
  p.words = std::move(pkg.words);
  p.enabled = !disabled_.count(id);
  p.settings.clear();
  if (read_file(path_("set", id + ".json"), s, 32768)) {
    JsonDocument doc;
    if (!deserializeJson(doc, s)) {
      for (auto &d : p.manifest.settings) {            // settings the new version does not know are dropped
        Value v = json_value(doc[d.key]);
        std::string e;
        if (v.available() && check_setting(d, v, e)) p.settings[d.key] = v;
      }
    }
  }
  p.looks.clear();
  if (read_file(path_("set", id + ".look"), s, 65536)) read_looks(p.looks, s);
  return true;
}

void Core::fail_(Installed &p, const std::string &err) {
  touch();
  std::string e = err;                                 // may live in the script that is closed below
  stop_package_(p);
  p.state = PackageState::Error;
  p.error = e;
  p.retry_delay = p.retry_delay ? std::min<uint32_t>(p.retry_delay * 2, 3600000) : 60000;
  p.retry_at = platform_.millis() + p.retry_delay;
  if (!p.retry_at) p.retry_at = 1;
}

void Core::start_package_(const std::string &id) {
  auto it = packages_.find(id);
  if (it == packages_.end()) return;
  Installed &p = it->second;
  touch();
  stop_package_(p);
  p.error.clear();
  p.retry_at = 0;
  if (!p.enabled || safe_mode_) { p.state = PackageState::Off; return; }
  for (auto &d : p.manifest.settings) {
    if (d.required && !p.settings.count(d.key) && !d.fallback.available()) { p.state = PackageState::NeedsSetup; return; }
  }
  if (platform_.big_free_bytes() < MEMORY_RESERVE + p.manifest.memory_kb * 1024) { fail_(p, "not enough free memory on the hub"); return; }
  // The code is read from storage only while starting, so it takes no memory twice.
  std::string file, err;
  Package pkg;
  if (!read_file(path_("pkg", id + ".kpkg"), file, MAX_PACKAGE_BYTES) || !parse_package(file, platform_, pkg, err)) {
    fail_(p, err.empty() ? "the file cannot be read" : err);
    return;
  }
  pkg.manifest.id = id;
  file.clear();
  file.shrink_to_fit();
  p.script = std::make_unique<Script>(*this, pkg, p.settings, ++generation_);
  if (!p.script->start(err)) { fail_(p, err); return; }
  p.state = PackageState::Running;
}

void Core::stop_package_(Installed &p) {
  touch();
  p.cpu_before = 0;
  p.load = 0;
  if (p.script && !(p.script->services().empty() && p.script->companies().empty())) listen_ = true;
  p.script.reset();
  entities_.remove_package(p.manifest.id);
  if (p.state == PackageState::Running) p.state = PackageState::Off;
}

bool Core::swap_in_(const std::string &id, const std::string &file, std::string &err) {
  std::string cur = path_("pkg", id + ".kpkg"), prev = path_("pkg", id + ".prev");
  if (!write_file(path_("pkg", id + ".new"), file, err)) return false;
  bool had = exists(cur);
  if (had && rename(cur.c_str(), prev.c_str()) != 0) { err = "could not save"; return false; }
  if (rename(path_("pkg", id + ".new").c_str(), cur.c_str()) != 0) {
    if (had) rename(prev.c_str(), cur.c_str());
    err = "could not save";
    return false;
  }
  return true;
}

bool Core::install(const std::string &file, bool allow_own, std::string &err, const std::string &as) {
  Package pkg;
  if (!parse_package(file, platform_, pkg, err)) return false;
  const std::string id = as.empty() ? pkg.manifest.id : as;
  if (base_of(id) != pkg.manifest.id) { err = "the file is for another package"; return false; }
  auto it = packages_.find(id);
  bool update = it != packages_.end();
  if (!pkg.is_signed && !allow_own) { err = "this package is not signed by Kopplo"; return false; }
  if (!update && packages_.size() >= MAX_PACKAGES) { err = "too many packages"; return false; }
  if (update && pkg.is_signed && it->second.is_signed && compare_versions(pkg.manifest.version, it->second.manifest.version) < 0) {
    err = "a newer version is already installed";
    return false;
  }
  if (platform_.big_free_bytes() < MEMORY_RESERVE + pkg.manifest.memory_kb * 1024) {
    err = "the hub does not have enough free memory: remove something first";
    return false;
  }
  if (update) stop_package_(it->second);
  if (!swap_in_(id, file, err) || !load_package_(id, err)) { if (update) start_package_(id); return false; }
  packages_[id].retry_delay = 0;
  start_package_(id);
  Installed &p = packages_[id];
  if (p.state != PackageState::Error) { log('I', id, "version " + p.manifest.version + " installed"); return true; }
  // It does not even start: put things back as they were.
  std::string why = p.error, e;
  if (update) {
    rename(path_("pkg", id + ".prev").c_str(), path_("pkg", id + ".kpkg").c_str());
    if (load_package_(id, e)) { packages_[id].retry_delay = 0; start_package_(id); }
  } else {
    uninstall(id, e);
  }
  err = "the package did not start: " + why;
  return false;
}

bool Core::add_again(const std::string &id, std::string &added, std::string &err) {
  std::string file;
  if (!package_file(id, file)) { err = "not installed"; return false; }
  for (char n = '2'; n <= '9'; n++) {
    added = base_of(id) + "-" + n;
    if (!packages_.count(added)) return install(file, true, err, added);
  }
  err = "a package can be added at most nine times";
  return false;
}

bool Core::uninstall(const std::string &id, std::string &err) {
  auto it = packages_.find(id);
  if (it == packages_.end()) { err = "not installed"; return false; }
  stop_package_(it->second);
  // The current version goes last: if the power goes in between, the package is simply still there.
  unlink(path_("set", id + ".json").c_str());
  unlink(path_("set", id + ".kept").c_str());
  unlink(path_("set", id + ".look").c_str());
  unlink(path_("pkg", id + ".prev").c_str());
  if (unlink(path_("pkg", id + ".kpkg").c_str()) != 0) { err = "could not remove the file"; return false; }
  packages_.erase(it);
  history.forget(id);
  journal.forget(id);
  auto mine = [&](const std::string &c) { return c.size() > id.size() && c.compare(0, id.size(), id) == 0 && (c[id.size()] == '/' || c[id.size()] == '@'); };
  HomeCards &h = home_cards_;
  h.order.erase(std::remove_if(h.order.begin(), h.order.end(), mine), h.order.end());
  for (auto c = h.hidden.begin(); c != h.hidden.end();) c = mine(*c) ? h.hidden.erase(c) : std::next(c);
  save_home_(err);
  log('I', id, "removed");
  if (disabled_.erase(id)) return save_state_(err);
  return true;
}

bool Core::rollback(const std::string &id, std::string &err) {
  auto it = packages_.find(id);
  if (it == packages_.end()) { err = "not installed"; return false; }
  std::string old;
  if (!read_file(path_("pkg", id + ".prev"), old, MAX_PACKAGE_BYTES)) { err = "there is no earlier version"; return false; }
  Package pkg;
  if (!parse_package(old, platform_, pkg, err)) return false;
  stop_package_(it->second);
  bool ok = swap_in_(id, old, err) && load_package_(id, err);
  packages_[id].retry_delay = 0;
  start_package_(id);
  return ok;
}

bool Core::set_enabled(const std::string &id, bool on, std::string &err) {
  auto it = packages_.find(id);
  if (it == packages_.end()) { err = "not installed"; return false; }
  if (on) disabled_.erase(id); else disabled_[id] = true;
  it->second.enabled = on;
  it->second.retry_delay = 0;
  start_package_(id);
  return save_state_(err);
}

bool Core::set_settings(const std::string &id, const std::map<std::string, Value> &changes, std::string &err) {
  auto it = packages_.find(id);
  if (it == packages_.end()) { err = "not installed"; return false; }
  Installed &p = it->second;
  auto next = p.settings;
  for (auto &c : changes) {
    auto d = std::find_if(p.manifest.settings.begin(), p.manifest.settings.end(), [&](const SettingDef &x) { return x.key == c.first; });
    if (d == p.manifest.settings.end()) { err = "no setting '" + c.first + "'"; return false; }
    if (!c.second.available()) { next.erase(c.first); continue; }   // back to the default
    if (!check_setting(*d, c.second, err)) return false;
    next[c.first] = c.second;
  }
  std::swap(p.settings, next);
  if (!save_settings_(p, err)) { std::swap(p.settings, next); return false; }
  p.retry_delay = 0;
  start_package_(id);
  return true;
}

// What a package remembers for itself, such as the key a device gave it. Never shown, never in a backup.
std::string Core::kept(const std::string &id, const std::string &key) const {
  std::string s;
  JsonDocument doc;
  if (!read_file(path_("set", id + ".kept"), s, 8192) || deserializeJson(doc, s)) return "";
  return doc[key] | "";
}
bool Core::keep(const std::string &id, const std::string &key, const std::string &value, std::string &err) {
  std::string s;
  JsonDocument doc;
  if (read_file(path_("set", id + ".kept"), s, 8192)) deserializeJson(doc, s);
  if (doc[key] == value) return true;                  // spares the flash
  if (value.empty()) doc.remove(key); else doc[key] = value;
  s.clear();
  serializeJson(doc, s);
  if (s.size() > 4096) { err = "a package can keep at most 4 KB"; return false; }
  return write_file(path_("set", id + ".kept"), s, err);
}

bool Core::save_settings_(const Installed &p, std::string &err) {
  JsonDocument doc;
  doc.to<JsonObject>();
  for (auto &s : p.settings) put_value(doc[s.first].to<JsonVariant>(), s.second);
  std::string s;
  serializeJson(doc, s);
  return write_file(path_("set", p.manifest.id + ".json"), s, err);
}
bool Core::save_state_(std::string &err) {
  JsonDocument doc;
  JsonArray a = doc["off"].to<JsonArray>();
  for (auto &d : disabled_) a.add(d.first);
  std::string s;
  serializeJson(doc, s);
  return write_file(root_ + "/state.json", s, err);
}

// ---------------------------------------------------------------- language
std::string Core::translate(const std::string &package, const std::string &text) const {
  auto p = packages_.find(package);
  if (p == packages_.end()) return text;
  auto w = p->second.words.find(text);
  return w == p->second.words.end() ? text : w->second;
}
void Core::set_language(const std::string &code) {
  if (code == language_) return;
  language_ = code;
  for (auto &kv : packages_) {
    std::string file, err;
    Package pkg;
    if (read_file(path_("pkg", kv.first + ".kpkg"), file, MAX_PACKAGE_BYTES) && parse_package(file, platform_, pkg, err, language_)) {
      if (pkg.manifest.id != kv.first) name_copy(pkg, kv.first);
      kv.second.words = std::move(pkg.words);
    }
  }
}

// ---------------------------------------------------------------- values
bool Core::set_value(const std::string &id, const Value &v, const std::string &source, std::string &err) {
  Entity *e = entities_.find(id);
  if (!e) { err = "no such value"; return false; }
  if (!EntityStore::check(*e, v, err)) return false;
  auto it = packages_.find(e->package);
  if (it == packages_.end() || !it->second.script) { err = "the package is not running"; return false; }
  log('I', "control", id + " set by " + source);
  watch_(*e, v, source);
  automations.set_by(id, source);
  // Later, not now: the caller can be another package in the middle of its own code.
  std::string pkg = e->package, key = e->key;
  uint32_t gen = it->second.script->generation();
  post([this, pkg, key, gen, v]() { if (Script *s = script(pkg, gen)) s->on_set(key, v); });
  return true;
}

// Remembers who set it, and notices when two of them pull in different directions.
void Core::watch_(const Entity &e, const Value &v, const std::string &source) {
  bool automatic = packages_.count(source) || std::any_of(automations.all().begin(), automations.all().end(), [&](auto &a) { return a.second.name == source; });
  if (!automatic) { last_set_.erase(e.id); return; }   // the owner's own hand comes first and is no conflict
  uint32_t now = platform_.millis();
  auto it = last_set_.find(e.id);
  if (it != last_set_.end() && it->second.by != source && now - it->second.at < CLASH_MS && !(it->second.value == v)) {
    const std::string other = it->second.by;
    auto old = std::find_if(clashes_.begin(), clashes_.end(), [&](const Clash &c) { return c.entity == e.id && ((c.a == source && c.b == other) || (c.a == other && c.b == source)); });
    if (old == clashes_.end()) {
      if (clashes_.size() >= 20) clashes_.erase(clashes_.begin());
      clashes_.push_back({other, source, e.id, 0});
      old = clashes_.end() - 1;
      log('W', "control", other + " and " + source + " set " + e.id + " to different things");
    }
    old->time = platform_.now();
    touch();
  }
  if (last_set_.size() > 500) last_set_.clear();
  last_set_[e.id] = {source, v, now};
}
const Core::Clash *Core::clash(const std::string &who) const {
  for (auto c = clashes_.rbegin(); c != clashes_.rend(); ++c) if ((c->a == who || c->b == who) && platform_.now() - c->time < CLASH_KEPT) return &*c;
  return nullptr;
}
std::set<std::string> Core::controllers(const std::string &id, const std::string &except) const {
  std::set<std::string> who;
  for (auto &kv : automations.all()) {
    const Automation &a = kv.second;
    if (!a.on || kv.first == except) continue;
    for (auto *steps : {&a.then, &a.after}) for (const Action &s : *steps) if (s.type == "set" && s.entity == id) who.insert(a.name);
  }
  for (auto &kv : packages_) {
    if (!kv.second.enabled || kv.first == except) continue;
    std::vector<std::string> some;
    for (auto &p : kv.second.manifest.permissions.control) if (p != "*") some.push_back(p);
    if (matches(some, id)) who.insert(translate(kv.first, kv.second.manifest.name));
  }
  return who;
}

void Core::changed_(const Entity &e) {
  automations.on_change(e);
  for (auto &kv : packages_) {
    if (!kv.second.script || !kv.second.script->wants(e.id)) continue;
    std::string pkg = kv.first, id = e.id;
    uint32_t gen = kv.second.script->generation();
    post([this, pkg, id, gen]() {
      Script *s = script(pkg, gen);
      Entity *x = entities_.find(id);
      if (s && x) s->on_change(*x);
    });
  }
}

// ---------------------------------------------------------------- JSON
void Core::log(char level, const std::string &tag, const std::string &text, bool keep) {
  platform_.log(level, tag, text);
  if (keep || level != 'I') journal.add(level, tag, text);
  if (!log_.empty() && log_.back().tag == tag && log_.back().text == text.substr(0, 300)) { log_.back().time = platform_.now(); return; }
  if (log_.size() >= MAX_LOG) log_.pop_front();
  log_.push_back({platform_.now(), level, tag, text.substr(0, 300)});
}
void Core::answered(const std::string &id, uint32_t generation, const std::string &key, const std::string &fault, uint32_t asked) {
  if (!script(id, generation)) return;
  journal.tally(id, fault.empty(), fault, platform_.millis() - asked);
  if (fault.empty() || key.empty()) return;
  const Entity *e = entities_.find(id + "." + key);
  log('W', id, "\"" + (e ? full_name(*e) : key) + "\" could not be changed: " + fault);
  automations.failed(id + "." + key);
}
std::string Core::faults_json() const {
  JsonDocument doc;
  JsonArray a = doc["faults"].to<JsonArray>();
  for (auto &l : journal.lines()) {
    JsonArray x = a.add<JsonArray>();
    x.add(l.first); x.add(l.last); x.add(std::string(1, l.level)); x.add(l.from); x.add(l.text); x.add(l.times);
  }
  a = doc["packages"].to<JsonArray>();
  for (auto &h : journal.health()) {
    auto p = packages_.find(h.first);
    if (p == packages_.end()) continue;
    uint32_t ok, bad;
    journal.count(h.first, ok, bad);
    JsonObject o = a.add<JsonObject>();
    o["id"] = h.first;
    o["name"] = translate(h.first, p->second.manifest.name);
    o["ok"] = ok;
    o["failed"] = bad;
    o["last_ok"] = h.second.last_ok;
    o["usual_ms"] = (uint32_t) h.second.usual;
    o["slowest_ms"] = h.second.slowest;
    if (h.second.last_bad) { o["last_failed"] = h.second.last_bad; o["why"] = h.second.why; }
  }
  std::string s;
  serializeJson(doc, s);
  return s;
}
std::string Core::log_json(const std::string &package) const {
  JsonDocument doc;
  JsonArray a = doc.to<JsonArray>();
  for (auto &l : log_) {
    if (!package.empty() && l.tag != package) continue;
    JsonArray x = a.add<JsonArray>();
    x.add(l.time);
    x.add(std::string(1, l.level));
    x.add(l.tag);
    x.add(l.text);
  }
  std::string s;
  serializeJson(doc, s);
  return s;
}

bool Core::detailed(const std::string &package) const {
  auto it = detailed_.find(package);
  return it != detailed_.end() && platform_.millis() - it->second < DETAILS_MS;
}
void Core::detail(const std::string &package, const std::string &text) {
  if (!detailed(package)) return;
  if (details_.capacity() < MAX_DETAILS) details_.reserve(MAX_DETAILS);
  time_t t = (time_t) platform_.now();
  tm l;
  localtime_r(&t, &l);
  char at[40];
  snprintf(at, sizeof(at), "%02d:%02d:%02d.%03u ", l.tm_hour, l.tm_min, l.tm_sec, (unsigned) (platform_.millis() % 1000));
  std::string line = at + package + ": " + text.substr(0, 300);
  for (char &c : line) if ((unsigned char) c < 32) c = ' ';
  if (details_.size() + line.size() + 1 > MAX_DETAILS) details_.erase(0, details_.find('\n', MAX_DETAILS / 4) + 1);
  details_ += line + "\n";
}
bool Core::set_detailed(const std::string &package, bool on) {
  if (!on) { detailed_.erase(package); return true; }
  if (!packages_.count(package)) return false;
  detailed_[package] = platform_.millis();
  detail(package, "from here on every request is written down");
  return true;
}
std::string Core::details_json() const {
  JsonDocument doc;
  doc["on"].to<JsonArray>();
  for (auto &d : detailed_) if (detailed(d.first)) doc["on"].add(d.first);
  doc["text"] = details_;
  std::string s;
  serializeJson(doc, s);
  return s;
}

// Every ten seconds or so: how much of the processor each package took.
void Core::measure_() {
  uint64_t now = platform_.micros(), dt = now - measured_;
  if (dt < 10000000) return;
  measured_ = now;
  for (auto &kv : packages_) {
    Installed &p = kv.second;
    if (!p.script) continue;
    uint64_t cpu = p.script->usage().cpu_us;
    p.load = (float) (100.0 * (double) (cpu - p.cpu_before) / (double) dt);
    p.cpu_before = cpu;
  }
}

std::string Core::resources_json() const {
  JsonDocument doc;
  doc["free_memory"] = platform_.big_free_bytes();
  JsonArray a = doc["packages"].to<JsonArray>();
  for (auto &kv : packages_) {
    const Installed &p = kv.second;
    if (!p.script) continue;
    const Usage &x = p.script->usage();
    JsonObject o = a.add<JsonObject>();
    o["id"] = kv.first;
    o["name"] = translate(kv.first, p.manifest.name);
    o["memory"] = x.memory;
    o["memory_peak"] = x.memory_peak;
    o["memory_limit"] = x.memory_limit;
    o["cpu"] = json_number(std::round(p.load * 1000) / 1000);
    o["longest_ms"] = x.longest_us / 1000;
    o["requests"] = x.http_requests;
    o["errors"] = x.errors;
  }
  std::string s;
  serializeJson(doc, s);
  return s;
}

std::string Core::live_json(uint32_t since) const {
  JsonDocument doc;
  doc["rev"] = entities_.rev();
  doc["shape"] = shape_;
  JsonArray a = doc["values"].to<JsonArray>();
  for (auto &kv : entities_.all()) {
    const Entity &e = kv.second;
    if (e.rev <= since) continue;
    JsonArray x = a.add<JsonArray>();
    x.add(e.id);
    put_value(x.add<JsonVariant>(), e.value);
    if (e.series_rev > since) x.add(e.series.size());
  }
  std::string s;
  serializeJson(doc, s);
  return s;
}

std::string Core::packages_json(const std::string &only, bool owner) const {
  JsonDocument doc;
  JsonArray a = doc.to<JsonArray>();
  for (auto &kv : packages_) {
    if (!only.empty() && only != kv.first) continue;
    const Installed &p = kv.second;
    const Manifest &m = p.manifest;
    JsonObject o = a.add<JsonObject>();
    o["id"] = m.id;
    o["type"] = m.type;
    o["name"] = translate(m.id, m.name);
    o["version"] = m.version;
    o["description"] = translate(m.id, m.description);
    o["signed"] = p.is_signed;
    if (auto *c = clash(kv.first)) { o["clash"]["with"] = c->a == kv.first ? c->b : c->a; o["clash"]["entity"] = c->entity; }
    o["state"] = to_string(p.state);
    if (!p.error.empty()) o["error"] = p.error;
    if (p.script && !p.script->status().empty()) {
      o["status"] = p.script->status();
      const std::string other = same_address(p);
      if (!other.empty()) o["same_address"] = other;
    }
    if (owner && p.script && !p.script->hook().empty()) o["webhook"] = "/api/hook/" + m.id + "/" + p.script->hook();
    JsonObject perm = o["permissions"].to<JsonObject>();
    for (auto &h : m.permissions.hosts) perm["hosts"].add(h);
    for (auto &k : m.permissions.own) perm["own"].add(k);
    perm["lan"] = m.permissions.lan;
    if (m.permissions.bluetooth) perm["bluetooth"] = true;
    for (auto &h : m.permissions.read) perm["read"].add(h);
    for (auto &h : m.permissions.control) perm["control"].add(h);
    JsonArray st = o["settings"].to<JsonArray>();
    for (auto &d : m.settings) {
      JsonObject s = st.add<JsonObject>();
      s["key"] = d.key;
      s["label"] = translate(m.id, d.label);
      s["type"] = d.type;
      s["required"] = d.required;
      if (!d.suggest.empty()) s["suggest"] = d.suggest;
      if (p.script) if (auto *list = p.script->offer(d.key)) for (auto &x : *list) { JsonObject v = s["offers"].add<JsonObject>(); v["id"] = x.first; v["label"] = x.second; }
      if (!d.entity_class.empty()) s["class"] = d.entity_class;
      if (d.has_range) { s["min"] = d.min; s["max"] = d.max; }
      for (auto &x : d.options) s["options"].add(x);
      auto v = p.settings.find(d.key);
      if (d.type == "secret") s["set"] = v != p.settings.end();
      else {
        const Value &now = v == p.settings.end() ? d.fallback : v->second;
        put_value(s["value"].to<JsonVariant>(), now);
        Value known = now.available() || !suggest ? Value() : suggest(m.id, d);
        if (known.available()) put_value(s["suggested"].to<JsonVariant>(), known);
      }
    }
    for (auto &x : entities_.devices()) if (x.second.package == m.id) {
      JsonObject v = o["devices"].add<JsonObject>();
      v["id"] = x.second.key;
      v["name"] = device_name(m.id, x.second.key);
      if (!x.second.model.empty()) v["model"] = x.second.model;
      const std::string room = room_of(m.id, x.second.key);
      if (!room.empty()) v["room"] = room;
    }
    if (!look(m.id, "/").name.empty()) o["title"] = look(m.id, "/").name;
    if (!look(m.id, "/").room.empty()) o["room"] = look(m.id, "/").room;
    JsonObject u = o["usage"].to<JsonObject>();
    u["entities"] = entities_.count(m.id);
    u["memory_limit"] = m.memory_kb * 1024;
    if (p.script) {
      const Usage &x = p.script->usage();
      u["memory"] = x.memory;
      u["memory_peak"] = x.memory_peak;
      u["cpu_ms"] = x.cpu_us / 1000;
      u["longest_ms"] = x.longest_us / 1000;
      u["http_requests"] = x.http_requests;
      u["errors"] = x.errors;
    }
  }
  std::string s;
  serializeJson(doc, s);
  return s;
}

std::string Core::entities_json(const std::string &package) const {
  JsonDocument doc;
  JsonArray a = doc.to<JsonArray>();
  for (auto &kv : entities_.all()) {
    const Entity &e = kv.second;
    if (!package.empty() && e.package != package) continue;
    JsonObject o = a.add<JsonObject>();
    o["id"] = e.id;
    o["name"] = full_name(e);
    if (!e.device.empty()) { o["device"] = e.device; o["short"] = value_name(e); }
    if (look(e.package, e.key).hidden) o["hidden"] = true;
    o["type"] = e.type;
    if (!e.unit.empty()) o["unit"] = e.unit;
    if (!e.device_class.empty()) o["class"] = e.device_class;
    put_value(o["value"].to<JsonVariant>(), e.value);
    o["updated"] = e.updated;
    o["order"] = e.order;
    if (e.writable) o["writable"] = true;
    if (e.has_range) { o["min"] = e.min; o["max"] = e.max; }
    if (e.step > 0) o["step"] = e.step;
    for (auto &x : e.options) o["options"].add(x);
    if (!e.series.empty()) o["periods"] = e.series.size();
  }
  std::string s;
  serializeJson(doc, s);
  return s;
}

}  // namespace kopplo
