// "When this happens, if that is so, then do this": what the owner puts together on the page, without
// any code. Follows Home Assistant's triggers, conditions and actions. Everything on the core's thread.
#pragma once
#include <ArduinoJson.h>
#include <cstdint>
#include <map>
#include <set>
#include <string>
#include <vector>
#include "kopplo/entity.h"

namespace kopplo {

class Core;

struct Rule {                                          // a trigger or a condition
  std::string type;                                    // value, time, sun
  std::string entity, op;                              // value: above, below, is, not. sun: rise, set (trigger); up, down (condition)
  Value value;
  uint32_t for_s{0};                                   // value trigger: so long in a row
  int at{0}, to{0};                                    // time: minutes after midnight; a condition lasts from `at` to `to`
  int offset{0};                                       // sun: minutes later (minus: earlier)
  uint8_t days{0x7F};                                  // time: bit 0 is Monday
};
struct Action {
  std::string type;                                    // set, wait
  std::string entity;
  Value value;
  uint32_t seconds{0};
};
struct Automation {
  std::string id, name, by;                            // by: the AI that suggested it, until the owner has turned it on
  std::string replaces;                                // the id of the one that goes when the owner turns this one on
  bool on{true};
  std::vector<Rule> when, only_if;
  std::vector<Action> then, after;                     // after: when no value in `when` is so any more
  // while running
  struct Seen { bool known{false}, holds{false}, fired{false}; uint32_t since{0}; };
  std::vector<Seen> seen;
  bool active{false};                                  // `then` has run and `after` has not
  const std::vector<Action> *running{nullptr};
  size_t step{0};
  uint32_t resume_at{0}, window{0};
  int runs{0};
  int64_t last_run{0};
  std::string result;                                  // in plain words
};

class Automations {
 public:
  static constexpr size_t MAX = 50;
  static constexpr int RUNS_PER_MINUTE = 20;
  Automations(Core &core, std::string root) : core_(core), root_(std::move(root)) {}

  void start();
  void place(bool known, double latitude, double longitude) { placed_ = known; latitude_ = latitude; longitude_ = longitude; }
  void on_change(const Entity &e);
  void set_by(const std::string &entity, const std::string &who);       // somebody sets it: what another wanted counts no more
  void failed(const std::string &entity);              // the device did not answer to a change, or refused it
  uint32_t loop();                                     // does what is due; ms until the next thing

  // id "" makes a new one, and comes back as its id.
  bool save(std::string &id, JsonObjectConst j, const std::string &by, std::string &err);
  bool turn(const std::string &id, bool on, std::string &err);
  bool remove(const std::string &id, std::string &err);
  bool run(const std::string &id, std::string &err);   // does `then` now, whatever the conditions say
  void clear();
  std::string json() const;
  // The names of others that also set what this one sets.
  std::set<std::string> others(const Automation &a) const;
  const std::map<std::string, Automation> &all() const { return items_; }

 private:
  bool parse_(JsonObjectConst j, Automation &a, std::string &err) const;
  void write_(const Automation &a, JsonObject o) const;
  bool store_(std::string &err);
  void store_active_();
  bool holds_(const Rule &r, bool &known) const;
  bool conditions_(const Automation &a) const;
  void look_(Automation &a, size_t i);
  void fire_(Automation &a);
  void begin_(Automation &a, const std::vector<Action> &what);
  void go_on_(Automation &a);
  void tell_again_();
  void minute_();
  int sun_(bool rise) const;                           // minutes after midnight today, -1 when there is none

  Core &core_;
  std::string root_;
  std::map<std::string, Automation> items_;
  std::vector<std::string> changed_, again_;
  // What an automation with an "afterwards" has set. It describes a state, so a device that did not get it is told again: when it is
  // back, or some minutes after it failed. A car that did not hear "charge" during a break in the network would else stand there all night.
  struct Unsure { Value value; std::string by; bool gone, shown; int tries; uint32_t at; };
  static constexpr int TRIES = 12;                     // after 2, 4, 8, 10, 10... minutes: two hours
  std::map<std::string, Unsure> unsure_;
  bool placed_{false};
  double latitude_{0}, longitude_{0};
  int64_t last_minute_{0};
};

}  // namespace kopplo
