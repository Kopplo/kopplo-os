#include "kopplo/api.h"
#include <ArduinoJson.h>
#include <unistd.h>
#include <algorithm>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <ctime>

namespace kopplo {

static std::string hex(const std::string &s) {
  static const char d[] = "0123456789abcdef";
  std::string o;
  for (unsigned char c : s) { o += d[c >> 4]; o += d[c & 15]; }
  return o;
}
static bool same(const std::string &a, const std::string &b) {   // takes equally long for any mistake
  if (a.size() != b.size() || a.empty()) return false;
  unsigned char x = 0;
  for (size_t i = 0; i < a.size(); i++) x |= a[i] ^ b[i];
  return x == 0;
}
// An address, "kopplo", "kopplo.local" or nothing. A website that points its own name at the hub is not.
static bool local_name(std::string h) {
  h = h.substr(0, h.find(':'));
  if (std::all_of(h.begin(), h.end(), [](unsigned char c) { return isdigit(c) || c == '.'; })) return true;
  if (h.find('.') == std::string::npos) return true;
  return h.size() > 6 && h.compare(h.size() - 6, 6, ".local") == 0;
}
static ApiResponse fail(int status, const std::string &why) {
  JsonDocument d;
  d["error"] = why;
  ApiResponse r;
  r.status = status;
  r.body.clear();
  serializeJson(d, r.body);
  return r;
}
static ApiResponse result(bool ok, const std::string &err) { return ok ? ApiResponse{} : fail(400, err); }
static Value from_json(JsonVariantConst v) {
  if (v.is<bool>()) return Value::boolean(v.as<bool>());
  if (v.is<double>()) return Value::number(json_number(v.as<double>()));
  if (v.is<const char *>()) return Value::string(v.as<const char *>());
  return Value();
}

bool Api::set_time_zone_(const std::string &tz) {
  if (tz.empty() || tz.size() > 60 || !std::all_of(tz.begin(), tz.end(), [](unsigned char c) { return isalnum(c) || strchr("<>+-,./:", c); })) return false;
  time_zone_ = tz;
  setenv("TZ", tz.c_str(), 1);
  tzset();
  return true;
}

bool Api::set_country_(const std::string &c) {
  if (!c.empty() && (c.size() != 2 || !isupper((unsigned char) c[0]) || !isupper((unsigned char) c[1]))) return false;
  country_ = c;
  return true;
}

// Call before Core::start(), so packages see the right local time from the beginning.
static void put_screen(JsonObject o, const ScreenSettings &s) {
  o["brightness"] = s.brightness;
  o["clock_after"] = s.clock_after;
  o["off_after"] = s.off_after;
  o["rotation"] = s.rotation;
}
// What is missing stays as it was.
static ScreenSettings get_screen(JsonVariantConst o, const ScreenSettings &was) {
  return {o["brightness"] | was.brightness, o["clock_after"] | was.clock_after, o["off_after"] | was.off_after, o["rotation"] | was.rotation};
}
static bool right_screen(const ScreenSettings &s) {
  auto time = [](int t) { return t == 0 || (t >= 10 && t <= 86400); };
  return s.brightness >= 5 && s.brightness <= 100 && time(s.clock_after) && time(s.off_after) && s.rotation >= 0 && s.rotation < 360 && s.rotation % 90 == 0;
}

void Api::start() {
  mcp.hub = [this] {
    JsonDocument d;
    d["name"] = name_; d["country"] = country_; d["time_zone"] = time_zone_; d["language"] = core_.language(); d["time"] = core_.platform().now();
    d["free_memory"] = core_.platform().big_free_bytes(); d["safe_mode"] = core_.safe_mode();
    std::string s;
    serializeJson(d, s);
    s.pop_back();
    return s + (hub_info ? "," + hub_info() : "") + "}";
  };
  mcp.start();
  std::string s;
  JsonDocument h;
  country_.clear();
  bool ok = read_file(root_ + "/hub.json", s, 4096) && !deserializeJson(h, s);
  if (!ok || !set_time_zone_(h["time_zone"] | "")) set_time_zone_("UTC0");
  set_country_(h["country"] | "");
  name_ = h["name"] | "";
  place_ = h["place"] | "";
  ready_ = h["ready"] | false;
  for (JsonVariantConst x : h["ignored"].as<JsonArrayConst>()) core_.finder.ignored.insert(x | "");
  screen_.rotation = default_rotation;
  ScreenSettings screen = get_screen(h["screen"], screen_);
  if (right_screen(screen)) screen_ = screen;
  has_place_ = h["latitude"].is<double>() && h["longitude"].is<double>();
  latitude_ = json_number(h["latitude"] | 0.0);
  longitude_ = json_number(h["longitude"] | 0.0);
  core_.automations.place(has_place_, latitude_, longitude_);
  std::string language = h["language"] | "en";
  core_.set_language(valid_language(language) ? language : "en");
  if (!read_file(root_ + "/auth.json", s, 4096)) return;
  JsonDocument d;
  if (deserializeJson(d, s)) return;
  salt_ = d["salt"] | "";
  hash_ = d["hash"] | "";
  for (JsonVariantConst v : d["logins"].as<JsonArrayConst>()) logins_.push_back(v | "");
  for (JsonVariantConst v : d["ai"].as<JsonArrayConst>()) ai_access_.push_back({v["name"] | "", v["hash"] | "", v["change"] | false, 0});
}

bool Api::save_(std::string &err) {
  JsonDocument d;
  d["salt"] = salt_;
  d["hash"] = hash_;
  for (auto &t : logins_) d["logins"].add(t);
  for (auto &a : ai_access_) { JsonObject o = d["ai"].add<JsonObject>(); o["name"] = a.name; o["hash"] = a.hash; o["change"] = a.may_change; }
  std::string s;
  serializeJson(d, s);
  return write_file(root_ + "/auth.json", s, err);
}

bool Api::set_screen(const ScreenSettings &s, std::string &err) {
  if (!right_screen(s)) { err = "Unknown screen settings"; return false; }
  screen_ = s;
  if (use_screen) use_screen(s);
  return save_hub_(err);
}
bool Api::save_hub_(std::string &err) {
  JsonDocument d;
  d["name"] = name_;
  d["place"] = place_;
  if (has_place_) { d["latitude"] = latitude_; d["longitude"] = longitude_; }
  d["time_zone"] = time_zone_;
  d["country"] = country_;
  d["language"] = core_.language();
  d["ready"] = ready_;
  put_screen(d["screen"].to<JsonObject>(), screen_);
  for (const std::string &id : core_.finder.ignored) d["ignored"].add(id);
  std::string s;
  serializeJson(d, s);
  return write_file(root_ + "/hub.json", s, err);
}

// What the page shows. Before logging in only what the first steps need.
std::string Api::hub_json_(const ApiRequest &r) const {
  bool in = r.on_screen || logged_in_(r.token);
  JsonDocument d;
  d["setup"] = needs_setup();
  d["login"] = in;
  d["setup_network"] = r.setup_network;
  d["language"] = core_.language();
  if (in) {
    d["ready"] = ready_;
    d["name"] = name_;
    d["place"] = place_;
    if (has_place_) { d["latitude"] = latitude_; d["longitude"] = longitude_; }
    d["time_zone"] = time_zone_;
    d["country"] = country_;
    d["safe_mode"] = core_.safe_mode();
    d["free_memory"] = core_.platform().big_free_bytes();
    d["uptime"] = core_.platform().micros() / 1000000;
    d["time"] = core_.platform().now();
    d["proposals"] = mcp.proposals().size();
    d["updates"] = core_.updates.count();
    JsonArray h = d["history"].to<JsonArray>();
    for (auto &c : core_.history.chosen()) { JsonArray x = h.add<JsonArray>(); x.add(c.first); x.add(c.second); }
    if (use_screen) put_screen(d["screen"].to<JsonObject>(), screen_);
    for (auto &c : core_.home_cards().order) d["cards"]["order"].add(c);
    for (auto &c : core_.home_cards().hidden) d["cards"]["hidden"].add(c);
  }
  std::string s;
  serializeJson(d, s);
  s.pop_back();
  if (in && hub_info) s += "," + hub_info();
  if ((in || needs_setup()) && network_info) s += "," + network_info();
  return s + "}";
}

// Tokens are 256 random bits, so only a plain check value is stored; the file alone lets nobody in.
bool Api::logged_in_(const std::string &token) const {
  if (token.size() != 64) return false;
  std::string h = hex(core_.platform().digest(token));
  return std::any_of(logins_.begin(), logins_.end(), [&](const std::string &x) { return same(x, h); });
}

bool Api::right_password_(const std::string &pw) {
  return pw.size() <= 200 && same(hex(core_.platform().stretch(pw, salt_)), hash_);
}
void Api::choose_password_(const std::string &pw) {
  std::string salt(16, '\0');
  core_.platform().random(&salt[0], salt.size());
  salt_ = hex(salt);
  hash_ = hex(core_.platform().stretch(pw, salt_));
  logins_.clear();
}

// Counted for each device by itself: one that guesses must not keep the owner out.
ApiResponse Api::check_(const std::string &password, const ApiRequest &r) {
  auto &pf = core_.platform();
  const std::string from = r.on_screen ? "screen" : r.address;
  auto t = std::find_if(guesses_.begin(), guesses_.end(), [&](const Guess &g) { return g.from == from; });
  if (t != guesses_.end() && t->wrong >= 5 && (int32_t) (pf.millis() - t->blocked_until) < 0) return fail(429, "Too many attempts. Wait a minute.");
  if (right_password_(password)) {
    if (t != guesses_.end()) guesses_.erase(t);
    return {};
  }
  if (t == guesses_.end()) {
    if (guesses_.size() >= MAX_GUESSES) guesses_.erase(guesses_.begin());
    t = guesses_.insert(guesses_.end(), Guess{from, 0, 0});
  }
  if (++t->wrong >= 5) t->blocked_until = pf.millis() + 60000;
  return fail(401, "Wrong password");
}

ApiResponse Api::login_(const std::string &password, const ApiRequest &from) {
  ApiResponse r = check_(password, from);
  if (r.status != 200) return r;
  auto &pf = core_.platform();
  std::string raw(32, '\0'), err;
  pf.random(&raw[0], raw.size());
  r.new_token = hex(raw);
  logins_.push_back(hex(pf.digest(r.new_token)));
  if (logins_.size() > MAX_LOGINS) logins_.erase(logins_.begin());
  if (!save_(err)) return fail(500, err);
  return r;
}

// What can be filled in for the owner: the place, or the only thing there is to choose.
Value Api::suggest_(const std::string &package, const SettingDef &d) const {
  if (d.suggest == "address" || d.suggest == "addresses") {
    std::string found = core_.finder.addresses(package, d.suggest == "addresses");
    return found.empty() ? Value() : Value::string(found);
  }
  if (d.suggest == "country" && !d.options.empty()) {
    const std::string *found = nullptr;
    for (const std::string &o : d.options) {           // "SE4", "DE-LU"
      bool here = false;
      for (size_t i = 0; i != std::string::npos && !here; i = o.find('-', i), i += i != std::string::npos) here = country_.size() == 2 && o.compare(i, 2, country_) == 0;
      if (!here) continue;
      if (found) return {};
      found = &o;
    }
    return found ? Value::string(*found) : Value();
  }
  if (d.type == "entity" && d.required) {
    const std::string *found = nullptr;
    for (auto &e : core_.entities().all()) {
      if (!d.fits(e.second)) continue;
      if (found) return {};
      found = &e.first;
    }
    return found ? Value::string(*found) : Value();
  }
  if (d.suggest == "country" && !country_.empty()) return Value::string(country_);
  if (d.suggest == "latitude" && has_place_) return Value::number(latitude_);
  if (d.suggest == "longitude" && has_place_) return Value::number(longitude_);
  return {};
}

// The owner's AI programs. Each has a key of its own, shown once, that can be taken back.
ApiResponse Api::ai_(const std::string &m, const std::string &id, const std::string &body) {
  std::string err;
  JsonDocument d;
  ApiResponse out;
  if (m == "GET" && id.empty()) {
    d["access"].to<JsonArray>();
    d["proposals"].to<JsonArray>();
    for (auto &a : ai_access_) { JsonObject o = d["access"].add<JsonObject>(); o["id"] = a.hash.substr(0, 16); o["name"] = a.name; o["change"] = a.may_change; o["used"] = a.used; }
    for (auto &p : mcp.proposals()) { JsonObject o = d["proposals"].add<JsonObject>(); o["id"] = p.first; o["file"] = p.second; }
  } else if (m == "POST" && id.empty()) {
    JsonDocument in;
    if (deserializeJson(in, body)) return fail(400, "Bad request");
    std::string name = in["name"] | "", raw(32, '\0');
    if (name.empty() || name.size() > 60) return fail(400, "Give it a name");
    if (ai_access_.size() >= MAX_AI) return fail(400, "Remove one first");
    core_.platform().random(&raw[0], raw.size());
    std::string key = "kopplo_" + hex(raw);
    ai_access_.push_back({name, hex(core_.platform().digest(key)), in["change"] | false, 0});
    if (!save_(err)) { ai_access_.pop_back(); return fail(500, err); }
    d["key"] = key;
  } else if (m == "DELETE" && id.size() == 16) {
    ai_access_.erase(std::remove_if(ai_access_.begin(), ai_access_.end(), [&](const AiAccess &a) { return a.hash.compare(0, 16, id) == 0; }), ai_access_.end());
    return save_(err) ? out : fail(500, err);
  } else {
    return fail(404, "Not found");
  }
  out.body.clear();
  serializeJson(d, out.body);
  return out;
}

ApiResponse Api::mcp_(const ApiRequest &r) {
  ApiResponse out;
  if (r.method != "POST") return fail(405, "Only POST");
  std::string key = r.authorization.compare(0, 7, "Bearer ") == 0 ? hex(core_.platform().digest(r.authorization.substr(7))) : "";
  auto a = std::find_if(ai_access_.begin(), ai_access_.end(), [&](const AiAccess &x) { return same(x.hash, key); });
  if (a == ai_access_.end()) return fail(401, "This needs a key from the hub's page: Settings, AI access.");
  a->used = core_.platform().now();
  McpRequest q;
  q.body = r.body; q.version = r.mcp_version; q.method = r.mcp_method; q.name = r.mcp_name;
  q.client = a->name; q.may_change = a->may_change;
  McpResponse x = mcp.handle(q);
  out.status = x.status;
  out.body = x.body;
  return out;
}

ApiResponse Api::handle(const ApiRequest &r) {
  std::string path = r.path, query, err;
  size_t q = path.find('?');
  if (q != std::string::npos) { query = path.substr(q + 1); path.resize(q); }
  const std::string &m = r.method;
  JsonDocument in;
  ApiResponse out;

  // Another website open in the owner's browser may not press buttons here.
  if (m != "GET" && !r.origin.empty() && r.origin != "http://" + r.host && r.origin != "https://" + r.host) return fail(403, "Open the hub's own page to do this.");

  if (path == "/mcp") return mcp_(r);
  if (path.compare(0, 10, "/api/hook/") == 0) {        // a device calls a package; the end of the address is the key
    const size_t slash = path.find('/', 10);
    auto p = core_.packages().find(path.substr(10, slash == std::string::npos ? 0 : slash - 10));
    const bool right = p != core_.packages().end() && p->second.script && r.origin.empty() && (m == "GET" || m == "POST" || m == "PUT");
    const int status = right ? p->second.script->on_hook(path.substr(slash + 1), m, query, r.body) : 404;
    return status == 200 ? out : fail(status, status == 429 ? "Too much" : "Not found");
  }
  if (m == "GET" && path == "/api/hub") { out.body = hub_json_(r); return out; }
  if (m == "POST" && path == "/api/setup") {
    // As in Home Assistant, the first one to open a new hub becomes its owner.
    if (!needs_setup()) return fail(403, "The hub already has an owner. Log in instead.");
    if (!local_name(r.host)) return fail(403, "Open the hub by its address on your home network.");
    std::string pw;
    if (!deserializeJson(in, r.body)) pw = in["password"] | "";
    if (pw.size() < 8 || pw.size() > 200) return fail(400, "Choose a password with at least 8 characters.");
    choose_password_(pw);
    return login_(pw, r);
  }
  if (path == "/api/wifi" && (r.on_screen || logged_in_(r.token) || (needs_setup() && r.setup_network))) {
    if (m == "GET" && list_wifi) { out.body = list_wifi(); return out; }
    if (m == "POST" && join_wifi && !deserializeJson(in, r.body)) return result(join_wifi(in["ssid"] | "", in["password"] | "", err), err);
    return fail(400, "Bad request");
  }
  if (m == "POST" && path == "/api/login") {
    if (needs_setup()) return fail(403, "The hub is not set up yet.");
    if (deserializeJson(in, r.body)) return fail(400, "Bad request");
    return login_(in["password"] | "", r);
  }
  if (!r.on_screen && !logged_in_(r.token)) return fail(401, "Please log in");

  if (m == "POST" && path == "/api/logout") {
    std::string h = hex(core_.platform().digest(r.token));
    logins_.erase(std::remove(logins_.begin(), logins_.end(), h), logins_.end());
    out.clear_token = true;
    return save_(err) ? out : fail(500, err);
  }
  if (m == "POST" && path == "/api/check" && r.on_screen) {        // is it the owner who stands there?
    if (deserializeJson(in, r.body)) return fail(400, "Bad request");
    return check_(in["password"] | "", r);
  }
  if (m == "POST" && (path == "/api/password" || path == "/api/start_over")) {
    std::string pw;
    if (deserializeJson(in, r.body)) return fail(400, "Bad request");
    out = login_(in["password"] | "", r);                 // counts wrong attempts too
    if (out.status == 401) out.status = 400;           // the page is still logged in
    if (out.status != 200) return out;
    if (path == "/api/password") {
      pw = in["new_password"] | "";
      if (pw.size() < 8 || pw.size() > 200) return fail(400, "Choose a password with at least 8 characters.");
      choose_password_(pw);                            // and everybody else is logged out
      return login_(pw, r);
    }
    std::vector<std::string> ids;
    for (auto &p : core_.packages()) ids.push_back(p.first);
    for (auto &id : ids) if (!core_.uninstall(id, err)) return fail(500, err);
    salt_.clear();
    hash_.clear();
    logins_.clear();
    ai_access_.clear();
    core_.automations.clear();
    core_.updates.clear();
    while (!mcp.proposals().empty()) mcp.forget(std::string(mcp.proposals().begin()->first));
    core_.journal.clear();
    remove_files(root_);                               // also the history and the names of what was there
    start();
    if (start_over) start_over();
    out = ApiResponse();
    out.clear_token = true;
    return out;
  }
  if (m == "PUT" && path == "/api/hub") {
    if (deserializeJson(in, r.body)) return fail(400, "Bad request");
    ScreenSettings screen = get_screen(in["screen"], screen_);
    if (!right_screen(screen)) return fail(400, "Unknown screen settings");
    if (!in["time_zone"].isNull() && !set_time_zone_(in["time_zone"] | "")) return fail(400, "Unknown time zone");
    if (!in["country"].isNull() && !set_country_(in["country"] | "")) return fail(400, "Unknown country");
    if (!in["language"].isNull()) {
      std::string language = in["language"] | "";
      if (!valid_language(language)) return fail(400, "Unknown language");
      core_.set_language(language);
    }
    if (!in["latitude"].isNull() || !in["longitude"].isNull()) {
      double la = in["latitude"] | 999.0, lo = in["longitude"] | 999.0;
      if (!(la >= -90 && la <= 90 && lo >= -180 && lo <= 180)) return fail(400, "Unknown place");
      latitude_ = std::round(la * 100) / 100;
      longitude_ = std::round(lo * 100) / 100;
      has_place_ = true;
      core_.automations.place(true, latitude_, longitude_);
    }
    std::string name = in["name"] | name_, place = in["place"] | place_;
    if (name.size() > 100 || place.size() > 100) return fail(400, "The name is too long");
    name_ = name;
    place_ = place;
    if (in["ready"].is<bool>()) ready_ = in["ready"];
    core_.touch();
    if (!in["screen"].isNull()) return result(set_screen(screen, err), err);
    return result(save_hub_(err), err);
  }
  if (path == "/api/home" && m == "PUT") return result(core_.set_home_cards(r.body, err), err);
  if (path == "/api/restart" && m == "POST" && restart) { restart(); return out; }
  if (path == "/api/tailscale" && m == "PUT" && set_tailscale) {
    if (deserializeJson(in, r.body)) return fail(400, "Bad request");
    if (!set_tailscale(in["on"] | false, in["key"] | "", err)) return fail(400, err);
    if (restart) restart();
    return out;
  }
  if (path == "/api/live" && m == "GET") {              // ?rev, asked every other second, so as little as possible
    out.body = core_.live_json((uint32_t) strtoul(query.c_str(), nullptr, 10));
    return out;
  }
  if (path == "/api/resources" && m == "GET") {
    out.body = core_.resources_json();
    if (board_load) { out.body.pop_back(); out.body += "," + board_load() + "}"; }
    return out;
  }
  if (path == "/api/automations" || path.compare(0, 17, "/api/automations/") == 0) {
    std::string id = path.size() > 17 ? path.substr(17) : "";
    if (m == "GET" && id.empty()) { out.body = core_.automations.json(); return out; }
    if (m == "DELETE") return result(core_.automations.remove(id, err), err);
    if (m == "POST" && id.size() > 4 && id.compare(id.size() - 4, 4, "/run") == 0) return result(core_.automations.run(id.substr(0, id.size() - 4), err), err);
    if (m == "PUT") {                                  // without an id: a new one
      if (deserializeJson(in, r.body) || !in.is<JsonObject>()) return fail(400, "Bad request");
      if (!core_.automations.save(id, in.as<JsonObjectConst>(), "", err)) return fail(400, err);
      JsonDocument d;
      d["id"] = id;
      out.body.clear();
      serializeJson(d, out.body);
      return out;
    }
    return fail(404, "Not found");
  }
  if (path == "/api/history" && m == "GET") {           // ?day&back=0&ids=a.b,c.d
    std::vector<std::string> ids;
    std::string span = query.substr(0, query.find('&'));
    size_t b = query.find("&back="), i = query.find("&ids=");
    for (size_t a = i == std::string::npos ? query.size() : i + 5; a < query.size();) {
      size_t e = std::min(query.find_first_of(",&", a), query.size());
      ids.push_back(query.substr(a, e - a));
      a = e + 1;
    }
    if (!core_.history.json(ids, span, b == std::string::npos ? 0 : atoi(query.c_str() + b + 6), out.body, err)) return fail(400, err);
    return out;
  }
  if (path == "/api/history" && m == "PUT") {
    if (deserializeJson(in, r.body)) return fail(400, "Bad request");
    History::Chosen c;
    for (JsonVariantConst v : in["chosen"].as<JsonArrayConst>()) c.emplace_back(v[0] | "", v[1] | 0);
    return result(core_.history.choose(c, err), err);
  }
  if (path == "/api/energy" && m == "GET") {            // what is what, and what flows now; with ?day&back=0 what was used and what it cost
    if (query.empty()) { out.body = core_.energy.json(); return out; }
    const size_t b = query.find("&back=");
    if (!core_.energy.use_json(query.substr(0, query.find('&')), b == std::string::npos ? 0 : atoi(query.c_str() + b + 6), out.body, err)) return fail(400, err);
    return out;
  }
  if (path == "/api/energy" && m == "PUT") {
    if (deserializeJson(in, r.body) || !in.is<JsonObject>()) return fail(400, "Bad request");
    return result(core_.energy.choose(in.as<JsonObjectConst>(), err), err);
  }
  if (path == "/api/card" && m == "GET") { out.body = core_.history.card_json(); return out; }
  if (path == "/api/card" && m == "POST") {
    if (deserializeJson(in, r.body)) return fail(400, "Bad request");
    return result(core_.history.ask_card(in["do"] | "", err), err);
  }
  if (path == "/api/log" && m == "GET") { out.body = core_.log_json(); return out; }
  if (path == "/api/faults" && m == "GET") { out.body = core_.faults_json(); return out; }
  if (path == "/api/faults" && m == "DELETE") { core_.journal.clear(); return out; }
  if (path == "/api/log/details" && m == "GET") { out.body = core_.details_json(); return out; }
  if (path == "/api/ai" || path.compare(0, 8, "/api/ai/") == 0) return ai_(m, path.size() > 8 ? path.substr(8) : "", r.body);
  if (path.compare(0, 15, "/api/proposals/") == 0 && m == "DELETE") { mcp.forget(path.substr(15)); return out; }
  if (path == "/api/packages" && m == "GET") { out.body = core_.packages_json(); return out; }
  if (path == "/api/packages" && m == "POST") {   // ?own=1 allows one that is not signed, &as=sonos-2 is for a backup
    size_t as = query.find("as=");
    return result(core_.install(r.body, query.find("own=1") != std::string::npos, err, as == std::string::npos ? "" : query.substr(as + 3, query.find('&', as) - as - 3)), err);
  }
  if (path == "/api/packages/inspect" && m == "POST") {
    Package p;
    if (!core_.inspect(r.body, p, err)) return fail(400, err);
    JsonDocument d;
    d["id"] = p.manifest.id;
    auto say = [&p](const std::string &t) { auto w = p.words.find(t); return w == p.words.end() ? t : w->second; };
    d["name"] = say(p.manifest.name);
    d["version"] = p.manifest.version;
    d["description"] = say(p.manifest.description);
    d["signed"] = p.is_signed;
    d["memory_kb"] = p.manifest.memory_kb;
    d["lan"] = p.manifest.permissions.lan;
    d["bluetooth"] = p.manifest.permissions.bluetooth;
    auto have = core_.packages().find(p.manifest.id);
    if (have != core_.packages().end()) d["installed"] = have->second.manifest.version;
    for (auto &h : p.manifest.permissions.hosts) d["hosts"].add(h);
    for (auto &k : p.manifest.permissions.own) d["own"].add(k);
    for (auto &h : p.manifest.permissions.read) d["read"].add(h);
    for (auto &h : p.manifest.permissions.control) d["control"].add(h);
    out.body.clear();
    serializeJson(d, out.body);
    return out;
  }
  if (path.compare(0, 14, "/api/packages/") == 0) {
    std::string id = path.substr(14), action;
    size_t s = id.find('/');
    if (s != std::string::npos) { action = id.substr(s + 1); id.resize(s); }
    if (!core_.packages().count(id)) return fail(404, "Not installed");
    if (m == "GET" && action.empty()) {
      out.body = core_.packages_json(id);
      out.body = out.body.substr(1, out.body.size() - 2);
      return out;
    }
    if (m == "GET" && action == "file") {              // for a backup; settings and passwords are not in it
      JsonDocument d;
      std::string file;
      if (!core_.package_file(id, file)) return fail(500, "The file cannot be read");
      d["file"] = file;
      out.body.clear();
      serializeJson(d, out.body);
      return out;
    }
    if (m == "DELETE" && action.empty()) return result(core_.uninstall(id, err), err);
    if (m == "POST" && action == "enable") return result(core_.set_enabled(id, true, err), err);
    if (m == "POST" && action == "disable") return result(core_.set_enabled(id, false, err), err);
    if (m == "POST" && (action == "details" || action == "no_details")) return result(core_.set_detailed(id, action == "details"), "Not installed");
    if (m == "POST" && action == "again") {
      std::string added;
      if (!core_.add_again(id, added, err)) return fail(400, err);
      out.body = "{\"id\":\"" + added + "\"}";
      return out;
    }
    if (m == "POST" && action == "rollback") {
      const std::string from = core_.packages().at(id).manifest.version;
      if (!core_.rollback(id, err)) return fail(400, err);
      if (compare_versions(from, core_.packages().at(id).manifest.version) > 0) core_.updates.went_back(id, from);
      return out;
    }
    if (m == "PUT" && action == "settings") {
      if (deserializeJson(in, r.body) || !in.is<JsonObject>()) return fail(400, "Bad request");
      std::map<std::string, Value> v;
      for (JsonPairConst kv : in.as<JsonObjectConst>()) v[kv.key().c_str()] = from_json(kv.value());
      return result(core_.set_settings(id, v, err), err);
    }
    return fail(404, "Not found");
  }
  if (path == "/api/updates" && m == "GET") { out.body = core_.updates.json(); return out; }
  if (path == "/api/updates" && m == "POST") {          // {"install":["shelly"],"agreed":true}, {"skip":"shelly","on":true}, {"auto":true}
    if (deserializeJson(in, r.body)) return fail(400, "Bad request");
    if (in["install"].is<JsonArray>()) {
      std::vector<std::string> ids;
      for (JsonVariantConst x : in["install"].as<JsonArrayConst>()) ids.push_back(x | "");
      return result(core_.updates.install(std::move(ids), in["agreed"] | false, err), err);
    }
    if (in["skip"].is<const char *>()) return result(core_.updates.skip(in["skip"].as<const char *>(), in["on"] | false, err), err);
    if (in["auto"].is<bool>()) return result(core_.updates.set_auto(in["auto"].as<bool>(), err), err);
    return fail(400, "Bad request");
  }
  if (path.compare(0, 11, "/api/looks/") == 0) {        // the owner's names, rooms and what is not shown
    std::string id = path.substr(11);
    if (!core_.packages().count(id)) return fail(404, "Not installed");
    if (m == "PUT") return result(core_.set_looks(id, r.body, err), err);
    out.body = core_.looks_json(id);
    return out;
  }
  if (path == "/api/found" && m == "GET") {
    JsonDocument d;
    JsonArray a = d["found"].to<JsonArray>();
    for (const Finder::Match &x : core_.finder.matches()) {
      JsonObject o = a.add<JsonObject>();
      o["id"] = x.id;
      o["name"] = x.name;
      o["installed"] = x.installed;
      for (const Neighbour &n : x.devices) { JsonObject v = o["devices"].add<JsonObject>(); v["name"] = n.name; v["address"] = n.address; }
    }
    d["looking"] = core_.finder.looking();
    if (core_.finder.ask_all) d["searching"] = core_.finder.searching();
    if (core_.finder.searched() >= 0) d["searched"] = core_.finder.searched();
    out.body.clear();
    serializeJson(d, out.body);
    return out;
  }
  if (path == "/api/found" && m == "POST") {            // of a package that is there already, or never to be offered again
    if (deserializeJson(in, r.body)) return fail(400, "Bad request");
    if (in["search"] | false) return result(core_.finder.search(err), err);
    std::string id = in["id"] | "";
    if (!(in["ignore"] | false)) return result(core_.finder.add(id, err), err);
    if (!core_.catalog.finds().count(id)) return fail(404, "Not found");
    core_.finder.ignored.insert(id);
    core_.touch();
    return result(save_hub_(err), err);
  }
  if (path == "/api/entities" && m == "GET") { out.body = core_.entities_json(); return out; }
  if (path.compare(0, 14, "/api/entities/") == 0) {
    std::string id = path.substr(14);
    size_t s = id.find('/');
    std::string action = s == std::string::npos ? "" : id.substr(s + 1);
    if (s != std::string::npos) id.resize(s);
    Entity *e = core_.entities().find(id);
    if (!e) return fail(404, "No such value");
    if (m == "GET" && action == "series") {
      JsonDocument d;
      JsonArray a = d.to<JsonArray>();
      for (auto &x : e->series) { JsonArray t = a.add<JsonArray>(); t.add(x.start); t.add(x.end); t.add(x.value); }
      out.body.clear();
      serializeJson(d, out.body);
      return out;
    }
    if (m == "PUT" && action.empty()) {
      if (deserializeJson(in, r.body)) return fail(400, "Bad request");
      return result(core_.set_value(id, from_json(in["value"]), "web page", err), err);
    }
  }
  return fail(404, "Not found");
}

}  // namespace kopplo
