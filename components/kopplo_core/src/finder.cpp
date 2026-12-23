#include "kopplo/finder.h"
#include <algorithm>
#include "kopplo/core.h"

namespace kopplo {

static std::string small(std::string s) { for (char &c : s) c = tolower((unsigned char) c); return s; }
static std::string service_of(const std::string &pattern) { return pattern.substr(0, pattern.find(':')); }

bool Finder::valid(const std::string &p) {
  size_t dot = p.find("._"), end = p.find(':');
  if (p.size() > 60 || p[0] != '_' || dot == std::string::npos || (end != std::string::npos && end + 1 == p.size())) return false;
  std::string net = p.substr(dot, end == std::string::npos ? end : end - dot);
  return dot > 1 && (net == "._tcp" || net == "._udp") && std::all_of(p.begin() + 1, p.begin() + dot, [](unsigned char c) { return isalnum(c) || c == '-' || c == '_'; });
}

bool Finder::fits_(const std::string &id, const Neighbour &n) {
  for (const std::string &p : core_.catalog.finds().at(id).patterns)
    if (service_of(p) == n.service && (p.size() == n.service.size() || small(n.name).compare(0, p.size() - n.service.size() - 1, small(p.substr(n.service.size() + 1))) == 0)) return true;
  return false;
}

const std::vector<Finder::Match> &Finder::matches() {
  matches_.clear();
  auto &finds = core_.catalog.finds();
  uint32_t now = core_.platform().millis() | 1;
  if (look && !finds.empty() && !looking_ && (!at_ || now - at_ > AGAIN)) {
    std::set<std::string> services;
    for (auto &f : finds) for (const std::string &p : f.second.patterns) services.insert(service_of(p));
    at_ = now;
    looking_ = true;
    look({services.begin(), services.end()});
  }
  for (auto &f : finds) {
    auto p = core_.packages().find(f.first);
    Match m{f.first, f.second.name, p != core_.packages().end(), {}};
    if (ignored.count(m.id)) continue;
    for (const Neighbour &n : all_) {
      if (!fits_(m.id, n) || std::any_of(m.devices.begin(), m.devices.end(), [&](const Neighbour &x) { return x.address == n.address; })) continue;
      bool known = false;
      if (m.installed) {
        for (const SettingDef &d : p->second.manifest.settings) {
          auto v = p->second.settings.find(d.key);
          if (v == p->second.settings.end() || v->second.type != ValueType::Text) continue;
          // One address that is set is enough; in a list this one must be there.
          known |= d.suggest == "address" || (d.suggest == "addresses" && (", " + v->second.text + ",").find(" " + n.address + ",") != std::string::npos);
        }
      }
      if (!known) m.devices.push_back(n);
    }
    if (!m.devices.empty()) matches_.push_back(std::move(m));
  }
  return matches_;
}

void Finder::heard(std::vector<Neighbour> all) {
  looking_ = false;
  all_ = std::move(all);
  core_.touch();
}

std::string Finder::addresses(const std::string &id, bool every) {
  std::string s;
  if (!core_.catalog.finds().count(id)) return s;
  for (const Neighbour &n : all_) {
    if (!fits_(id, n) || (", " + s + ",").find(" " + n.address + ",") != std::string::npos) continue;
    s += (s.empty() ? "" : ", ") + n.address;
    if (!every) break;
  }
  return s;
}

bool Finder::add(const std::string &id, std::string &err) {
  auto p = core_.packages().find(id);
  if (p == core_.packages().end()) { err = "not installed"; return false; }
  for (const Match &m : matches()) {
    if (m.id != id) continue;
    for (const SettingDef &d : p->second.manifest.settings) {
      if (d.suggest != "address" && d.suggest != "addresses") continue;
      auto v = p->second.settings.find(d.key);
      std::string text = v == p->second.settings.end() ? "" : v->second.text;
      for (const Neighbour &n : m.devices) if (text.empty() || d.suggest == "addresses") text += (text.empty() ? "" : ", ") + n.address;
      return core_.set_settings(id, {{d.key, Value::string(text)}}, err);
    }
  }
  err = "Not found";
  return false;
}

}  // namespace kopplo
