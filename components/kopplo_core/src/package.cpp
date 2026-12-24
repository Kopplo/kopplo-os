#include "kopplo/package.h"
#include "kopplo/firmware.h"
#include <ArduinoJson.h>
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdio>
#include <cstdlib>

namespace kopplo {

double json_number(double d) {
  if ((double) (float) d != d || std::fabs(d) >= 16777216.0) return d;
  char b[24];
  snprintf(b, sizeof(b), "%.7g", d);
  return strtod(b, nullptr);
}

bool valid_language(const std::string &c) {
  auto is = [&c](size_t i, int (*f)(int)) { return f((unsigned char) c[i]) != 0; };
  if (c.size() != 2 && c.size() != 5) return false;
  return is(0, islower) && is(1, islower) && (c.size() == 2 || (c[2] == '-' && is(3, isupper) && is(4, isupper)));
}

std::string base_of(const std::string &id) {
  const size_t n = id.size();
  return n > 3 && id[n - 2] == '-' && id[n - 1] >= '2' && id[n - 1] <= '9' ? id.substr(0, n - 2) : id;
}
bool valid_id(const std::string &id) { return id.size() >= 2 && valid_key(id); }
bool valid_key(const std::string &id) {
  if (id.empty() || id.size() > 32 || !islower((unsigned char) id[0])) return false;
  return std::all_of(id.begin(), id.end(), [](unsigned char c) { return islower(c) || isdigit(c) || c == '_'; });
}

static bool parse_version(const std::string &s, int v[3]) {
  int n = 0;
  return s.size() <= 20 && sscanf(s.c_str(), "%5d.%5d.%5d%n", &v[0], &v[1], &v[2], &n) == 3 && (size_t) n == s.size() &&
         v[0] >= 0 && v[1] >= 0 && v[2] >= 0;
}

int compare_versions(const std::string &a, const std::string &b) {
  int x[3] = {0, 0, 0}, y[3] = {0, 0, 0};
  parse_version(a, x);
  parse_version(b, y);
  for (int i = 0; i < 3; i++) if (x[i] != y[i]) return x[i] < y[i] ? -1 : 1;
  return 0;
}

bool matches(const std::vector<std::string> &patterns, const std::string &id) {
  for (auto &p : patterns) {
    if (p == "*" || p == id) return true;
    if (p.size() > 2 && p.compare(p.size() - 2, 2, ".*") == 0 && id.compare(0, p.size() - 1, p, 0, p.size() - 1) == 0) return true;
  }
  return false;
}

std::vector<std::string> more_than(const Permissions &now, const Permissions &before) {
  std::vector<std::string> more;
  for (auto &h : now.hosts) if (std::find(before.hosts.begin(), before.hosts.end(), h) == before.hosts.end()) more.push_back("host:" + h);
  for (auto &k : now.own) if (std::find(before.own.begin(), before.own.end(), k) == before.own.end()) more.push_back("own:" + k);
  if (now.lan && !before.lan) more.push_back("lan");
  if (now.bluetooth && !before.bluetooth) more.push_back("bluetooth");
  for (auto &x : now.read) if (!matches(before.read, x) && !matches(before.control, x)) more.push_back("read:" + x);
  for (auto &x : now.control) if (!matches(before.control, x)) more.push_back("control:" + x);
  return more;
}
void read_permissions(JsonVariantConst p, Permissions &out) {
  auto list = [](JsonVariantConst from, std::vector<std::string> &to) { for (JsonVariantConst x : from.as<JsonArrayConst>()) if (to.size() < 30) to.push_back(x | ""); };
  list(p["hosts"], out.hosts);
  list(p["own"], out.own);
  list(p["read"], out.read);
  list(p["control"], out.control);
  out.lan = p["lan"] | false;
  out.bluetooth = p["bluetooth"] | false;
}

std::string host_of(const std::string &url) {
  size_t start = url.find("://");
  if (start == std::string::npos) return "";
  start += 3;
  std::string host = url.substr(start, url.find_first_of(":/?#", start) - start);
  std::transform(host.begin(), host.end(), host.begin(), [](unsigned char c) { return tolower(c); });
  return host;
}

// Strict on purpose: anything unusual (user@host, IPv6, escapes, odd characters) is refused, so this
// check and the HTTP client can never disagree about which host an address means.
bool url_allowed(const std::string &url, const Permissions &p, std::string &err) {
  size_t start;
  bool https = false;
  if (url.compare(0, 8, "https://") == 0) { start = 8; https = true; }
  else if (url.compare(0, 7, "http://") == 0) start = 7;
  else { err = "the address must start with http:// or https://"; return false; }
  for (unsigned char c : url) if (c <= 32 || c >= 127 || c == '\\') { err = "invalid character in the address"; return false; }
  size_t end = url.find_first_of("/?#", start);
  std::string host = url.substr(start, end == std::string::npos ? end : end - start);
  size_t colon = host.find(':');
  if (colon != std::string::npos) {
    std::string port = host.substr(colon + 1);
    if (port.empty() || port.size() > 5 || !std::all_of(port.begin(), port.end(), [](unsigned char c) { return isdigit(c); }) ||
        atoi(port.c_str()) < 1 || atoi(port.c_str()) > 65535) { err = "invalid port"; return false; }
    host.resize(colon);
  }
  if (host.empty() || !std::all_of(host.begin(), host.end(), [](unsigned char c) { return isalnum(c) || c == '.' || c == '-'; })) {
    err = "invalid host name";
    return false;
  }
  std::transform(host.begin(), host.end(), host.begin(), [](unsigned char c) { return tolower(c); });

  unsigned a, b, c, d;
  int n = 0;
  if (sscanf(host.c_str(), "%3u.%3u.%3u.%3u%n", &a, &b, &c, &d, &n) == 4 && (size_t) n == host.size()) {
    char canon[20];
    snprintf(canon, sizeof(canon), "%u.%u.%u.%u", a, b, c, d);
    bool priv = a == 10 || (a == 172 && b >= 16 && b <= 31) || (a == 192 && b == 168);
    if (host != canon || a > 255 || b > 255 || c > 255 || d > 255 || !priv) { err = "not an address on the home network"; return false; }
    if (!p.lan) { err = "this package may not use the home network"; return false; }
    return true;
  }
  if (std::find(p.hosts.begin(), p.hosts.end(), host) == p.hosts.end()) { err = "this package may not contact " + host; return false; }
  if (!https) { err = "internet addresses must use https"; return false; }
  return true;
}

static Value to_value(JsonVariantConst v) {
  if (v.is<bool>()) return Value::boolean(v.as<bool>());
  if (v.is<double>()) return Value::number(json_number(v.as<double>()));
  if (v.is<const char *>()) return Value::string(v.as<const char *>());
  return Value();
}

bool check_setting(const SettingDef &d, const Value &v, std::string &err) {
  if (d.type == "number") {
    if (v.type != ValueType::Number || !std::isfinite(v.num)) { err = d.label + ": needs a number"; return false; }
    if (d.has_range && (v.num < d.min || v.num > d.max)) { err = d.label + ": outside the allowed range"; return false; }
  } else if (d.type == "bool") {
    if (v.type != ValueType::Bool) { err = d.label + ": needs true or false"; return false; }
  } else {
    if (v.type != ValueType::Text || v.text.size() > 1024) { err = d.label + ": needs a text"; return false; }
    if (d.type == "select" && std::find(d.options.begin(), d.options.end(), v.text) == d.options.end()) {
      err = d.label + ": not one of the options";
      return false;
    }
  }
  return true;
}

static bool read_strings(JsonVariantConst v, std::vector<std::string> &out, size_t max, const char *what, std::string &err) {
  if (v.isNull()) return true;
  if (!v.is<JsonArrayConst>() || v.size() > max) { err = std::string(what) + " must be a list"; return false; }
  for (JsonVariantConst x : v.as<JsonArrayConst>()) {
    if (!x.is<const char *>()) { err = std::string(what) + " must be a list of texts"; return false; }
    out.push_back(x.as<const char *>());
  }
  return true;
}

static bool parse_manifest(JsonObjectConst j, Manifest &m, std::string &err) {
  m.id = j["id"] | "";
  m.type = j["type"] | "integration";
  m.name = j["name"] | "";
  m.version = j["version"] | "";
  m.description = j["description"] | "";
  m.license = j["license"] | "";
  m.source = j["source"] | "";
  m.api = j["api"] | 1;
  int kb = j["memory_kb"] | 128;
  int v[3];
  if (!valid_id(m.id) || m.id == Firmware::ID) { err = "invalid package id"; return false; }
  if (m.type != "integration" && m.type != "addon" && m.type != "script") { err = "type must be integration, addon or script"; return false; }
  if (m.name.empty() || m.name.size() > 60) { err = "the package needs a name"; return false; }
  if (!parse_version(m.version, v)) { err = "version must look like 1.2.3"; return false; }
  if (m.api < 1 || m.api > CORE_API) { err = "this package needs a newer Kopplo OS"; return false; }
  if (kb < 48 || kb > 1024) { err = "memory_kb must be 48 to 1024"; return false; }
  m.memory_kb = kb;

  JsonVariantConst p = j["permissions"];
  if (!read_strings(p["hosts"], m.permissions.hosts, 10, "hosts", err)) return false;
  if (!read_strings(p["own"], m.permissions.own, 3, "own", err)) return false;
  if (!read_strings(p["read"], m.permissions.read, 30, "read", err)) return false;
  if (!read_strings(p["control"], m.permissions.control, 30, "control", err)) return false;
  m.permissions.lan = p["lan"] | false;
  m.permissions.bluetooth = p["bluetooth"] | false;
  for (auto &h : m.permissions.hosts) {
    Permissions only;
    only.hosts = {h};
    std::string e;
    if (h.find('.') == std::string::npos || !url_allowed("https://" + h + "/", only, e)) { err = "invalid host '" + h + "'"; return false; }
  }

  JsonArrayConst settings = j["settings"];
  if (settings.size() > 30) { err = "too many settings"; return false; }
  for (JsonObjectConst s : settings) {
    SettingDef d;
    d.key = s["key"] | "";
    d.label = s["label"] | "";
    d.type = s["type"] | "text";
    d.required = s["required"] | false;
    if (!valid_key(d.key) || d.label.empty()) { err = "a setting needs a key and a label"; return false; }
    if (d.type != "text" && d.type != "secret" && d.type != "number" && d.type != "bool" && d.type != "select" && d.type != "entity") {
      err = "unknown setting type '" + d.type + "'";
      return false;
    }
    for (auto &x : m.settings) if (x.key == d.key) { err = "setting '" + d.key + "' is there twice"; return false; }
    d.suggest = s["suggest"] | "";
    d.entity_class = s["class"] | "";
    if (!s["min"].isNull() && !s["max"].isNull()) { d.has_range = true; d.min = s["min"]; d.max = s["max"]; }
    if (!read_strings(s["options"], d.options, 60, "options", err)) return false;
    if (d.type == "select" && d.options.empty()) { err = "setting '" + d.key + "' needs options"; return false; }
    d.fallback = to_value(s["default"]);
    if (d.fallback.available() && !check_setting(d, d.fallback, err)) return false;
    m.settings.push_back(std::move(d));
  }
  for (auto &k : m.permissions.own) {
    if (std::none_of(m.settings.begin(), m.settings.end(), [&](const SettingDef &d) { return d.key == k && (d.type == "text" || d.type == "secret"); })) { err = "own: no text setting '" + k + "'"; return false; }
  }
  return true;
}

bool from_hex(const std::string &s, std::string &out) {
  if (s.empty() || s.size() % 2 || s.size() > 200) return false;
  auto nib = [](char c) { return c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : -1; };
  for (size_t i = 0; i < s.size(); i += 2) {
    int hi = nib(s[i]), lo = nib(s[i + 1]);
    if (hi < 0 || lo < 0) return false;
    out += (char) (hi * 16 + lo);
  }
  return true;
}

bool parse_package(const std::string &file, Platform &platform, Package &out, std::string &err, const std::string &language) {
  if (file.size() > MAX_PACKAGE_BYTES) { err = "the package is too large"; return false; }
  size_t nl = file.find('\n');
  int key_id = 0, n = 0;
  if (nl == std::string::npos || nl > 300 || sscanf(file.c_str(), "KPKG1 %3d %n", &key_id, &n) != 1 || n == 0 || (size_t) n > nl) {
    err = "not a Kopplo package";
    return false;
  }
  std::string sig_hex = file.substr(n, nl - n), body = file.substr(nl + 1);
  out = Package();
  if (sig_hex != "-") {
    std::string sig;
    // A wrong signature is an error, never "treat it as unsigned".
    if (!from_hex(sig_hex, sig) || !platform.verify(body, sig, key_id)) { err = "the signature is not valid"; return false; }
    out.is_signed = true;
  } else {
    out.is_signed = platform.built_in(platform.digest(file));
  }
  JsonDocument doc;
  if (deserializeJson(doc, body) || !doc["manifest"].is<JsonObject>() || !doc["code"].is<const char *>()) {
    err = "the package is damaged";
    return false;
  }
  if (!parse_manifest(doc["manifest"], out.manifest, err)) return false;
  out.code = doc["code"].as<const char *>();
  for (JsonPairConst kv : doc["translations"][language].as<JsonObjectConst>())
    if (kv.value().is<const char *>()) out.words[kv.key().c_str()] = kv.value().as<const char *>();
  return true;
}

}  // namespace kopplo
