// The hub's own HTTP interface, used by the web page. No sockets here: the firmware and the tests
// hand over requests and get answers. Runs on the core's thread.
#pragma once
#include <functional>
#include <string>
#include <vector>
#include "kopplo/core.h"
#include "kopplo/mcp.h"

namespace kopplo {

struct ApiRequest {
  std::string method, path, body, token;               // path with ?query, token from the cookie
  std::string address;                                 // who asks
  std::string host, origin;                            // the headers, when there are any
  std::string authorization, mcp_version, mcp_method, mcp_name;
  bool setup_network{false};                           // came in over the hub's own setup Wi-Fi
  bool on_screen{false};                               // from the hub's own screen, which has no login; never set for a request from the network
};
struct ApiResponse {
  int status{200};
  std::string body{"{}"};
  std::string new_token;                               // set: send as cookie
  bool clear_token{false};
};

// The hub's own screen, on boards that have one. Times in seconds since the last touch, 0 = never.
struct ScreenSettings {
  int brightness{80};                                  // percent
  int clock_after{120}, off_after{900};
  int rotation{0};                                     // degrees clockwise: 0, 90, 180, 270
};

class Api {
 public:
  Api(Core &core, std::string root) : mcp(core, root), core_(core), root_(std::move(root)) { core.suggest = [this](const std::string &id, const SettingDef &d) { return suggest_(id, d); }; core.finder.save = [this](std::string &err) { return save_hub_(err); }; }
  void start();
  ApiResponse handle(const ApiRequest &r);
  bool needs_setup() const { return hash_.empty(); }
  // The board adds: extra facts for /api/hub, the same for the network (both JSON object text without
  // braces), the Wi-Fi networks around (JSON), joining one, and forgetting everything and restarting.
  // board_load: what the processor, memory and storage of this board are doing, JSON members as well.
  std::function<std::string()> hub_info, network_info, list_wifi, board_load;
  std::function<void()> start_over, restart;
  std::function<bool(bool on, const std::string &key, std::string &err)> set_tailscale;     // then restarts
  // On a board with a screen: says that the settings above should count from now on.
  std::function<void(const ScreenSettings &)> use_screen;
  const ScreenSettings &screen() const { return screen_; }
  bool set_screen(const ScreenSettings &s, std::string &err);
  const std::string &name() const { return name_; }
  const std::string &country() const { return country_; }
  bool clock_12h() const { for (const char *c : {"US", "CA", "AU", "NZ", "IN", "PH"}) if (country_ == c) return true; return false; }
  int default_rotation{0};                             // how the board normally stands; before start()
  Mcp mcp;
  std::function<bool(const std::string &ssid, const std::string &password, std::string &err)> join_wifi;

 private:
  static constexpr size_t MAX_LOGINS = 10, MAX_AI = 10;
  // An AI the owner lets in. It never gets further than /mcp.
  struct AiAccess { std::string name, hash; bool may_change{false}; int64_t used{0}; };
  ApiResponse mcp_(const ApiRequest &r);
  ApiResponse ai_(const std::string &method, const std::string &id, const std::string &body);
  ApiResponse check_(const std::string &password, const ApiRequest &r);     // counts the wrong ones
  ApiResponse login_(const std::string &password, const ApiRequest &from);
  Value suggest_(const std::string &package, const SettingDef &d) const;
  bool logged_in_(const std::string &token) const;
  bool save_(std::string &err);
  bool save_hub_(std::string &err);
  std::string hub_json_(const ApiRequest &r) const;
  bool right_password_(const std::string &password);
  void choose_password_(const std::string &password);
  bool set_time_zone_(const std::string &tz);
  bool set_country_(const std::string &code);

  Core &core_;
  std::string root_, salt_, hash_;                     // hex
  std::string name_, place_;                           // what the owner calls the home, and the town
  bool has_place_{false}, ready_{false};               // ready: the owner has been through the first steps
  double latitude_{0}, longitude_{0};                  // rounded to about a kilometre
  ScreenSettings screen_;
  std::string country_;                                // two letters, sorts the package list
  std::string time_zone_{"UTC0"};                      // POSIX form, e.g. "EST5EDT,M3.2.0,M11.1.0"
  std::vector<AiAccess> ai_access_;
  std::vector<std::string> logins_;                    // SHA-256 of the tokens, hex
  static constexpr size_t MAX_GUESSES = 32;
  struct Guess { std::string from; int wrong; uint32_t blocked_until; };
  std::vector<Guess> guesses_;                          // wrong passwords, for each address
};

}  // namespace kopplo
