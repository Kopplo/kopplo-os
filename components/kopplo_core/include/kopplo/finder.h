// Devices that make themselves known on the home network (mDNS), and the packages that know them.
// Which services belong to a package is in its manifest, so the core itself knows no brand.
#pragma once
#include <cstdint>
#include <functional>
#include <map>
#include <set>
#include <string>
#include <vector>

namespace kopplo {

class Core;

struct Neighbour { std::string service, name, address; };   // "_hue._tcp", "Hue Bridge", "192.168.1.20"

class Finder {
 public:
  struct Match { std::string id, name; bool installed; std::vector<Neighbour> devices; };
  explicit Finder(Core &core) : core_(core) {}
  // The board asks the network for these services and gives the answer to heard(), on the core's thread.
  std::function<void(const std::vector<std::string> &services)> look;
  std::function<bool(std::string &err)> save;               // after the owner has chosen to ignore something

  // Everything here on the core's thread.
  const std::vector<Match> &matches();                      // what is not set up yet; looks again now and then
  bool looking() const { return looking_; }
  void heard(std::vector<Neighbour> all);
  std::string addresses(const std::string &id, bool every); // for a setting: the first, or all with commas
  bool add(const std::string &id, std::string &err);        // to the settings of a package that is there already
  std::set<std::string> ignored;                            // ids

  static bool valid(const std::string &pattern);            // "_hue._tcp", or "_http._tcp:shelly" with how the name begins

 private:
  static constexpr uint32_t AGAIN = 60000;
  bool fits_(const std::string &id, const Neighbour &n);
  Core &core_;
  std::vector<Neighbour> all_;
  std::vector<Match> matches_;
  uint32_t at_{0};
  bool looking_{false};
};

}  // namespace kopplo
