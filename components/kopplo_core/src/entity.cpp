#include "kopplo/entity.h"
#include <algorithm>
#include <cmath>

namespace kopplo {

static const char *const TYPES[] = {"sensor", "binary_sensor", "text", "switch", "number", "select", "button"};

bool EntityStore::add(Entity e, std::string &err) {
  if (std::find_if(std::begin(TYPES), std::end(TYPES), [&](const char *t) { return e.type == t; }) == std::end(TYPES)) {
    err = "unknown entity type '" + e.type + "'";
    return false;
  }
  if (e.has_range && !(e.min <= e.max)) { err = "min is larger than max"; return false; }
  if (e.type == "number" && e.writable && !e.has_range) { err = "a writable number needs min and max"; return false; }
  if (e.type == "select" && e.options.empty()) { err = "a select needs options"; return false; }
  if (items_.count(e.id)) { err = "entity '" + e.key + "' already exists"; return false; }
  if (count(e.package) >= MAX_PER_PACKAGE) { err = "too many entities"; return false; }
  std::string id = e.id;
  e.order = next_++;
  items_.emplace(std::move(id), std::move(e));
  return true;
}

Entity *EntityStore::find(const std::string &id) {
  auto it = items_.find(id);
  return it == items_.end() ? nullptr : &it->second;
}

void EntityStore::update(Entity &e, Value v, int64_t now) {
  if (v.type == ValueType::Number && !std::isfinite(v.num)) v = Value();
  bool first = !e.updated;
  e.updated = now;
  if (e.value == v) { if (first) e.rev = ++rev_; return; }
  e.rev = ++rev_;
  e.value = std::move(v);
  e.changed = now;
  if (listener_) listener_(e);
}

void EntityStore::set_series(Entity &e, std::vector<Slot> s) {
  if (s.size() == e.series.size() && std::equal(s.begin(), s.end(), e.series.begin(), [](const Slot &a, const Slot &b) { return a.start == b.start && a.end == b.end && a.value == b.value; })) return;
  e.series = std::move(s);
  e.rev = e.series_rev = ++rev_;
}

// Keys sort by "<package>.", so one package is one block in the map.
void EntityStore::remove_package(const std::string &package) {
  const std::string from = package + ".";
  auto it = items_.lower_bound(from);
  while (it != items_.end() && it->first.compare(0, from.size(), from) == 0) it = items_.erase(it);
  for (auto d = devices_.begin(); d != devices_.end(); ) d = d->second.package == package ? devices_.erase(d) : std::next(d);
}

void EntityStore::set_unavailable(const std::string &package, int64_t now) {
  const std::string from = package + ".";
  for (auto it = items_.lower_bound(from); it != items_.end() && it->first.compare(0, from.size(), from) == 0; ++it) {
    update(it->second, Value(), now);
    if (!it->second.series.empty()) { it->second.series.clear(); it->second.series_rev = it->second.rev = ++rev_; }
  }
}

size_t EntityStore::count(const std::string &package) const {
  const std::string from = package + ".";
  size_t n = 0;
  for (auto it = items_.lower_bound(from); it != items_.end() && it->first.compare(0, from.size(), from) == 0; ++it) n++;
  return n;
}

bool EntityStore::check(const Entity &e, const Value &v, std::string &err) {
  if (!e.writable) { err = "read only"; return false; }
  if (e.type == "button") return true;
  if (e.type == "switch") {
    if (v.type != ValueType::Bool) { err = "needs true or false"; return false; }
  } else if (e.type == "number") {
    if (v.type != ValueType::Number || !std::isfinite(v.num)) { err = "needs a number"; return false; }
    if (v.num < e.min || v.num > e.max) { err = "outside the allowed range"; return false; }
  } else if (e.type == "select") {
    if (v.type != ValueType::Text || std::find(e.options.begin(), e.options.end(), v.text) == e.options.end()) {
      err = "not one of the options";
      return false;
    }
  } else if (e.type == "text") {
    if (v.type != ValueType::Text || v.text.size() > 255) { err = "needs a text of at most 255 characters"; return false; }
  } else {
    err = "read only";
    return false;
  }
  return true;
}

}  // namespace kopplo
