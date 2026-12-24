// Runs one package: its own Lua state with its own memory limit, time limit and permissions.
// Everything here happens on the core's thread.
#pragma once
#include <deque>
#include <functional>
#include <memory>
#include <set>
#include <string>
#include <vector>
#include "kopplo/ble.h"
#include "kopplo/package.h"

struct lua_State;
struct lua_Debug;

namespace kopplo {

class Core;

struct Usage {
  size_t memory{0}, memory_peak{0}, memory_limit{0};
  uint64_t cpu_us{0};
  uint32_t longest_us{0}, calls{0}, http_requests{0}, errors{0};
};

class Script {
 public:
  static constexpr uint32_t CALL_MS = 400;             // longest single run
  static constexpr uint32_t START_MS = 2000;           // loading the code
  static constexpr int MAX_TIMERS = 32, MAX_HTTP = 2, HTTP_PER_MINUTE = 60, MAX_MODBUS = 4, MAX_LINKS = 8;
  static constexpr int EXTRA = 2;                      // more of them, for what somebody waits for

  // Somebody has set a value: what the package asks its device because of that goes first. `left`: how many
  // steps further it still counts, so that a long round of readings afterwards does not.
  struct Wish { std::string key; int left{0}; };

  Script(Core &core, const Package &pkg, std::map<std::string, Value> settings, uint32_t generation);
  ~Script();
  Script(const Script &) = delete;
  Script &operator=(const Script &) = delete;

  bool start(std::string &err);
  static bool check_syntax(Platform &platform, const std::string &code, std::string &err);
  void run_due();                                      // timers that are due
  uint32_t next_due_ms() const;                        // ms until the next timer
  void on_http(int ref, const HttpResponse &res, const Wish &wish);
  void on_modbus(int ref, const ModbusResponse &res, const Wish &wish);
  void on_link(int slot, LinkEvent event, int type, const std::string &data);
  void on_visit(int slot, int link, LinkEvent event, int type, const std::string &data);
  void on_ble(const Advert *a);                        // nullptr: this hub does not hear Bluetooth
  const std::set<uint16_t> &services() const { return services_; }
  const std::set<uint16_t> &companies() const { return companies_; }
  using Offers = std::vector<std::pair<std::string, std::string>>;
  const Offers *offer(const std::string &key) const { auto i = offers_.find(key); return i == offers_.end() ? nullptr : &i->second; }
  int on_hook(const std::string &secret, const std::string &method, const std::string &query, const std::string &body);      // gives the HTTP status
  const std::string &hook() const { return own_key_; }    // the secret end of its own address, or empty
  void on_set(const std::string &key, const Value &v);
  void on_change(const Entity &e);
  bool wants(const std::string &id) const;
  bool dead() const { return killed_; }                // ran too long, or its memory stays full: must be stopped

  const Manifest &manifest() const { return manifest_; }
  const Usage &usage() const { return usage_; }
  const std::string &error() const { return error_; }
  const std::string &status() const { return status_; }
  uint32_t generation() const { return generation_; }

 private:
  struct Timer { int id; int ref; uint32_t due, every; Wish wish; };
  struct Watch { std::string id; int ref; };

  static void *alloc_(void *ud, void *p, size_t osize, size_t nsize);
  static void hook_(lua_State *L, lua_Debug *);
  static Script *self_(lua_State *L);
  static int setup_(lua_State *L);
  static int l_pcall_(lua_State *L);
  static int l_xpcall_(lua_State *L);
  static int l_setmetatable_(lua_State *L);
  static int l_print_(lua_State *L);
  static int l_entity_(lua_State *L);
  static int l_update_(lua_State *L);
  static int l_series_(lua_State *L);
  static int l_setting_(lua_State *L);
  static int l_status_(lua_State *L);
  static int l_http_(lua_State *L);
  static int l_modbus_(lua_State *L);
  static int l_connect_(lua_State *L);
  static int l_send_(lua_State *L);
  static int l_disconnect_(lua_State *L);
  static int l_base64_(lua_State *L);
  static int l_hash_(lua_State *L);
  static int l_aes_(lua_State *L);
  static int l_random_(lua_State *L);
  static int l_every_(lua_State *L);
  static int l_after_(lua_State *L);
  static int l_cancel_(lua_State *L);
  static int l_now_(lua_State *L);
  static int l_time_(lua_State *L);
  static int l_json_decode_(lua_State *L);
  static int l_json_encode_(lua_State *L);
  static int l_get_(lua_State *L);
  static int l_keep_(lua_State *L);
  static int l_listen_(lua_State *L);
  static int l_webhook_(lua_State *L);
  static int l_bluetooth_(lua_State *L);
  static int l_offer_(lua_State *L);
  static int l_kept_(lua_State *L);
  static int l_get_series_(lua_State *L);
  static int l_set_(lua_State *L);
  static int l_on_change_(lua_State *L);

  int add_timer_(lua_State *L, bool repeat);
  // Too much at once: the package gets an answer that says so, a second later. An error in the middle of its work
  // would leave it waiting for ever. false: so many of them that the package must be told of its mistake.
  bool refuse_(std::function<void()> tell);
  Wish next_wish_() const { return wish_.left > 0 ? Wish{wish_.key, wish_.left - 1} : Wish{}; }
  Entity &own_entity_(lua_State *L, int arg);
  bool call_(int nargs, uint32_t limit_ms);            // function and arguments are on the stack

  Core &core_;
  Manifest manifest_;
  std::string code_;
  std::map<std::string, Value> settings_;
  uint32_t generation_;
  lua_State *L_{nullptr};
  Usage usage_;
  uint32_t deadline_{0};
  size_t clean_{0};                                    // memory after the last cleaning
  bool killed_{false};
  int full_{0};                                        // how many times in a row there was no memory left
  std::string error_, status_;
  uint32_t keeps_{0}, keeps_from_{0};
  std::vector<Timer> timers_;
  struct Late { uint32_t due; std::function<void()> tell; };
  std::vector<Late> late_;
  std::vector<Watch> watches_;
  std::map<std::string, int> setters_;
  struct Plug { int link, ref, from; };                // from: the one that listens, or 0
  std::map<int, Plug> plugs_;                          // the package's own number -> the connection and its function
  int next_plug_{0};
  std::string own_key_;
  std::set<uint16_t> services_, companies_;
  int ble_ref_{0};
  std::map<std::string, Offers> offers_;
  int hook_ref_{0};
  uint32_t hooks_{0}, hooks_from_{0};
  int next_timer_{1}, http_open_{0}, modbus_open_{0};
  std::deque<uint32_t> http_times_;
  Wish wish_;
};

}  // namespace kopplo
