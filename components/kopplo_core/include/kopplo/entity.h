// The entity store: every value in the hub, whichever package it comes from.
// `id` ("<package>.<key>") is permanent; the display name can be changed freely.
#pragma once
#include <cstdint>
#include <functional>
#include <map>
#include <string>
#include <vector>

namespace kopplo {

enum class ValueType : uint8_t { None, Number, Text, Bool };

struct Value {
  ValueType type{ValueType::None};   // None = unavailable
  double num{0};
  std::string text;
  static Value number(double v) { Value x; x.type = ValueType::Number; x.num = v; return x; }
  static Value boolean(bool v) { Value x; x.type = ValueType::Bool; x.num = v; return x; }
  static Value string(std::string v) { Value x; x.type = ValueType::Text; x.text = std::move(v); return x; }
  bool available() const { return type != ValueType::None; }
  bool operator==(const Value &o) const { return type == o.type && num == o.num && text == o.text; }
};

struct Slot { int64_t start, end; float value; };   // one period of a forecast or price list

struct Entity {
  std::string id, package, key;
  std::string device;               // key of the device it belongs to; empty: the package itself
  std::string name;                 // from the package
  std::string type{"sensor"};       // sensor, binary_sensor, text, switch, number, select, button
  std::string unit, device_class;   // same words as Home Assistant
  double min{0}, max{0}, step{0};
  bool has_range{false}, writable{false};
  uint32_t order{0};                // as the package declared them: the most important first
  std::vector<std::string> options;
  Value value;
  int64_t changed{0}, updated{0};
  uint32_t rev{0}, series_rev{0};   // counts up with every change, so the page only asks for what is new
  std::vector<Slot> series;
};

struct Device { std::string package, key, name, model, room; };      // room: where the device itself says it is

class EntityStore {
 public:
  using Listener = std::function<void(const Entity &)>;

  bool add(Entity e, std::string &err);
  void add(Device d) { devices_[d.package + "/" + d.key] = std::move(d); }
  const std::map<std::string, Device> &devices() const { return devices_; }      // by "<package>/<key>"
  Entity *find(const std::string &id);
  const std::map<std::string, Entity> &all() const { return items_; }
  void update(Entity &e, Value v, int64_t now);
  void set_series(Entity &e, std::vector<Slot> s);
  uint32_t rev() const { return rev_; }
  void remove_package(const std::string &package);
  void set_unavailable(const std::string &package, int64_t now);
  size_t count(const std::string &package) const;
  // Checks a value against the entity's type, range and options before it is sent to a device.
  static bool check(const Entity &e, const Value &v, std::string &err);
  void on_change(Listener l) { listener_ = std::move(l); }

  static constexpr size_t MAX_PER_PACKAGE = 200;
  static constexpr size_t MAX_SERIES = 400;

 private:
  std::map<std::string, Entity> items_;
  std::map<std::string, Device> devices_;
  Listener listener_;
  uint32_t next_{0}, rev_{1};
};

}  // namespace kopplo
