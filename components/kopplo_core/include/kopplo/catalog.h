// The packages the owner can add: those that came with the firmware, and newer ones from the internet
// when there are any. The web page puts the same two lists together itself.
#pragma once
#include <cstdint>
#include <functional>
#include <map>
#include <string>
#include <vector>
#include "kopplo/package.h"

namespace kopplo {

class Core;

class Catalog {
 public:
  static constexpr const char *PLACE = "https://raw.githubusercontent.com/Kopplo/kopplo-os/packages/";
  struct Entry {
    std::string id, type, name, description, category, version;       // texts in the hub's language
    std::vector<std::string> countries;                               // none: everywhere
    Permissions permissions;
    int api{0};
    std::string file;                                                 // on the internet; empty: it came with the firmware
  };
  struct Finds { std::string name; std::vector<std::string> patterns; };
  explicit Catalog(Core &core) : core_(core) {}
  // "index" lists the packages; a category has the files of its packages, and what is told about them. {"packages": [...]}
  std::function<std::string(const std::string &part)> built_in;

  // Everything here on the core's thread.
  const std::map<std::string, Entry> &all();           // at once; asks the internet too, now and then, and then touches the core
  std::string newer(const std::string &id, const std::string &version);          // "" when there is nothing newer
  void file(const std::string &id, std::function<void(std::string file, std::string err)> done);
  // The README, for the owner to read before adding it. "" when there is none.
  void about(const std::string &id, std::function<void(std::string text)> done);
  // The packages that recognise devices on the network. Little, so it is kept.
  const std::map<std::string, Finds> &finds();
  uint32_t edition() const { return edition_; }        // another number: the internet had something new
  void forget() { all_.clear(); }                      // frees the memory until it is asked for again

 private:
  std::string inside_(const Entry &e, const char *what) const;
  void add_(const std::string &json, bool inside);
  Core &core_;
  std::map<std::string, Entry> all_;
  std::map<std::string, Finds> finds_;
  std::string language_, net_;                         // net_: the list from the internet, as it came
  uint32_t asked_{0}, edition_{0};
  bool asking_{false}, read_{false};
};

}  // namespace kopplo
