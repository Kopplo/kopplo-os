#include "kopplo/api.h"
#include <ArduinoJson.h>
#include <algorithm>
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
void Api::start() {
  std::string s;
  JsonDocument h;
  bool ok = read_file(root_ + "/hub.json", s, 4096) && !deserializeJson(h, s);
  if (!ok || !set_time_zone_(h["time_zone"] | "")) set_time_zone_("UTC0");
  set_country_(h["country"] | "");
  std::string language = h["language"] | "en";
  if (valid_language(language)) core_.set_language(language);
  if (!read_file(root_ + "/auth.json", s, 4096)) return;
  JsonDocument d;
  if (deserializeJson(d, s)) return;
  salt_ = d["salt"] | "";
  hash_ = d["hash"] | "";
  for (JsonVariantConst v : d["logins"].as<JsonArrayConst>()) logins_.push_back(v | "");
}

bool Api::save_(std::string &err) {
  JsonDocument d;
  d["salt"] = salt_;
  d["hash"] = hash_;
  for (auto &t : logins_) d["logins"].add(t);
  std::string s;
  serializeJson(d, s);
  return write_file(root_ + "/auth.json", s, err);
}

// Tokens are 256 random bits, so only a plain check value is stored; the file alone lets nobody in.
bool Api::logged_in_(const std::string &token) const {
  if (token.size() != 64) return false;
  std::string h = hex(core_.platform().digest(token));
  return std::any_of(logins_.begin(), logins_.end(), [&](const std::string &x) { return same(x, h); });
}

ApiResponse Api::login_(const std::string &password) {
  auto &pf = core_.platform();
  if (wrong_ >= 5 && (int32_t) (pf.millis() - blocked_until_) < 0) return fail(429, "Too many attempts. Wait a minute.");
  if (password.size() > 200 || !same(hex(pf.stretch(password, salt_)), hash_)) {
    if (++wrong_ >= 5) blocked_until_ = pf.millis() + 60000;
    return fail(401, "Wrong password");
  }
  wrong_ = 0;
  std::string raw(32, '\0'), err;
  pf.random(&raw[0], raw.size());
  ApiResponse r;
  r.new_token = hex(raw);
  logins_.push_back(hex(pf.digest(r.new_token)));
  if (logins_.size() > MAX_LOGINS) logins_.erase(logins_.begin());
  if (!save_(err)) return fail(500, err);
  return r;
}

ApiResponse Api::handle(const ApiRequest &r) {
  std::string path = r.path, query, err;
  size_t q = path.find('?');
  if (q != std::string::npos) { query = path.substr(q + 1); path.resize(q); }
  const std::string &m = r.method;
  JsonDocument in;
  ApiResponse out;

  if (m == "GET" && path == "/api/hub") {
    out.body = std::string("{\"setup\":") + (needs_setup() ? "true" : "false") + ",\"login\":" + (logged_in_(r.token) ? "true" : "false") + ",\"language\":\"" + core_.language() + "\"";
    if (logged_in_(r.token)) {
      out.body += std::string(",\"safe_mode\":") + (core_.safe_mode() ? "true" : "false") +
                  ",\"free_memory\":" + std::to_string(core_.platform().big_free_bytes()) +
                  ",\"uptime\":" + std::to_string(core_.platform().micros() / 1000000) + ",\"time\":" + std::to_string(core_.platform().now());
      out.body += ",\"time_zone\":\"" + time_zone_ + "\",\"country\":\"" + country_ + "\"";
      if (hub_info) out.body += "," + hub_info();
    }
    out.body += "}";
    return out;
  }
  if (m == "POST" && path == "/api/setup") {
    // The first owner must be on the hub's own setup network, not just anywhere on the LAN.
    if (!needs_setup() || !r.setup_network) return fail(403, "The hub is already set up, or you are not on its setup Wi-Fi.");
    std::string pw;
    if (!deserializeJson(in, r.body)) pw = in["password"] | "";
    if (pw.size() < 8 || pw.size() > 200) return fail(400, "Choose a password with at least 8 characters.");
    std::string salt(16, '\0');
    core_.platform().random(&salt[0], salt.size());
    salt_ = hex(salt);
    hash_ = hex(core_.platform().stretch(pw, salt_));
    return login_(pw);
  }
  if (m == "POST" && path == "/api/login") {
    if (needs_setup()) return fail(403, "The hub is not set up yet.");
    if (deserializeJson(in, r.body)) return fail(400, "Bad request");
    return login_(in["password"] | "");
  }
  if (!logged_in_(r.token)) return fail(401, "Please log in");

  if (m == "POST" && path == "/api/logout") {
    std::string h = hex(core_.platform().digest(r.token));
    logins_.erase(std::remove(logins_.begin(), logins_.end(), h), logins_.end());
    out.clear_token = true;
    return save_(err) ? out : fail(500, err);
  }
  if (m == "PUT" && path == "/api/hub") {
    if (deserializeJson(in, r.body)) return fail(400, "Bad request");
    if (!in["time_zone"].isNull() && !set_time_zone_(in["time_zone"] | "")) return fail(400, "Unknown time zone");
    if (!in["country"].isNull() && !set_country_(in["country"] | "")) return fail(400, "Unknown country");
    if (!in["language"].isNull()) {
      std::string language = in["language"] | "";
      if (!valid_language(language)) return fail(400, "Unknown language");
      core_.set_language(language);
    }
    JsonDocument d;
    d["time_zone"] = time_zone_;
    d["country"] = country_;
    d["language"] = core_.language();
    std::string s;
    serializeJson(d, s);
    return result(write_file(root_ + "/hub.json", s, err), err);
  }
  if (m == "POST" && path == "/api/wifi") {
    if (deserializeJson(in, r.body) || !join_wifi) return fail(400, "Bad request");
    return result(join_wifi(in["ssid"] | "", in["password"] | "", err), err);
  }
  if (path == "/api/packages" && m == "GET") { out.body = core_.packages_json(); return out; }
  if (path == "/api/packages" && m == "POST") return result(core_.install(r.body, query == "own=1", err), err);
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
    for (auto &h : p.manifest.permissions.hosts) d["hosts"].add(h);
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
    if (m == "DELETE" && action.empty()) return result(core_.uninstall(id, err), err);
    if (m == "POST" && action == "enable") return result(core_.set_enabled(id, true, err), err);
    if (m == "POST" && action == "disable") return result(core_.set_enabled(id, false, err), err);
    if (m == "POST" && action == "rollback") return result(core_.rollback(id, err), err);
    if (m == "PUT" && action == "settings") {
      if (deserializeJson(in, r.body) || !in.is<JsonObject>()) return fail(400, "Bad request");
      std::map<std::string, Value> v;
      for (JsonPairConst kv : in.as<JsonObjectConst>()) v[kv.key().c_str()] = from_json(kv.value());
      return result(core_.set_settings(id, v, err), err);
    }
    return fail(404, "Not found");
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
