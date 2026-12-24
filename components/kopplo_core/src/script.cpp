#include "kopplo/script.h"
#include <ArduinoJson.h>
#include <algorithm>
#include <cmath>
#include <ctime>
#include "kopplo/core.h"
#include "lauxlib.h"
#include "lua.h"
#include "lualib.h"

// Lua is compiled as C++ here: an error in Lua is a C++ exception, so destructors run and it is
// safe to keep std::string and friends on the stack in the functions below.

namespace kopplo {

static constexpr int HOOK_EVERY = 1000;                // instructions between time checks
static constexpr size_t MAX_LATE = 32;
static constexpr const char *CROWDED = "too many requests at once";

Script::Script(Core &core, const Package &pkg, std::map<std::string, Value> settings, uint32_t generation)
    : core_(core), manifest_(pkg.manifest), code_(pkg.code), settings_(std::move(settings)), generation_(generation) {
  usage_.memory_limit = manifest_.memory_kb * 1024;
  // An address that the owner wrote may be contacted, nothing else on the internet.
  for (auto &k : manifest_.permissions.own) {
    auto it = settings_.find(k);
    const std::string host = it == settings_.end() ? "" : host_of(it->second.text);
    if (!host.empty()) manifest_.permissions.hosts.push_back(host);
  }
}

Script::~Script() {
  for (auto &p : plugs_) core_.platform().link_close(p.second.link);
  if (L_) lua_close(L_);
}

Script *Script::self_(lua_State *L) { return *static_cast<Script **>(lua_getextraspace(L)); }

void *Script::alloc_(void *ud, void *p, size_t osize, size_t nsize) {
  auto *s = static_cast<Script *>(ud);
  size_t old = p ? osize : 0;                          // for a new block Lua passes a type here
  if (nsize == 0) {
    if (p) s->core_.platform().big_free(p);
    s->usage_.memory -= old;
    return nullptr;
  }
  if (nsize > old && s->usage_.memory - old + nsize > s->usage_.memory_limit) return nullptr;
  void *q = s->core_.platform().big_realloc(p, nsize);
  if (q) {
    s->usage_.memory = s->usage_.memory - old + nsize;
    s->usage_.memory_peak = std::max(s->usage_.memory_peak, s->usage_.memory);
  }
  return q;
}

void Script::hook_(lua_State *L, lua_Debug *) {
  auto *s = self_(L);
  if ((int32_t) (s->core_.platform().millis() - s->deadline_) < 0) return;
  s->killed_ = true;
  luaL_error(L, "ran for too long");
}

bool Script::call_(int nargs, uint32_t limit_ms) {
  auto &pf = core_.platform();
  deadline_ = pf.millis() + limit_ms;
  uint64_t t0 = pf.micros();
  int r = lua_pcall(L_, nargs, 0, 0);
  wish_ = {};
  // Reading an answer leaves a lot behind. Lua would keep it until its next round; cleaning up when
  // the memory has grown by half keeps every package small. It counts as the package's own time.
  if (usage_.memory > clean_ + clean_ / 2 + 16384) { lua_gc(L_, LUA_GCCOLLECT); clean_ = usage_.memory; }
  uint32_t us = (uint32_t) (pf.micros() - t0);
  usage_.cpu_us += us;
  usage_.calls++;
  usage_.longest_us = std::max(usage_.longest_us, us);
  if (r == LUA_OK) return true;
  // The error may be any value; only read it when it is already a string (no allocation).
  error_ = r == LUA_ERRMEM ? "not enough memory" : lua_type(L_, -1) == LUA_TSTRING ? lua_tostring(L_, -1) : "unknown error";
  if (error_.size() > 300) error_.resize(300);
  lua_settop(L_, 0);
  usage_.errors++;
  // Full, and still full after cleaning up: it would only fail again and again. After five times it is stopped and starts afresh.
  if (r == LUA_ERRMEM) {
    lua_gc(L_, LUA_GCCOLLECT);
    clean_ = usage_.memory;
    full_ = usage_.memory > usage_.memory_limit / 4 * 3 ? full_ + 1 : 0;
    if (full_ >= 5) killed_ = true;
  }
  core_.log('E', manifest_.id, error_);
  return false;
}

// ---------------------------------------------------------------- what the code can use
int Script::setup_(lua_State *L) {
  static const luaL_Reg libs[] = {{"_G", luaopen_base}, {"table", luaopen_table}, {"string", luaopen_string},
                                  {"math", luaopen_math}, {"utf8", luaopen_utf8}};
  for (auto &l : libs) { luaL_requiref(L, l.name, l.func, 1); lua_pop(L, 1); }
  for (const char *n : {"dofile", "loadfile", "load", "collectgarbage", "warn"}) { lua_pushnil(L); lua_setglobal(L, n); }
  auto drop = [L](const char *lib, const char *fn) { lua_getglobal(L, lib); lua_pushnil(L); lua_setfield(L, -2, fn); lua_pop(L, 1); };
  drop("string", "dump");
  drop("table", "move");                               // loops in C, where the time limit cannot reach
  static const luaL_Reg base[] = {{"pcall", l_pcall_}, {"xpcall", l_xpcall_}, {"setmetatable", l_setmetatable_}, {"print", l_print_}};
  for (auto &f : base) lua_register(L, f.name, f.func);
  static const luaL_Reg api[] = {
      {"entity", l_entity_}, {"update", l_update_}, {"series", l_series_}, {"setting", l_setting_}, {"status", l_status_},
      {"http", l_http_}, {"modbus", l_modbus_}, {"connect", l_connect_}, {"send", l_send_}, {"disconnect", l_disconnect_}, {"listen", l_listen_}, {"webhook", l_webhook_}, {"bluetooth", l_bluetooth_}, {"offer", l_offer_}, {"base64", l_base64_}, {"hash", l_hash_}, {"aes", l_aes_}, {"random", l_random_}, {"every", l_every_}, {"after", l_after_}, {"cancel", l_cancel_}, {"now", l_now_}, {"time", l_time_},
      {"json_decode", l_json_decode_}, {"json_encode", l_json_encode_}, {"log", l_print_}, {"get", l_get_}, {"keep", l_keep_}, {"kept", l_kept_},
      {"get_series", l_get_series_}, {"set", l_set_}, {"on_change", l_on_change_}, {nullptr, nullptr}};
  luaL_newlib(L, api);
  lua_setglobal(L, "kopplo");
  auto *s = self_(L);
  // "t": text only, never bytecode
  if (luaL_loadbufferx(L, s->code_.data(), s->code_.size(), ("=" + s->manifest_.id).c_str(), "t") != LUA_OK) return lua_error(L);
  lua_call(L, 0, 0);
  return 0;
}

bool Script::start(std::string &err) {
  L_ = lua_newstate(&alloc_, this);
  if (!L_) { err = "not enough memory"; return false; }
  *static_cast<Script **>(lua_getextraspace(L_)) = this;
  lua_sethook(L_, &hook_, LUA_MASKCOUNT, HOOK_EVERY);
  lua_pushcfunction(L_, &setup_);
  bool ok = call_(0, START_MS);
  code_.clear();
  code_.shrink_to_fit();
  if (!ok) err = error_;
  return ok;
}

bool Script::check_syntax(Platform &pf, const std::string &code, std::string &err) {
  lua_State *L = lua_newstate([](void *ud, void *p, size_t, size_t n) -> void * {
    auto *pf = static_cast<Platform *>(ud);
    if (n) return pf->big_realloc(p, n);
    if (p) pf->big_free(p);
    return nullptr;
  }, &pf);
  if (!L) { err = "not enough memory"; return false; }
  bool ok = luaL_loadbufferx(L, code.data(), code.size(), "=main.lua", "t") == LUA_OK;
  if (!ok) err = lua_tostring(L, -1);
  lua_close(L);
  return ok;
}

// pcall and xpcall must not be able to catch the time limit.
int Script::l_pcall_(lua_State *L) {
  luaL_checkany(L, 1);
  lua_pushboolean(L, 1);
  lua_insert(L, 1);
  int r = lua_pcall(L, lua_gettop(L) - 2, LUA_MULTRET, 0);
  if (self_(L)->killed_) return luaL_error(L, "ran for too long");
  if (r != LUA_OK) { lua_pushboolean(L, 0); lua_pushvalue(L, -2); return 2; }
  return lua_gettop(L);
}
// The handler runs after the error has unwound, not on top of it: Lua would run it with the time
// check switched off, and a handler that never ends could then not be stopped.
int Script::l_xpcall_(lua_State *L) {
  int n = lua_gettop(L);
  luaL_checktype(L, 2, LUA_TFUNCTION);
  lua_pushboolean(L, 1);
  lua_pushvalue(L, 1);
  lua_rotate(L, 3, 2);                                 // f, handler, true, f, arguments
  int r = lua_pcall(L, n - 2, LUA_MULTRET, 0);
  if (self_(L)->killed_) return luaL_error(L, "ran for too long");
  if (r == LUA_OK) return lua_gettop(L) - 2;
  lua_pushboolean(L, 0);
  lua_pushvalue(L, 2);
  lua_pushvalue(L, -3);
  lua_call(L, 1, 1);
  return 2;
}
// Finalizers run with the time check switched off, so they are not allowed.
int Script::l_setmetatable_(lua_State *L) {
  luaL_checktype(L, 1, LUA_TTABLE);
  luaL_argexpected(L, lua_isnil(L, 2) || lua_istable(L, 2), 2, "nil or table");
  if (luaL_getmetafield(L, 1, "__metatable") != LUA_TNIL) return luaL_error(L, "cannot change a protected metatable");
  if (lua_istable(L, 2)) {
    lua_pushstring(L, "__gc");
    if (lua_rawget(L, 2) != LUA_TNIL) return luaL_error(L, "__gc is not available");
    lua_pop(L, 1);
  }
  lua_settop(L, 2);
  lua_setmetatable(L, 1);
  return 1;
}

int Script::l_print_(lua_State *L) {
  std::string s;
  for (int i = 1, n = lua_gettop(L); i <= n; i++) {
    size_t len;
    const char *p = luaL_tolstring(L, i, &len);
    if (i > 1) s += ' ';
    s.append(p, std::min<size_t>(len, 300));
    lua_pop(L, 1);
    if (s.size() > 300) { s.resize(300); break; }
  }
  self_(L)->core_.log('I', self_(L)->manifest_.id, s);
  return 0;
}

// ---------------------------------------------------------------- values in and out
static Value to_value(lua_State *L, int i) {
  switch (lua_type(L, i)) {
    case LUA_TNIL: case LUA_TNONE: return Value();
    case LUA_TNUMBER: return Value::number(lua_tonumber(L, i));
    case LUA_TBOOLEAN: return Value::boolean(lua_toboolean(L, i));
    case LUA_TSTRING: {
      size_t n;
      const char *p = lua_tolstring(L, i, &n);
      return Value::string(std::string(p, std::min<size_t>(n, 1024)));
    }
    default: luaL_error(L, "a value must be a number, text, true, false or nil"); return Value();
  }
}
static void push_value(lua_State *L, const Value &v) {
  switch (v.type) {
    case ValueType::Number: lua_pushnumber(L, v.num); break;
    case ValueType::Bool: lua_pushboolean(L, v.num != 0); break;
    case ValueType::Text: lua_pushlstring(L, v.text.data(), v.text.size()); break;
    default: lua_pushnil(L);
  }
}
static std::string field(lua_State *L, int t, const char *name, const char *def = "") {
  lua_getfield(L, t, name);
  size_t n = 0;
  const char *p = lua_type(L, -1) == LUA_TSTRING ? lua_tolstring(L, -1, &n) : nullptr;      // may hold any byte
  std::string s = p ? std::string(p, n) : def;
  lua_pop(L, 1);
  if (s.size() > 4096) luaL_error(L, "'%s' is too long", name);
  return s;
}

Entity &Script::own_entity_(lua_State *L, int arg) {
  Entity *e = core_.entities().find(manifest_.id + "." + luaL_checkstring(L, arg));
  if (!e) luaL_error(L, "no entity '%s'", lua_tostring(L, arg));
  return *e;
}

// kopplo.entity{key=, name=, device={id=, name=, model=, room=}, type=, unit=, class=, min=, max=, step=, options=, on_set=function(value) end}
int Script::l_entity_(lua_State *L) {
  auto *s = self_(L);
  luaL_checktype(L, 1, LUA_TTABLE);
  Entity e;
  e.package = s->manifest_.id;
  e.key = field(L, 1, "key");
  if (!valid_key(e.key)) return luaL_error(L, "invalid entity key '%s'", e.key.c_str());
  e.id = e.package + "." + e.key;
  e.name = field(L, 1, "name", e.key.c_str());
  e.type = field(L, 1, "type", "sensor");
  e.unit = field(L, 1, "unit");
  e.device_class = field(L, 1, "class");
  bool has_min = lua_getfield(L, 1, "min") == LUA_TNUMBER;
  e.min = lua_tonumber(L, -1);
  bool has_max = lua_getfield(L, 1, "max") == LUA_TNUMBER;
  e.max = lua_tonumber(L, -1);
  lua_getfield(L, 1, "step");
  e.step = lua_tonumber(L, -1);
  e.has_range = has_min && has_max;
  if (lua_getfield(L, 1, "options") == LUA_TTABLE) {
    int n = std::min<lua_Unsigned>(lua_rawlen(L, -1), 60);
    for (int i = 1; i <= n; i++) {
      lua_rawgeti(L, -1, i);
      e.options.push_back(luaL_checkstring(L, -1));
      lua_pop(L, 1);
    }
  }
  if (lua_getfield(L, 1, "device") == LUA_TTABLE) {
    int t = lua_gettop(L);
    Device d{e.package, field(L, t, "id"), field(L, t, "name"), field(L, t, "model"), field(L, t, "room").substr(0, 40)};
    if (!valid_key(d.key)) return luaL_error(L, "invalid device id '%s'", d.key.c_str());
    e.device = d.key;
    if (d.name.empty()) d.name = s->manifest_.name;
    s->core_.entities().add(std::move(d));
  }
  e.writable = lua_getfield(L, 1, "on_set") == LUA_TFUNCTION;
  std::string err, key = e.key;
  bool writable = e.writable;
  s->core_.touch();
  if (!s->core_.entities().add(std::move(e), err)) return luaL_error(L, "%s: %s", key.c_str(), err.c_str());
  if (writable) s->setters_[key] = luaL_ref(L, LUA_REGISTRYINDEX);
  return 0;
}

// kopplo.update(key, value)   nil = not available
int Script::l_update_(lua_State *L) {
  auto *s = self_(L);
  Entity &e = s->own_entity_(L, 1);
  s->core_.entities().update(e, to_value(L, 2), s->core_.platform().now());
  return 0;
}

// kopplo.series(key, {{start, end, value}, ...})   prices or a forecast, times in epoch seconds
int Script::l_series_(lua_State *L) {
  auto *s = self_(L);
  Entity &e = s->own_entity_(L, 1);
  luaL_checktype(L, 2, LUA_TTABLE);
  size_t n = lua_rawlen(L, 2);
  if (n > EntityStore::MAX_SERIES) return luaL_error(L, "too many periods");
  std::vector<Slot> v;
  v.reserve(n);
  for (size_t i = 1; i <= n; i++) {
    if (lua_rawgeti(L, 2, i) != LUA_TTABLE) return luaL_error(L, "a period must be {start, end, value}");
    lua_rawgeti(L, -1, 1);
    lua_rawgeti(L, -2, 2);
    lua_rawgeti(L, -3, 3);
    Slot x{(int64_t) luaL_checknumber(L, -3), (int64_t) luaL_checknumber(L, -2), (float) luaL_checknumber(L, -1)};
    if (x.end <= x.start || (!v.empty() && x.start < v.back().end)) return luaL_error(L, "the periods must follow each other");
    v.push_back(x);
    lua_pop(L, 4);
  }
  s->core_.entities().set_series(e, std::move(v));
  return 0;
}

int Script::l_setting_(lua_State *L) {
  auto *s = self_(L);
  const char *key = luaL_checkstring(L, 1);
  for (auto &d : s->manifest_.settings) {
    if (d.key != key) continue;
    auto it = s->settings_.find(d.key);
    push_value(L, it == s->settings_.end() ? d.fallback : it->second);
    return 1;
  }
  return luaL_error(L, "no setting '%s' in the manifest", key);
}

// kopplo.status() = all well. kopplo.status("No answer from %s", name) = a problem, shown to the
// owner. The text before filling in is what translations are looked up by.
int Script::l_status_(lua_State *L) {
  auto *s = self_(L);
  std::string t = s->core_.translate(s->manifest_.id, luaL_optstring(L, 1, "")), out;
  int arg = 2;
  for (size_t i = 0; i < t.size() && out.size() < 200; i++) {
    if (t[i] == '%' && i + 1 < t.size() && t[i + 1] == 's') {
      size_t n;
      const char *p = luaL_tolstring(L, arg++, &n);
      out.append(p, std::min<size_t>(n, 200));
      lua_pop(L, 1);
      i++;
    } else {
      out += t[i];
    }
  }
  if (out.size() > 200) out.resize(200);
  if (out == s->status_) return 0;
  s->status_ = out;
  if (out.empty()) s->core_.log('I', s->manifest_.id, "works again", true); else s->core_.log('W', s->manifest_.id, out);
  s->core_.touch();
  return 0;
}

// Another package's value: needs permission. Own values are always allowed.
static bool may(const Manifest &m, const std::string &id, bool control) {
  if (id.compare(0, m.id.size() + 1, m.id + ".") == 0) return true;
  return matches(m.permissions.control, id) || (!control && matches(m.permissions.read, id));
}
// kopplo.keep("key", text) stays after a restart; kopplo.kept("key") gives it back, or nil.
int Script::l_keep_(lua_State *L) {
  auto *s = self_(L);
  std::string key = luaL_checkstring(L, 1), value = luaL_optstring(L, 2, ""), err;
  uint32_t now = s->core_.platform().millis();
  if (!s->keeps_ || now - s->keeps_from_ > 3600000) { s->keeps_ = 0; s->keeps_from_ = now; }
  if (++s->keeps_ > 30) err = "at most 30 times an hour, the memory wears out";
  if (!err.empty() || !s->core_.keep(s->manifest_.id, key, value, err)) {
    lua_pushboolean(L, false);
    lua_pushstring(L, err.c_str());
    return 2;
  }
  lua_pushboolean(L, true);
  return 1;
}
int Script::l_kept_(lua_State *L) {
  auto *s = self_(L);
  std::string v = s->core_.kept(s->manifest_.id, luaL_checkstring(L, 1));
  if (v.empty()) lua_pushnil(L); else lua_pushlstring(L, v.data(), v.size());
  return 1;
}

int Script::l_get_(lua_State *L) {
  auto *s = self_(L);
  std::string id = luaL_checkstring(L, 1);
  if (!may(s->manifest_, id, false)) return luaL_error(L, "this package may not read %s", id.c_str());
  Entity *e = s->core_.entities().find(id);
  if (e) push_value(L, e->value); else lua_pushnil(L);
  return 1;
}
int Script::l_get_series_(lua_State *L) {
  auto *s = self_(L);
  std::string id = luaL_checkstring(L, 1);
  if (!may(s->manifest_, id, false)) return luaL_error(L, "this package may not read %s", id.c_str());
  Entity *e = s->core_.entities().find(id);
  lua_createtable(L, e ? e->series.size() : 0, 0);
  for (size_t i = 0; e && i < e->series.size(); i++) {
    lua_createtable(L, 3, 0);
    lua_pushinteger(L, e->series[i].start);
    lua_rawseti(L, -2, 1);
    lua_pushinteger(L, e->series[i].end);
    lua_rawseti(L, -2, 2);
    lua_pushnumber(L, e->series[i].value);
    lua_rawseti(L, -2, 3);
    lua_rawseti(L, -2, i + 1);
  }
  return 1;
}
// kopplo.set(id, value) -> true, or false and why
int Script::l_set_(lua_State *L) {
  auto *s = self_(L);
  std::string id = luaL_checkstring(L, 1), err;
  Value v = to_value(L, 2);
  if (!may(s->manifest_, id, true)) return luaL_error(L, "this package may not control %s", id.c_str());
  bool ok = s->core_.set_value(id, v, s->manifest_.id, err);
  lua_pushboolean(L, ok);
  if (ok) return 1;
  lua_pushlstring(L, err.data(), err.size());
  return 2;
}
int Script::l_on_change_(lua_State *L) {
  auto *s = self_(L);
  std::string id = luaL_checkstring(L, 1);
  luaL_checktype(L, 2, LUA_TFUNCTION);
  if (!may(s->manifest_, id, false)) return luaL_error(L, "this package may not read %s", id.c_str());
  if (s->watches_.size() >= 32) return luaL_error(L, "too many on_change");
  lua_settop(L, 2);
  s->watches_.push_back({id, luaL_ref(L, LUA_REGISTRYINDEX)});
  return 0;
}

// ---------------------------------------------------------------- time
int Script::add_timer_(lua_State *L, bool repeat) {
  double sec = luaL_checknumber(L, 1);
  luaL_checktype(L, 2, LUA_TFUNCTION);
  if (!(sec >= (repeat ? 1 : 0) && sec <= 7 * 86400)) return luaL_error(L, "the time must be 1 second to 7 days");
  if (timers_.size() >= (size_t) MAX_TIMERS) return luaL_error(L, "too many timers");
  lua_settop(L, 2);
  int ref = luaL_ref(L, LUA_REGISTRYINDEX);
  uint32_t ms = (uint32_t) (sec * 1000);
  timers_.push_back({next_timer_, ref, core_.platform().millis() + ms, repeat ? ms : 0, repeat ? Wish{} : next_wish_()});
  lua_pushinteger(L, next_timer_++);
  return 1;
}
int Script::l_every_(lua_State *L) { return self_(L)->add_timer_(L, true); }
int Script::l_after_(lua_State *L) { return self_(L)->add_timer_(L, false); }
int Script::l_cancel_(lua_State *L) {
  auto *s = self_(L);
  int id = (int) luaL_checkinteger(L, 1);
  for (auto it = s->timers_.begin(); it != s->timers_.end(); ++it) {
    if (it->id != id) continue;
    luaL_unref(L, LUA_REGISTRYINDEX, it->ref);
    s->timers_.erase(it);
    break;
  }
  return 0;
}
int Script::l_now_(lua_State *L) {
  int64_t t = self_(L)->core_.platform().now();
  if (t > 0) lua_pushinteger(L, t); else lua_pushnil(L);   // nil until the clock is set
  return 1;
}
// kopplo.time([epoch]) -> {year, month, day, hour, min, sec, wday (1 = Monday), midnight, tomorrow}
int Script::l_time_(lua_State *L) {
  int64_t now = self_(L)->core_.platform().now();
  time_t t = (time_t) luaL_optnumber(L, 1, (lua_Number) now);
  if (t <= 0) { lua_pushnil(L); return 1; }
  struct tm lt;
  localtime_r(&t, &lt);
  auto day = [&lt](int add) {                          // right also on 23 and 25 hour days
    struct tm m = {};
    m.tm_year = lt.tm_year; m.tm_mon = lt.tm_mon; m.tm_mday = lt.tm_mday + add; m.tm_isdst = -1;
    return (lua_Integer) mktime(&m);
  };
  lua_createtable(L, 0, 9);
  auto put = [L](const char *k, lua_Integer v) { lua_pushinteger(L, v); lua_setfield(L, -2, k); };
  put("year", lt.tm_year + 1900); put("month", lt.tm_mon + 1); put("day", lt.tm_mday);
  put("hour", lt.tm_hour); put("min", lt.tm_min); put("sec", lt.tm_sec);
  put("wday", lt.tm_wday == 0 ? 7 : lt.tm_wday);
  put("midnight", day(0)); put("tomorrow", day(1));
  return 1;
}

void Script::run_due() {
  uint32_t now = core_.platform().millis();
  for (size_t i = 0; i < late_.size() && !killed_;) {
    if ((int32_t) (now - late_[i].due) < 0) { i++; continue; }
    auto tell = std::move(late_[i].tell);              // it may ask again, which adds one
    late_.erase(late_.begin() + i);
    tell();
  }
  std::vector<int> due;
  for (auto &t : timers_) if ((int32_t) (now - t.due) >= 0) due.push_back(t.id);
  for (int id : due) {
    if (killed_) return;
    auto it = std::find_if(timers_.begin(), timers_.end(), [id](const Timer &t) { return t.id == id; });
    if (it == timers_.end()) continue;                 // cancelled by an earlier one
    lua_rawgeti(L_, LUA_REGISTRYINDEX, it->ref);
    wish_ = it->wish;
    if (it->every) {
      it->due = now + it->every;
    } else {
      luaL_unref(L_, LUA_REGISTRYINDEX, it->ref);
      timers_.erase(it);
    }
    call_(0, CALL_MS);
  }
}
uint32_t Script::next_due_ms() const {
  uint32_t now = core_.platform().millis(), best = 60000;
  for (auto &t : timers_) best = std::min<uint32_t>(best, std::max<int32_t>(0, (int32_t) (t.due - now)));
  for (auto &t : late_) best = std::min<uint32_t>(best, std::max<int32_t>(0, (int32_t) (t.due - now)));
  return best;
}
bool Script::refuse_(std::function<void()> tell) {
  if (late_.size() >= MAX_LATE) return false;
  late_.push_back({core_.platform().millis() + 1000, std::move(tell)});
  return true;
}

// ---------------------------------------------------------------- network
// kopplo.http({url=, method=, headers=, body=, timeout=, max_body=, keep={"set-cookie"}}, function(res) end)
// res.status (0 = no answer), res.body, res.error, and res.headers with those of `keep`
int Script::l_http_(lua_State *L) {
  auto *s = self_(L);
  luaL_checktype(L, 1, LUA_TTABLE);
  luaL_checktype(L, 2, LUA_TFUNCTION);
  HttpRequest r;
  r.url = field(L, 1, "url");
  r.method = field(L, 1, "method", "GET");
  std::string err;
  if (r.url.size() > 1000) return luaL_error(L, "the address is too long");
  if (!url_allowed(r.url, s->manifest_.permissions, err)) return luaL_error(L, "%s", err.c_str());
  if (r.method != "GET" && r.method != "POST" && r.method != "PUT" && r.method != "PATCH" && r.method != "DELETE") return luaL_error(L, "unknown method");
  if (lua_getfield(L, 1, "headers") == LUA_TTABLE) {
    lua_pushnil(L);
    while (lua_next(L, -2)) {
      if (lua_type(L, -2) != LUA_TSTRING || lua_type(L, -1) != LUA_TSTRING) return luaL_error(L, "headers must be texts");
      std::string k = lua_tostring(L, -2), v = lua_tostring(L, -1);
      if (k.empty() || k.size() + v.size() > 4096 || r.headers.size() >= 16 || (k + v).find_first_of("\r\n") != std::string::npos)
        return luaL_error(L, "invalid header");
      r.headers[k] = v;
      lua_pop(L, 1);
    }
  }
  if (lua_getfield(L, 1, "body") == LUA_TSTRING) {
    size_t n;
    const char *p = lua_tolstring(L, -1, &n);
    if (n > 32768) return luaL_error(L, "the body is too long");
    r.body.assign(p, n);
  }
  if (lua_getfield(L, 1, "keep") == LUA_TTABLE)
    for (int i = 1; i <= 4 && lua_rawgeti(L, -1, i) == LUA_TSTRING; i++, lua_pop(L, 1)) r.keep[lua_tostring(L, -1)];
  lua_settop(L, 2);
  lua_getfield(L, 1, "own_certificate");
  r.own_certificate = lua_toboolean(L, -1);
  if (r.own_certificate && lane_of(r.url).find_first_not_of("0123456789.:") != std::string::npos) return luaL_error(L, "own_certificate is only for devices at home");
  if (lua_getfield(L, 1, "timeout") == LUA_TNUMBER) r.timeout_ms = (uint32_t) (std::min(60.0, std::max(1.0, (double) lua_tonumber(L, -1))) * 1000);
  if (lua_getfield(L, 1, "max_body") == LUA_TNUMBER) r.max_body = (size_t) std::min(524288.0, std::max(256.0, (double) lua_tonumber(L, -1)));

  uint32_t now = s->core_.platform().millis();
  while (!s->http_times_.empty() && now - s->http_times_.front() > 60000) s->http_times_.pop_front();
  r.urgent = s->wish_.left > 0;
  const int more = r.urgent ? EXTRA : 0;
  // A device at home may be asked more often than a service on the internet: a speaker needs several questions for one look.
  const bool home = lane_of(r.url).find_first_not_of("0123456789.:") == std::string::npos;
  if (s->http_open_ >= MAX_HTTP + more || s->http_times_.size() >= (size_t) (HTTP_PER_MINUTE * (home ? 3 : 1) + 5 * more)) {
    lua_settop(L, 2);
    const int ref = luaL_ref(L, LUA_REGISTRYINDEX);
    const Wish wish = s->next_wish_();
    const std::string key = r.method == "GET" ? "" : wish.key;
    s->http_open_++;                                   // on_http counts it down
    if (s->refuse_([s, ref, wish, key, now] {
      HttpResponse none;
      none.error = CROWDED;
      s->core_.answered(s->manifest_.id, s->generation_, key, none.error, now);
      s->on_http(ref, none, wish);
    })) return 0;
    s->http_open_--;
    luaL_unref(L, LUA_REGISTRYINDEX, ref);
    return luaL_error(L, CROWDED);
  }
  lua_settop(L, 2);
  int ref = luaL_ref(L, LUA_REGISTRYINDEX);
  s->http_times_.push_back(now);
  s->http_open_++;
  s->usage_.http_requests++;
  // The answer finds the package by id and generation: it may be gone or restarted by then.
  Core *core = &s->core_;
  std::string id = s->manifest_.id;
  uint32_t gen = s->generation_;
  // Without what stands after the question mark: that can be a password.
  std::string what = core->detailed(id) ? r.method + " " + r.url.substr(0, r.url.find('?')) : "";
  const bool write = r.method != "GET";
  const Wish wish = s->next_wish_();
  core->platform().http(std::move(r), [core, id, gen, ref, what, now, write, wish](HttpResponse res) {
    auto shared = std::make_shared<HttpResponse>(std::move(res));
    core->post([core, id, gen, ref, shared, what, now, write, wish]() {
      // 401 is how a service says that the key it gave is too old: part of the routine.
      const bool well = shared->status && (shared->status < 400 || shared->status == 401);
      core->answered(id, gen, write ? wish.key : "", well ? "" : shared->status ? "HTTP " + std::to_string(shared->status) : shared->error.empty() ? "no answer" : shared->error, now);
      if (!what.empty()) core->detail(id, what + " -> " + (shared->error.empty() ? std::to_string(shared->status) + ", " + std::to_string(shared->body.size()) + " bytes" : shared->error) + ", " + std::to_string(core->platform().millis() - now) + " ms");
      if (Script *x = core->script(id, gen)) x->on_http(ref, *shared, wish);
    });
  });
  return 0;
}

void Script::on_http(int ref, const HttpResponse &res, const Wish &wish) {
  wish_ = wish;
  http_open_--;
  // Making the table can run out of the package's memory, so it happens inside a protected call.
  struct Arg { int ref; const HttpResponse *res; } arg{ref, &res};
  lua_pushcfunction(L_, [](lua_State *L) -> int {
    auto *a = static_cast<Arg *>(lua_touserdata(L, 1));
    lua_rawgeti(L, LUA_REGISTRYINDEX, a->ref);
    luaL_unref(L, LUA_REGISTRYINDEX, a->ref);
    lua_createtable(L, 0, 3);
    lua_pushinteger(L, a->res->status);
    lua_setfield(L, -2, "status");
    lua_pushlstring(L, a->res->body.data(), a->res->body.size());
    lua_setfield(L, -2, "body");
    if (!a->res->error.empty()) { lua_pushstring(L, a->res->error.c_str()); lua_setfield(L, -2, "error"); }
    if (!a->res->headers.empty()) {
      lua_newtable(L);
      for (auto &h : a->res->headers) { lua_pushlstring(L, h.second.data(), h.second.size()); lua_setfield(L, -2, h.first.c_str()); }
      lua_setfield(L, -2, "headers");
    }
    lua_call(L, 1, 0);
    return 0;
  });
  lua_pushlightuserdata(L_, &arg);
  call_(1, CALL_MS);
}

static bool from_base64(const std::string &s, std::string &out) {
  uint32_t v = 0;
  int bits = 0;
  for (size_t i = 0; i < s.size(); i++) {
    const char c = s[i];
    if (c == '=' && i + 2 >= s.size()) break;
    const int d = c >= 'A' && c <= 'Z' ? c - 'A' : c >= 'a' && c <= 'z' ? c - 'a' + 26 : c >= '0' && c <= '9' ? c - '0' + 52 : c == '+' ? 62 : c == '/' ? 63 : -1;
    if (d < 0) return false;
    v = v << 6 | (uint32_t) d;
    if ((bits += 6) >= 8) out += (char) (v >> (bits -= 8));
  }
  return true;
}

// Many devices want what they are told signed or locked in one of these old ways.
int Script::l_hash_(lua_State *L) {                    // kopplo.hash("sha256", data, [key], ["hex"]) -> bytes, or as text
  size_t n, k;
  const char *kind = luaL_checkstring(L, 1), *p = luaL_checklstring(L, 2, &n), *key = luaL_optlstring(L, 3, "", &k);
  if (n > 65536 || k > 1024) return luaL_error(L, "the text is too long");
  std::string out = self_(L)->core_.platform().hash(kind, std::string(p, n), std::string(key, k));
  if (out.empty()) return luaL_error(L, "the kind must be md5, sha1 or sha256");
  if (std::string(luaL_optstring(L, 4, "")) == "hex") {          // as text, the way most devices want it
    std::string text;
    for (const unsigned char c : out) { text += "0123456789abcdef"[c >> 4]; text += "0123456789abcdef"[c & 15]; }
    out.swap(text);
  }
  lua_pushlstring(L, out.data(), out.size());
  return 1;
}
int Script::l_aes_(lua_State *L) {                     // kopplo.aes({mode=, key=, iv=, also=, open=, pad=}, data) -> bytes, or nil
  luaL_checktype(L, 1, LUA_TTABLE);
  size_t n;
  const char *p = luaL_checklstring(L, 2, &n);
  if (n > 65536) return luaL_error(L, "the text is too long");
  const std::string mode = field(L, 1, "mode", "cbc"), key = field(L, 1, "key"), iv = field(L, 1, "iv"), also = field(L, 1, "also");
  lua_getfield(L, 1, "open");
  const bool open = lua_toboolean(L, -1);
  lua_getfield(L, 1, "pad");                           // PKCS#7
  const bool pad = lua_toboolean(L, -1), blocks = mode == "ecb" || mode == "cbc";
  if (!blocks && mode != "ctr" && mode != "gcm") return luaL_error(L, "mode must be ecb, cbc, ctr or gcm");
  if (key.size() != 16 && key.size() != 32) return luaL_error(L, "the key must be 16 or 32 bytes");
  if (iv.size() != (mode == "ecb" ? 0u : mode == "gcm" ? 12u : 16u)) return luaL_error(L, "wrong length of iv");
  std::string text(p, n);
  if (pad && !open) { const size_t more = 16 - n % 16; text.append(more, (char) more); }
  if (blocks && text.size() % 16) { if (open) return 0; return luaL_error(L, "the length must be a multiple of 16"); }
  if (!self_(L)->core_.platform().aes(mode, !open, key, iv, also, text)) return 0;
  if (pad && open) {
    const size_t more = text.empty() ? 0 : (unsigned char) text.back();
    if (more < 1 || more > 16 || more > text.size()) return 0;
    text.resize(text.size() - more);
  }
  lua_pushlstring(L, text.data(), text.size());
  return 1;
}
int Script::l_random_(lua_State *L) {                  // that many bytes nobody can guess
  const lua_Integer n = luaL_checkinteger(L, 1);
  if (n < 1 || n > 256) return luaL_error(L, "1 to 256 bytes");
  std::string s((size_t) n, '\0');
  self_(L)->core_.platform().random(&s[0], s.size());
  lua_pushlstring(L, s.data(), s.size());
  return 1;
}

int Script::l_base64_(lua_State *L) {
  static const char d[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
  size_t n;
  auto *p = reinterpret_cast<const unsigned char *>(luaL_checklstring(L, 1, &n));
  if (n > 8192) return luaL_error(L, "the text is too long");
  std::string o;
  if (lua_toboolean(L, 2)) {                                    // base64(text, true): back again, or nil
    if (from_base64(std::string(reinterpret_cast<const char *>(p), n), o)) lua_pushlstring(L, o.data(), o.size());
    else lua_pushnil(L);
    return 1;
  }
  for (size_t i = 0; i < n; i += 3) {
    uint32_t v = p[i] << 16 | (i + 1 < n ? p[i + 1] << 8 : 0) | (i + 2 < n ? p[i + 2] : 0);
    o += d[v >> 18];
    o += d[v >> 12 & 63];
    o += i + 1 < n ? d[v >> 6 & 63] : '=';
    o += i + 2 < n ? d[v & 63] : '=';
  }
  lua_pushlstring(L, o.data(), o.size());
  return 1;
}

// kopplo.modbus({host=, port=, unit=, input=, bits=, start=, count=, write=, timeout=, settle=, pause=, rtu=}, function(res) end)
// res.data: the registers as text, for string.unpack; res.error when it did not work
int Script::l_modbus_(lua_State *L) {
  auto *s = self_(L);
  luaL_checktype(L, 1, LUA_TTABLE);
  if (!lua_isnoneornil(L, 2)) luaL_checktype(L, 2, LUA_TFUNCTION);
  auto number = [L](const char *key, int fallback, int min, int max) {
    int t = lua_getfield(L, 1, key), ok = 1;
    lua_Integer v = t == LUA_TNIL ? fallback : lua_tointegerx(L, -1, &ok);
    lua_pop(L, 1);
    if (!ok || v < min || v > max) luaL_error(L, "%s must be a whole number from %d to %d", key, min, max);
    return (int) v;
  };
  ModbusRequest r;
  r.port = (uint16_t) number("port", 502, 1, 65535);
  r.unit = (uint8_t) number("unit", 1, 0, 255);
  r.start = (uint16_t) number("start", 0, 0, 65535);
  r.count = (uint16_t) number("count", 1, 1, 125);
  r.timeout_ms = number("timeout", 5, 1, 20) * 1000;
  r.settle_ms = number("settle", 0, 0, 5) * 1000;
  r.pause_ms = number("pause", 0, 0, 1000);
  lua_getfield(L, 1, "rtu");
  r.rtu = lua_toboolean(L, -1);
  lua_getfield(L, 1, "input");
  r.function = lua_toboolean(L, -1) ? 4 : 3;
  std::string bits = field(L, 1, "bits");              // "coil" or "input": single bits, eight in each byte of the answer
  if (!bits.empty()) r.function = bits == "input" ? 2 : 1;
  if (lua_getfield(L, 1, "write") == LUA_TTABLE) {     // a list of whole numbers, 0 to 65535
    size_t n = lua_rawlen(L, -1);
    if (n < 1 || n > 100) return luaL_error(L, "write needs 1 to 100 values");
    for (size_t i = 1; i <= n; i++) {
      lua_rawgeti(L, -1, (lua_Integer) i);
      int ok = 0;
      lua_Integer v = lua_tointegerx(L, -1, &ok);
      if (!ok || v < -32768 || v > 65535) return luaL_error(L, "a register holds -32768 to 65535");
      r.values.push_back((uint16_t) v);
      lua_pop(L, 1);
    }
    lua_getfield(L, 1, "many");                        // some devices only know the function for several registers
    bool many = n > 1 || lua_toboolean(L, -1);
    r.function = r.function == 1 ? (many ? 15 : 5) : many ? 16 : 6;
  }
  r.host = field(L, 1, "host");
  std::string err;
  if (!url_allowed("http://" + r.host + "/", s->manifest_.permissions, err)) return luaL_error(L, "%s", err.c_str());
  if (r.host.find_first_not_of("0123456789.") != std::string::npos) return luaL_error(L, "the address must be like 192.168.1.20");
  r.urgent = s->wish_.left > 0;
  if (s->modbus_open_ >= MAX_MODBUS + (r.urgent ? EXTRA : 0)) {
    lua_settop(L, 2);
    const int ref = luaL_ref(L, LUA_REGISTRYINDEX);
    const Wish wish = s->next_wish_();
    const std::string key = r.values.empty() ? "" : wish.key;
    const uint32_t now = s->core_.platform().millis();
    s->modbus_open_++;
    if (s->refuse_([s, ref, wish, key, now] {
      ModbusResponse none;
      none.error = CROWDED;
      s->core_.answered(s->manifest_.id, s->generation_, key, none.error, now);
      s->on_modbus(ref, none, wish);
    })) return 0;
    s->modbus_open_--;
    luaL_unref(L, LUA_REGISTRYINDEX, ref);
    return luaL_error(L, CROWDED);
  }
  lua_settop(L, 2);
  int ref = luaL_ref(L, LUA_REGISTRYINDEX);
  s->modbus_open_++;
  s->usage_.http_requests++;
  Core *core = &s->core_;
  std::string id = s->manifest_.id;
  uint32_t gen = s->generation_;
  const uint32_t now = core->platform().millis();
  std::string what = core->detailed(id) ? "Modbus " + r.host + " unit " + std::to_string(r.unit) + (r.values.empty() ? ", read " : ", write ") + std::to_string(r.start) + " x " + std::to_string(r.values.empty() ? r.count : r.values.size()) : "";
  const bool write = !r.values.empty();
  const Wish wish = s->next_wish_();
  core->platform().modbus(std::move(r), [core, id, gen, ref, what, now, write, wish](ModbusResponse res) {
    auto shared = std::make_shared<ModbusResponse>(std::move(res));
    core->post([core, id, gen, ref, shared, what, now, write, wish]() {
      core->answered(id, gen, write ? wish.key : "", shared->error, now);
      if (!what.empty()) core->detail(id, what + " -> " + (shared->error.empty() ? std::to_string(shared->data.size()) + " bytes" : shared->error) + ", " + std::to_string(core->platform().millis() - now) + " ms");
      if (Script *x = core->script(id, gen)) x->on_modbus(ref, *shared, wish);
    });
  });
  return 0;
}

void Script::on_modbus(int ref, const ModbusResponse &res, const Wish &wish) {
  modbus_open_--;
  if (ref == LUA_REFNIL) return;
  struct Arg { int ref; const ModbusResponse *res; } arg{ref, &res};
  lua_pushcfunction(L_, [](lua_State *L) -> int {
    auto *a = static_cast<Arg *>(lua_touserdata(L, 1));
    lua_rawgeti(L, LUA_REGISTRYINDEX, a->ref);
    luaL_unref(L, LUA_REGISTRYINDEX, a->ref);
    lua_createtable(L, 0, 2);
    if (a->res->error.empty()) lua_pushlstring(L, a->res->data.data(), a->res->data.size()); else lua_pushstring(L, a->res->error.c_str());
    lua_setfield(L, -2, a->res->error.empty() ? "data" : "error");
    if (a->res->exception) { lua_pushinteger(L, a->res->exception); lua_setfield(L, -2, "exception"); }
    lua_call(L, 1, 0);
    return 0;
  });
  lua_pushlightuserdata(L_, &arg);
  wish_ = wish;
  call_(1, CALL_MS);
}

static bool plain(const std::string &s) {              // nothing that ends a line of HTTP
  return s.size() <= 200 && std::all_of(s.begin(), s.end(), [](unsigned char c) { return c > 32 && c < 127; });
}
// kopplo.connect({host=, port=, esphome=, key=, udp=, websocket=, protocol=}, function(event, data, type) end) -> number
// event: "open", "data" or "closed", then with the reason as data. A closed connection is not opened again by itself.
int Script::l_connect_(lua_State *L) {
  auto *s = self_(L);
  luaL_checktype(L, 1, LUA_TTABLE);
  luaL_checktype(L, 2, LUA_TFUNCTION);
  LinkRequest r;
  lua_getfield(L, 1, "esphome");
  r.esphome = lua_toboolean(L, -1);
  int ok = 1;
  lua_Integer port = lua_getfield(L, 1, "port") == LUA_TNIL && r.esphome ? 6053 : lua_tointegerx(L, -1, &ok);
  if (!ok || port < 1 || port > 65535) return luaL_error(L, "port must be a whole number from 1 to 65535");
  r.port = (uint16_t) port;
  r.host = field(L, 1, "host");
  lua_getfield(L, 1, "udp");
  r.udp = lua_toboolean(L, -1);
  r.path = field(L, 1, "websocket");
  r.websocket = !r.path.empty();
  r.protocol = field(L, 1, "protocol");
  if (r.websocket && (r.path[0] != '/' || !plain(r.path) || !plain(r.protocol))) return luaL_error(L, "websocket must be a path such as /ws");
  if (r.esphome + r.udp + r.websocket > 1) return luaL_error(L, "choose one of esphome, udp and websocket");
  std::string err, key = field(L, 1, "key");
  if (!url_allowed("http://" + r.host + "/", s->manifest_.permissions, err)) return luaL_error(L, "%s", err.c_str());
  if (r.host.find_first_not_of("0123456789.") != std::string::npos) return luaL_error(L, "the address must be like 192.168.1.20");
  if (!key.empty() && (!from_base64(key, r.key) || r.key.size() != 32)) return luaL_error(L, "the encryption key must be 44 characters, as ESPHome shows it");
  if (std::count_if(s->plugs_.begin(), s->plugs_.end(), [](auto &p) { return !p.second.from; }) >= MAX_LINKS) return luaL_error(L, "too many connections");
  Core *core = &s->core_;
  const std::string id = s->manifest_.id;
  const uint32_t gen = s->generation_;
  const int slot = ++s->next_plug_;
  const int link = core->platform().link_open(std::move(r), [core, id, gen, slot](int, LinkEvent event, int type, std::string data) {
    auto shared = std::make_shared<std::string>(std::move(data));
    core->post([core, id, gen, slot, event, type, shared]() {
      if (Script *x = core->script(id, gen)) x->on_link(slot, event, type, *shared);
    });
  });
  if (!link && !s->refuse_([s, slot] { s->on_link(slot, LinkEvent::Closed, 0, "too many connections"); })) return luaL_error(L, "too many connections");
  lua_settop(L, 2);
  s->plugs_[slot] = {link, luaL_ref(L, LUA_REGISTRYINDEX), 0};
  s->usage_.http_requests++;
  lua_pushinteger(L, slot);
  return 1;
}

int Script::l_send_(lua_State *L) {                    // kopplo.send(number, data, type) -> true or false
  auto *s = self_(L);
  auto it = s->plugs_.find((int) luaL_checkinteger(L, 1));
  size_t n;
  const char *p = luaL_checklstring(L, 2, &n);
  const lua_Integer type = luaL_optinteger(L, 3, 0);
  if (n > 16384 || type < 0 || type > 65535) return luaL_error(L, "the message is too long");
  lua_pushboolean(L, it != s->plugs_.end() && s->core_.platform().link_send(it->second.link, (int) type, std::string(p, n)));
  return 1;
}

int Script::l_disconnect_(lua_State *L) {              // kopplo.disconnect(number), without a "closed" afterwards
  auto *s = self_(L);
  auto it = s->plugs_.find((int) luaL_checkinteger(L, 1));
  if (it == s->plugs_.end()) return 0;
  const int slot = it->first;
  s->core_.platform().link_close(it->second.link);
  if (!it->second.from) luaL_unref(L, LUA_REGISTRYINDEX, it->second.ref);
  s->plugs_.erase(it);
  for (auto p = s->plugs_.begin(); p != s->plugs_.end();) p = p->second.from == slot ? s->plugs_.erase(p) : std::next(p);      // and its visitors
  return 0;
}

// kopplo.listen({port=, websocket=true, protocol=}, function(number, event, data, type) end) -> number
// For devices that call the hub. Each visitor has a number of its own; "open" brings "path\naddress\nauthorization".
int Script::l_listen_(lua_State *L) {
  auto *s = self_(L);
  luaL_checktype(L, 1, LUA_TTABLE);
  luaL_checktype(L, 2, LUA_TFUNCTION);
  LinkRequest r;
  r.listen = true;
  int ok = 0;
  lua_getfield(L, 1, "port");
  const lua_Integer port = lua_tointegerx(L, -1, &ok);
  if (!ok || port < 1024 || port > 65535) return luaL_error(L, "port must be a whole number from 1024 to 65535");
  r.port = (uint16_t) port;
  lua_getfield(L, 1, "websocket");
  r.websocket = lua_toboolean(L, -1);
  r.protocol = field(L, 1, "protocol");
  if (!plain(r.protocol)) return luaL_error(L, "invalid protocol");
  if (!s->manifest_.permissions.lan) return luaL_error(L, "needs the permission lan");
  if (s->plugs_.size() >= MAX_LINKS) return luaL_error(L, "too many connections");
  Core *core = &s->core_;
  const std::string id = s->manifest_.id;
  const uint32_t gen = s->generation_;
  const int slot = ++s->next_plug_;
  const int link = core->platform().link_open(std::move(r), [core, id, gen, slot](int link, LinkEvent event, int type, std::string data) {
    auto shared = std::make_shared<std::string>(std::move(data));
    core->post([core, id, gen, slot, link, event, type, shared]() {
      if (Script *x = core->script(id, gen)) x->on_visit(slot, link, event, type, *shared);
    });
  });
  if (!link) return luaL_error(L, "too many connections");
  lua_settop(L, 2);
  s->plugs_[slot] = {link, luaL_ref(L, LUA_REGISTRYINDEX), 0};
  lua_pushinteger(L, slot);
  return 1;
}

void Script::on_visit(int slot, int link, LinkEvent event, int type, const std::string &data) {
  auto it = plugs_.find(slot);
  if (it == plugs_.end()) return;
  const int ref = it->second.ref;
  int number = slot;                                   // the port itself: it cannot be used
  if (it->second.link != link) {
    if (event == LinkEvent::Open) plugs_[number = ++next_plug_] = {link, ref, slot};
    else {
      auto v = std::find_if(plugs_.begin(), plugs_.end(), [&](auto &p) { return p.second.link == link; });
      if (v == plugs_.end()) return;                   // the package has ended it
      number = v->first;
      if (event == LinkEvent::Closed) plugs_.erase(v);
    }
  } else if (event == LinkEvent::Closed) plugs_.erase(it);
  struct Arg { int ref, number; LinkEvent event; int type; const std::string *data; } arg{ref, number, event, type, &data};
  lua_pushcfunction(L_, [](lua_State *L) -> int {
    auto *a = static_cast<Arg *>(lua_touserdata(L, 1));
    lua_rawgeti(L, LUA_REGISTRYINDEX, a->ref);
    lua_pushinteger(L, a->number);
    lua_pushstring(L, a->event == LinkEvent::Open ? "open" : a->event == LinkEvent::Data ? "data" : "closed");
    lua_pushlstring(L, a->data->data(), a->data->size());
    lua_pushinteger(L, a->type);
    lua_call(L, 4, 0);
    return 0;
  });
  lua_pushlightuserdata(L_, &arg);
  call_(1, CALL_MS);
}

// kopplo.webhook(function(body, query, method) end) -> "/api/hook/<package>/<secret>", the hub's own address for this
// package. It stays the same after a restart, and the owner sees it on the package's card.
int Script::l_webhook_(lua_State *L) {
  auto *s = self_(L);
  luaL_checktype(L, 1, LUA_TFUNCTION);
  if (s->hook_ref_) return luaL_error(L, "there is one already");
  std::string secret = s->core_.kept(s->manifest_.id, "_webhook"), err;
  if (secret.size() != 32) {
    uint8_t raw[16];
    s->core_.platform().random(raw, sizeof(raw));
    secret.clear();
    for (uint8_t b : raw) { char x[3]; snprintf(x, sizeof(x), "%02x", b); secret += x; }
    if (!s->core_.keep(s->manifest_.id, "_webhook", secret, err)) return luaL_error(L, "%s", err.c_str());
  }
  s->own_key_ = secret;
  lua_settop(L, 1);
  s->hook_ref_ = luaL_ref(L, LUA_REGISTRYINDEX);
  s->core_.touch();
  lua_pushstring(L, ("/api/hook/" + s->manifest_.id + "/" + secret).c_str());
  return 1;
}

// kopplo.bluetooth({services = {0xFCD2}, companies = {0x0499}}, function(ad) end), ad = {address, name, rssi, service or company, data}
// ad is nil when this hub cannot hear Bluetooth.
int Script::l_bluetooth_(lua_State *L) {
  auto *s = self_(L);
  luaL_checktype(L, 1, LUA_TTABLE);
  luaL_checktype(L, 2, LUA_TFUNCTION);
  if (!s->manifest_.permissions.bluetooth) return luaL_error(L, "needs the permission bluetooth");
  if (s->ble_ref_) return luaL_error(L, "listens already");
  for (int i = 0; i < 2; i++) {
    if (lua_getfield(L, 1, i ? "companies" : "services") == LUA_TTABLE)
      for (lua_Integer k = 1; k <= 20 && lua_rawgeti(L, 3, k) == LUA_TNUMBER; k++) { (i ? s->companies_ : s->services_).insert((uint16_t) lua_tointeger(L, -1)); lua_settop(L, 3); }
    lua_settop(L, 2);
  }
  if (s->services_.empty() && s->companies_.empty()) return luaL_error(L, "say which services or companies to listen for");
  s->ble_ref_ = luaL_ref(L, LUA_REGISTRYINDEX);
  s->core_.listen_again();
  return 0;
}

void Script::on_ble(const Advert *a) {
  if (!ble_ref_) return;
  struct Arg { int ref; const Advert *a; } arg{ble_ref_, a};
  lua_pushcfunction(L_, [](lua_State *L) -> int {
    auto *x = static_cast<Arg *>(lua_touserdata(L, 1));
    lua_rawgeti(L, LUA_REGISTRYINDEX, x->ref);
    if (const Advert *a = x->a) {
      lua_createtable(L, 0, 5);
      auto text = [L](const char *k, const std::string &v) { lua_pushlstring(L, v.data(), v.size()); lua_setfield(L, -2, k); };
      text("address", a->address);
      if (!a->name.empty()) text("name", a->name);
      text("data", a->data);
      lua_pushinteger(L, a->rssi);
      lua_setfield(L, -2, "rssi");
      lua_pushinteger(L, a->id);
      lua_setfield(L, -2, a->company ? "company" : "service");
    } else lua_pushnil(L);
    lua_call(L, 1, 0);
    return 0;
  });
  lua_pushlightuserdata(L_, &arg);
  call_(1, CALL_MS);
}

// kopplo.offer("devices", {{"a4c138112233", "Thermometer, 21.4 °C"}, ...}): what the owner can tick for a text setting.
// The setting then holds the chosen ones with commas between them.
int Script::l_offer_(lua_State *L) {
  auto *s = self_(L);
  const std::string key = luaL_checkstring(L, 1);
  luaL_checktype(L, 2, LUA_TTABLE);
  if (std::none_of(s->manifest_.settings.begin(), s->manifest_.settings.end(), [&](auto &d) { return d.key == key && d.type == "text"; })) return luaL_error(L, "no text setting '%s'", key.c_str());
  Offers list;
  for (lua_Integer i = 1; i <= 40; i++) {
    lua_settop(L, 2);
    if (lua_rawgeti(L, 2, i) != LUA_TTABLE) break;
    lua_rawgeti(L, 3, 1);
    lua_rawgeti(L, 3, 2);
    std::string id = luaL_checkstring(L, 4), label = luaL_checkstring(L, 5);
    if (id.empty() || id.size() > 60 || id.find(',') != std::string::npos) return luaL_error(L, "an offer needs a short text without commas");
    list.push_back({id, label.substr(0, 100)});
  }
  s->offers_[key] = std::move(list);
  return 0;
}

int Script::on_hook(const std::string &secret, const std::string &method, const std::string &query, const std::string &body) {
  uint8_t other = secret.size() != own_key_.size() || own_key_.empty();
  if (other) return 404;
  for (size_t i = 0; i < own_key_.size(); i++) other |= secret[i] ^ own_key_[i];
  if (other) return 404;
  const uint32_t now = core_.platform().millis();
  if (now - hooks_from_ > 60000) { hooks_from_ = now; hooks_ = 0; }
  if (++hooks_ > 240 || body.size() > 16384) return 429;
  struct Arg { int ref; const std::string *a, *b, *c; } arg{hook_ref_, &body, &query, &method};
  lua_pushcfunction(L_, [](lua_State *L) -> int {
    auto *a = static_cast<Arg *>(lua_touserdata(L, 1));
    lua_rawgeti(L, LUA_REGISTRYINDEX, a->ref);
    for (auto *x : {a->a, a->b, a->c}) lua_pushlstring(L, x->data(), x->size());
    lua_call(L, 3, 0);
    return 0;
  });
  lua_pushlightuserdata(L_, &arg);
  call_(1, CALL_MS);
  return 200;
}

void Script::on_link(int slot, LinkEvent event, int type, const std::string &data) {
  auto it = plugs_.find(slot);
  if (it == plugs_.end()) return;
  if (core_.detailed(manifest_.id)) core_.detail(manifest_.id, "connection " + std::to_string(slot) + (event == LinkEvent::Open ? " open" : event == LinkEvent::Data ? ": " + std::to_string(data.size()) + " bytes" : " closed: " + data));
  struct Arg { int ref; LinkEvent event; int type; const std::string *data; } arg{it->second.ref, event, type, &data};
  if (event == LinkEvent::Open) core_.journal.tally(manifest_.id, true, "", 0);
  if (event == LinkEvent::Closed) { core_.journal.tally(manifest_.id, false, data.empty() ? "the connection was lost" : data, 0); plugs_.erase(it); }
  lua_pushcfunction(L_, [](lua_State *L) -> int {
    auto *a = static_cast<Arg *>(lua_touserdata(L, 1));
    lua_rawgeti(L, LUA_REGISTRYINDEX, a->ref);
    if (a->event == LinkEvent::Closed) luaL_unref(L, LUA_REGISTRYINDEX, a->ref);
    lua_pushstring(L, a->event == LinkEvent::Open ? "open" : a->event == LinkEvent::Data ? "data" : "closed");
    lua_pushlstring(L, a->data->data(), a->data->size());
    lua_pushinteger(L, a->type);
    lua_call(L, 3, 0);
    return 0;
  });
  lua_pushlightuserdata(L_, &arg);
  call_(1, CALL_MS);
}

void Script::on_set(const std::string &key, const Value &v) {
  auto it = setters_.find(key);
  if (it == setters_.end()) return;
  wish_ = {key, 4};
  struct Arg { int ref; const Value *v; } arg{it->second, &v};
  lua_pushcfunction(L_, [](lua_State *L) -> int {
    auto *a = static_cast<Arg *>(lua_touserdata(L, 1));
    lua_rawgeti(L, LUA_REGISTRYINDEX, a->ref);
    push_value(L, *a->v);
    lua_call(L, 1, 0);
    return 0;
  });
  lua_pushlightuserdata(L_, &arg);
  call_(1, CALL_MS);
}

bool Script::wants(const std::string &id) const {
  return std::any_of(watches_.begin(), watches_.end(), [&](const Watch &w) { return w.id == id; });
}
void Script::on_change(const Entity &e) {
  auto watches = watches_;                             // the code may add more while it runs
  for (auto &w : watches) {
    if (w.id != e.id || killed_) continue;
    struct Arg { int ref; const Value *v; } arg{w.ref, &e.value};
    lua_pushcfunction(L_, [](lua_State *L) -> int {
      auto *a = static_cast<Arg *>(lua_touserdata(L, 1));
      lua_rawgeti(L, LUA_REGISTRYINDEX, a->ref);
      push_value(L, *a->v);
      lua_call(L, 1, 0);
      return 0;
    });
    lua_pushlightuserdata(L_, &arg);
    call_(1, CALL_MS);
  }
}

// ---------------------------------------------------------------- JSON
struct BigAllocator : ArduinoJson::Allocator {
  explicit BigAllocator(Platform &p) : pf(p) {}
  void *allocate(size_t n) override { return pf.big_realloc(nullptr, n); }
  void deallocate(void *p) override { if (p) pf.big_free(p); }
  void *reallocate(void *p, size_t n) override { return pf.big_realloc(p, n); }
  Platform &pf;
};
static void push_json(lua_State *L, JsonVariantConst v) {
  luaL_checkstack(L, 4, "json");
  if (v.is<JsonObjectConst>()) {
    lua_newtable(L);
    for (JsonPairConst kv : v.as<JsonObjectConst>()) {
      lua_pushlstring(L, kv.key().c_str(), kv.key().size());
      push_json(L, kv.value());
      lua_rawset(L, -3);
    }
  } else if (v.is<JsonArrayConst>()) {
    lua_newtable(L);
    lua_Integer i = 1;
    for (JsonVariantConst x : v.as<JsonArrayConst>()) { push_json(L, x); lua_rawseti(L, -2, i++); }
  } else if (v.is<bool>()) lua_pushboolean(L, v.as<bool>());
  else if (v.is<int64_t>()) lua_pushinteger(L, v.as<int64_t>());
  else if (v.is<double>()) lua_pushnumber(L, json_number(v.as<double>()));
  else if (v.is<JsonString>()) { auto s = v.as<JsonString>(); lua_pushlstring(L, s.c_str(), s.size()); }
  else lua_pushnil(L);
}
// kopplo.json_decode(text) -> value, or nil and why
int Script::l_json_decode_(lua_State *L) {
  size_t n;
  const char *p = luaL_checklstring(L, 1, &n);
  BigAllocator a(self_(L)->core_.platform());
  JsonDocument doc(&a);
  auto e = deserializeJson(doc, p, n, DeserializationOption::NestingLimit(20));
  if (e) { lua_pushnil(L); lua_pushstring(L, e.c_str()); return 2; }
  push_json(L, doc.as<JsonVariantConst>());
  return 1;
}
static void to_json(lua_State *L, int i, JsonVariant out, int depth) {
  if (depth > 20) luaL_error(L, "too many levels");
  luaL_checkstack(L, 4, "json");
  i = lua_absindex(L, i);
  switch (lua_type(L, i)) {
    case LUA_TNIL: out.set(nullptr); break;
    case LUA_TBOOLEAN: out.set((bool) lua_toboolean(L, i)); break;
    case LUA_TNUMBER: if (lua_isinteger(L, i)) out.set((int64_t) lua_tointeger(L, i)); else out.set((double) lua_tonumber(L, i)); break;
    case LUA_TSTRING: { size_t n; const char *p = lua_tolstring(L, i, &n); out.set(std::string(p, n)); break; }
    case LUA_TTABLE: {
      lua_Unsigned len = lua_rawlen(L, i);
      if (len > 0) {
        JsonArray a = out.to<JsonArray>();
        for (lua_Unsigned k = 1; k <= len; k++) { lua_rawgeti(L, i, k); to_json(L, -1, a.add<JsonVariant>(), depth + 1); lua_pop(L, 1); }
      } else {
        JsonObject o = out.to<JsonObject>();
        lua_pushnil(L);
        while (lua_next(L, i)) {
          if (lua_type(L, -2) != LUA_TSTRING) luaL_error(L, "keys must be texts");
          to_json(L, -1, o[std::string(lua_tostring(L, -2))].to<JsonVariant>(), depth + 1);
          lua_pop(L, 1);
        }
      }
      break;
    }
    default: luaL_error(L, "cannot turn a %s into JSON", luaL_typename(L, i));
  }
}
int Script::l_json_encode_(lua_State *L) {
  luaL_checkany(L, 1);
  BigAllocator a(self_(L)->core_.platform());
  JsonDocument doc(&a);
  to_json(L, 1, doc.to<JsonVariant>(), 0);
  if (doc.overflowed()) return luaL_error(L, "not enough memory");
  std::string s;
  serializeJson(doc, s);
  lua_pushlstring(L, s.data(), s.size());
  return 1;
}

}  // namespace kopplo
