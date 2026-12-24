#include "kopplo/catalog.h"
#include <ArduinoJson.h>
#include <algorithm>
#include <cstring>
#include "kopplo/core.h"

namespace kopplo {

static constexpr uint32_t HOUR = 3600000;

// One package after the other, so that never more than one is in memory as JSON.
struct Text {
  const char *at, *end;
  int read() { return at < end ? (unsigned char) *at++ : -1; }
  size_t readBytes(char *to, size_t n) { n = std::min<size_t>(n, end - at); memcpy(to, at, n); at += n; return n; }
};
static void each(const std::string &json, const JsonDocument *filter, const std::function<bool(JsonObjectConst)> &fn) {
  size_t from = json.find("\"packages\"");
  if (from == std::string::npos || (from = json.find('[', from)) == std::string::npos) return;
  Text t{json.data() + from + 1, json.data() + json.size()};
  for (JsonDocument d; ; ) {
    auto bad = filter ? deserializeJson(d, t, DeserializationOption::Filter(*filter)) : deserializeJson(d, t);
    if (bad || !fn(d.as<JsonObjectConst>())) return;
    while (t.at < t.end && *t.at != ',' && *t.at != ']') t.at++;
    if (t.read() != ',') return;
  }
}

void Catalog::add_(const std::string &json, bool inside) {
  JsonDocument filter;
  for (const char *k : {"id", "type", "name", "description", "category", "version", "countries", "file", "discover", "permissions", "api"}) filter[k] = true;
  filter["translations"][language_] = true;
  each(json, &filter, [&](JsonObjectConst p) {
    Entry e;
    e.id = p["id"] | "";
    e.version = p["version"] | "";
    if (!valid_id(e.id) || e.version.empty()) return true;
    if (!inside) {
      e.file = p["file"] | "";
      // Only a name: it goes behind PLACE.
      if (e.file.empty() || e.file.find('/') != std::string::npos) return true;
      auto have = all_.find(e.id);
      if (have != all_.end() && compare_versions(e.version, have->second.version) <= 0) return true;
    }
    auto say = [&](const char *key) {
      std::string s = p[key] | "";
      const char *w = p["translations"][language_][s];
      return w ? std::string(w) : s;
    };
    e.type = p["type"] | "";
    e.name = say("name");
    e.description = say("description");
    e.category = p["category"] | "";
    e.api = p["api"] | 0;
    read_permissions(p["permissions"], e.permissions);
    for (JsonVariantConst c : p["countries"].as<JsonArrayConst>()) e.countries.push_back(c | "");
    finds_.erase(e.id);
    for (JsonVariantConst x : p["discover"].as<JsonArrayConst>()) if (Finder::valid(x | "")) { Finds &f = finds_[e.id]; f.name = e.name; f.patterns.push_back(x | ""); }
    all_[e.id] = std::move(e);
    return true;
  });
}

const std::map<std::string, Catalog::Entry> &Catalog::all() {
  if (all_.empty() || language_ != core_.language()) {
    language_ = core_.language();
    all_.clear();
    read_ = true;
    if (built_in) add_(built_in("index"), true);
    add_(net_, false);
  }
  uint32_t now = core_.platform().millis() | 1;
  if (!asking_ && (!asked_ || now - asked_ > HOUR)) {
    asked_ = now;
    asking_ = true;
    HttpRequest q;
    q.url = std::string(PLACE) + "index.json";
    q.max_body = 512 * 1024;
    core_.platform().http(std::move(q), [this](HttpResponse r) {
      core_.post([this, r = std::move(r)] {
        asking_ = false;
        if (r.status != 200 || r.body == net_) return;
        net_ = r.body;
        edition_++;
        if (all_.empty()) read_ = false; else add_(net_, false);   // nobody needs it now: both lists are read when somebody does
        core_.touch();
      });
    });
  }
  return all_;
}

const std::map<std::string, Catalog::Finds> &Catalog::finds() {
  if (!read_ || language_ != core_.language()) { all(); forget(); }
  return finds_;
}

std::string Catalog::newer(const std::string &id, const std::string &version) {
  auto &list = all();
  auto e = list.find(id);
  return e != list.end() && compare_versions(e->second.version, version) > 0 ? e->second.version : "";
}

std::string Catalog::inside_(const Entry &e, const char *what) const {
  std::string text;
  JsonDocument filter;
  filter["id"] = filter[what] = true;
  each(built_in ? built_in(e.category) : "", &filter, [&](JsonObjectConst p) {
    if (e.id != (p["id"] | "")) return true;
    text = p[what] | "";
    return false;
  });
  return text;
}
void Catalog::about(const std::string &id, std::function<void(std::string)> done) {
  auto &list = all();
  auto e = list.find(id);
  if (e == list.end()) return done("");
  if (e->second.file.empty()) return done(inside_(e->second, "about"));
  HttpRequest q;
  q.url = PLACE + id + ".md";
  q.max_body = 16384;
  core_.platform().http(std::move(q), [this, done = std::move(done)](HttpResponse r) {
    core_.post([done, r = std::move(r)] { done(r.status == 200 ? r.body : ""); });
  });
}

void Catalog::file(const std::string &id, std::function<void(std::string, std::string)> done) {
  auto &list = all();
  auto e = list.find(id);
  if (e == list.end()) return done("", "Not found");
  if (e->second.file.empty()) {
    std::string file = inside_(e->second, "content");
    return done(file, file.empty() ? "Not found" : "");
  }
  HttpRequest q;
  q.url = PLACE + e->second.file;
  q.max_body = MAX_PACKAGE_BYTES;
  core_.platform().http(std::move(q), [this, done = std::move(done)](HttpResponse r) {
    core_.post([done, r = std::move(r)] { bool ok = r.status == 200; done(ok ? r.body : "", ok ? "" : "Could not download it"); });
  });
}

}  // namespace kopplo
