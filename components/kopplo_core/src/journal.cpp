#include "kopplo/journal.h"
#include <unistd.h>
#include <algorithm>
#include <ArduinoJson.h>
#include "kopplo/core.h"

namespace kopplo {

void Journal::load() {
  std::string s;
  JsonDocument d;
  if (!read_file(file_, s, 128 * 1024) || deserializeJson(d, s)) return;
  for (JsonVariantConst x : d.as<JsonArrayConst>()) {
    if (lines_.size() >= MAX_LINES) break;
    const std::string level = x[2] | "";
    if (level.empty()) continue;
    lines_.push_back({x[0] | (int64_t) 0, x[1] | (int64_t) 0, level[0], x[3] | "", x[4] | "", x[5] | 1u});
  }
}

void Journal::add(char level, const std::string &from, const std::string &text, bool anew) {
  Line line{platform_.now(), platform_.now(), level, from, text.substr(0, MAX_TEXT), 1};
  if (!anew) {
    int n = 0;
    for (auto it = lines_.rbegin(); it != lines_.rend() && n < 20; ++it, n++) {
      if (it->from != line.from || it->text != line.text) continue;
      line.first = it->first ? it->first : line.first;
      line.times = it->times + 1;
      lines_.erase(std::next(it).base());
      break;
    }
  }
  if (lines_.size() >= MAX_LINES) lines_.pop_front();
  lines_.push_back(std::move(line));
  if (!changed_) changed_at_ = platform_.millis();
  changed_ = true;
}

void Journal::clear() {
  lines_.clear();
  changed_ = false;
  unlink(file_.c_str());
}

bool Journal::save() {
  if (!changed_) return true;
  changed_ = false;
  saved_ = true;
  saved_at_ = platform_.millis();
  JsonDocument d;
  JsonArray all = d.to<JsonArray>();
  for (auto &l : lines_) {
    JsonArray x = all.add<JsonArray>();
    x.add(l.first); x.add(l.last); x.add(std::string(1, l.level)); x.add(l.from); x.add(l.text); x.add(l.times);
  }
  std::string s, err;
  serializeJson(d, s);
  return write_file(file_, s, err);
}

uint32_t Journal::work() {
  if (!changed_) return 60000;
  const uint32_t now = platform_.millis();
  int32_t left = (int32_t) (changed_at_ + SAVE_SOON - now);
  if (saved_) left = std::max(left, (int32_t) (saved_at_ + SAVE_AGAIN - now));
  if (left > 0) return (uint32_t) left;
  save();
  return 60000;
}

uint32_t Journal::hour_() const { return (uint32_t) (platform_.micros() / 3600000000ULL); }
void Journal::turn_(Health &h, uint32_t hour) {
  for (uint32_t i = 1; h.hour + i <= hour && i <= (uint32_t) HOURS; i++) h.ok[(h.hour + i) % HOURS] = h.bad[(h.hour + i) % HOURS] = 0;
  h.hour = hour;
}

void Journal::tally(const std::string &package, bool ok, const std::string &why, uint32_t ms) {
  Health &h = health_[package];
  const uint32_t hour = hour_();
  turn_(h, hour);
  uint16_t &n = (ok ? h.ok : h.bad)[hour % HOURS];
  if (n < UINT16_MAX) n++;
  if (ok) {
    h.last_ok = platform_.now();
    h.usual = h.usual ? h.usual * 0.95f + (float) ms * 0.05f : (float) ms;
    h.slowest = std::max(h.slowest, ms);
  } else {
    h.last_bad = platform_.now();
    h.why = why.substr(0, 120);
  }
}

void Journal::count(const std::string &package, uint32_t &ok, uint32_t &bad) const {
  ok = bad = 0;
  auto it = health_.find(package);
  if (it == health_.end()) return;
  Health h = it->second;
  turn_(h, hour_());
  for (int i = 0; i < HOURS; i++) { ok += h.ok[i]; bad += h.bad[i]; }
}

}  // namespace kopplo
