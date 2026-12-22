// The hub's own HTTP interface, used by the web page. No sockets here: the firmware and the tests
// hand over requests and get answers. Runs on the core's thread.
#pragma once
#include <functional>
#include <string>
#include <vector>
#include "kopplo/core.h"

namespace kopplo {

struct ApiRequest {
  std::string method, path, body, token;               // path with ?query, token from the cookie
  bool setup_network{false};                           // came in over the hub's own setup Wi-Fi
};
struct ApiResponse {
  int status{200};
  std::string body{"{}"};
  std::string new_token;                               // set: send as cookie
  bool clear_token{false};
};

class Api {
 public:
  Api(Core &core, std::string root) : core_(core), root_(std::move(root)) {}
  void start();
  ApiResponse handle(const ApiRequest &r);
  bool needs_setup() const { return hash_.empty(); }
  // The board adds: extra facts for /api/hub (JSON object text without braces) and joining a Wi-Fi.
  std::function<std::string()> hub_info;
  std::function<bool(const std::string &ssid, const std::string &password, std::string &err)> join_wifi;

 private:
  static constexpr size_t MAX_LOGINS = 10;
  ApiResponse login_(const std::string &password);
  bool logged_in_(const std::string &token) const;
  bool save_(std::string &err);
  bool set_time_zone_(const std::string &tz);
  bool set_country_(const std::string &code);

  Core &core_;
  std::string root_, salt_, hash_;                     // hex
  std::string country_;                                // two letters, only used to sort the package list
  std::string time_zone_{"UTC0"};                      // POSIX form, e.g. "EST5EDT,M3.2.0,M11.1.0"
  std::vector<std::string> logins_;                    // SHA-256 of the tokens, hex
  int wrong_{0};
  uint32_t blocked_until_{0};
};

}  // namespace kopplo
