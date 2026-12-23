// The Model Context Protocol, so the owner's own AI can read the hub, and suggest packages that the
// owner then approves on the page. Stateless: every request stands on its own. Speaks 2026-07-28 and
// the earlier versions that begin with "initialize".
#pragma once
#include <functional>
#include <map>
#include <string>
#include "kopplo/core.h"

namespace kopplo {

struct McpRequest {
  std::string body, version, method, name;             // the last three are the headers
  std::string client;                                  // what the owner called this AI
  bool may_change{false};                              // may set values and settings
};
struct McpResponse { int status{200}; std::string body; };

class Mcp {
 public:
  static constexpr size_t MAX_PROPOSALS = 5;
  Mcp(Core &core, std::string root) : core_(core), root_(std::move(root)) {}
  void start();
  McpResponse handle(const McpRequest &r);

  const std::map<std::string, std::string> &proposals() const { return proposals_; }      // id -> package file
  void forget(const std::string &id);

  std::function<std::string()> hub;                    // facts about the home, as JSON
  const char *guide{""};                               // docs/packages.md

 private:
  std::string path_(const std::string &id) const { return root_ + "/draft/" + id + ".kpkg"; }
  bool propose_(const std::string &file, const std::string &client, std::string &out);
  Core &core_;
  std::string root_;
  std::map<std::string, std::string> proposals_;
};

}  // namespace kopplo
