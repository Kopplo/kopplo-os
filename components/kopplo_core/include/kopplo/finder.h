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

struct Neighbour { std::string service, name, address; uint32_t at{0}; };   // "_hue._tcp", "Hue Bridge", "192.168.1.20"

class Finder {
 public:
  struct Match { std::string id, name; bool installed; std::vector<Neighbour> devices; };
  explicit Finder(Core &core) : core_(core) {}
  // The board asks the network for these services and gives the answer to heard(), on the core's thread.
  std::function<void(const std::vector<std::string> &services)> look;
  // The same for "GET /shelly mac": asks every address, see sweep.h. Slow, so only when the owner wants it.
  std::function<void(const std::vector<std::string> &questions)> ask_all;
  std::function<bool(std::string &err)> save;               // after the owner has chosen to ignore something

  // Everything here on the core's thread.
  const std::vector<Match> &matches();                      // what is not set up yet; looks again now and then
  bool looking() const { return looking_; }
  bool search(std::string &err);                            // asks every address
  bool searching() const { return searching_; }
  int searched() const { return searched_; }                // how many devices the last search knew; -1: there was none lately
  void heard(std::vector<Neighbour> all, bool from_search = false);
  std::string addresses(const std::string &id, bool every); // for a setting: the first, or all with commas
  bool add(const std::string &id, std::string &err);        // to the settings of a package that is there already
  std::set<std::string> ignored;                            // ids

  static bool valid(const std::string &pattern);            // "_hue._tcp", "_http._tcp:shelly" with how the name begins, or "GET /shelly mac"

 private:
  static constexpr uint32_t AGAIN = 60000, REMEMBER = 1800000;   // an answer can get lost on Wi-Fi, so earlier ones count too
  static bool question_(const std::string &pattern) { return pattern.compare(0, 4, "GET ") == 0; }
  bool fits_(const std::string &id, const Neighbour &n);
  Core &core_;
  std::vector<Neighbour> all_;
  std::vector<Match> matches_;
  uint32_t at_{0}, searched_at_{0};
  int searched_{-1};
  bool looking_{false}, searching_{false};
};

}  // namespace kopplo
