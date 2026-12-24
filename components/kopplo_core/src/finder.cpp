#include "kopplo/finder.h"
#include <algorithm>
#include "kopplo/core.h"

namespace kopplo {

static std::string small(std::string s) { for (char &c : s) c = tolower((unsigned char) c); return s; }
static std::string service_of(const std::string &pattern) { return pattern[0] == '_' ? pattern.substr(0, pattern.find(':')) : pattern; }

bool Finder::valid(const std::string &p) {
  if (question_(p)) {                                  // a path and a key, and nothing that could make another request of it
    size_t key = p.find(' ', 4);
    return p.size() <= 60 && p[4] == '/' && key != std::string::npos && key + 1 < p.size() && p.find(' ', key + 1) == std::string::npos &&
           std::all_of(p.begin(), p.end(), [](unsigned char c) { return c >= ' ' && c < 127; });
  }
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
    for (auto &f : finds) for (const std::string &p : f.second.patterns) if (!question_(p)) services.insert(service_of(p));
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
      for (auto &kv : core_.packages()) if (base_of(kv.first) == m.id) {
        for (const SettingDef &d : kv.second.manifest.settings) {
          auto v = kv.second.settings.find(d.key);
          if (v == kv.second.settings.end() || v->second.type != ValueType::Text) continue;
          // A name instead of an address can be any device, so nothing more is offered then.
          known |= d.suggest == "address" ? v->second.text == n.address || v->second.text.find_first_not_of("0123456789.") != std::string::npos
                                          : d.suggest == "addresses" && (", " + v->second.text + ",").find(" " + n.address + ",") != std::string::npos;
        }
      }
      if (!known) m.devices.push_back(n);
    }
    if (!m.devices.empty()) matches_.push_back(std::move(m));
  }
  return matches_;
}

bool Finder::search(std::string &err) {
  if (searching_) return true;
  std::set<std::string> questions;
  for (auto &f : core_.catalog.finds()) for (const std::string &p : f.second.patterns) if (question_(p)) questions.insert(p);
  if (!ask_all || questions.empty()) { err = "There is nothing to search for"; return false; }
  at_ = 0;                                             // and listen again
  searching_ = true;
  searched_ = -1;
  core_.touch();
  ask_all({questions.begin(), questions.end()});
  return true;
}

void Finder::heard(std::vector<Neighbour> all, bool from_search) {
  uint32_t now = core_.platform().millis();
  if (from_search) {
    searching_ = false;
    searched_ = (int) all.size();
    searched_at_ = now;
  } else looking_ = false;
  if (searched_ >= 0 && now - searched_at_ > REMEMBER) searched_ = -1;
  for (Neighbour &n : all) n.at = now;
  for (Neighbour &old : all_) {
    bool again = std::any_of(all.begin(), all.end(), [&](const Neighbour &n) { return n.service == old.service && n.address == old.address; });
    if (!again && now - old.at < REMEMBER) all.push_back(std::move(old));
  }
  if (all.size() > 200) all.resize(200);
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
      if (d.suggest == "address" && !text.empty()) {   // one more of the same kind: the package once again
        std::string added;
        return core_.add_again(id, added, err) && core_.set_settings(added, {{d.key, Value::string(m.devices.front().address)}}, err);
      }
      for (const Neighbour &n : m.devices) if (text.empty() || d.suggest == "addresses") text += (text.empty() ? "" : ", ") + n.address;
      return core_.set_settings(id, {{d.key, Value::string(text)}}, err);
    }
  }
  err = "Not found";
  return false;
}

}  // namespace kopplo
