// Newer versions of what is installed. As in Home Assistant the owner decides: one at a time, all
// together, or skipped until there is a newer one. The hub's own software is one of them, see firmware.h. If the owner wants, the hub installs them at night.
#pragma once
#include <cstdint>
#include <map>
#include <string>
#include <vector>

namespace kopplo {

class Core;

class Updates {
 public:
  static constexpr int NIGHT = 3;                      // the hour in which it installs by itself
  struct Update { std::string id, name, have, version; std::vector<std::string> more; bool skipped; };   // more: what it may do that the installed one may not
  Updates(Core &core, std::string root) : core_(core), root_(std::move(root)) {}

  // Everything here on the core's thread.
  void start();
  uint32_t loop();
  // Reads the catalog only when something has changed, so it can be asked every second.
  const std::vector<Update> &list();
  bool busy(const std::string &id) const;
  bool busy() const;
  std::string error(const std::string &id) const;
  int count() const { return count_; }                 // when it was last looked at; without the skipped ones
  // `agreed`: the owner has seen what they may do more than before.
  bool install(std::vector<std::string> ids, bool agreed, std::string &err) { return begin_(std::move(ids), agreed, false, err); }
  bool skip(const std::string &id, bool on, std::string &err);
  void went_back(const std::string &id, const std::string &from);      // the owner did not want that version: it is not offered again by itself
  bool set_auto(bool on, std::string &err);
  bool is_auto() const { return auto_; }
  std::string json();
  void clear();

 private:
  bool begin_(std::vector<std::string> ids, bool agreed, bool alone, std::string &err);
  void next_();
  bool save_(std::string &err);
  Core &core_;
  std::string root_;
  std::map<std::string, std::string> skipped_, errors_;
  std::vector<Update> list_;
  std::string seen_;                                   // what list_ was made from
  std::vector<std::string> todo_;
  std::string now_;                                    // the id that is being installed
  bool hub_too_{false};                                // when the packages are done: it restarts the hub
  bool auto_{false}, agreed_{false}, by_itself_{false};
  int count_{0}, night_{-1};
  uint32_t minute_{0};
};

}  // namespace kopplo
