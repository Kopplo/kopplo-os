#include "kopplo/ble.h"
#include <algorithm>
#include "kopplo/platform.h"

namespace kopplo {

// Each is sent when the one before it has been answered.
static const std::string COMMANDS[] = {
    std::string("\x01\x03\x0c\x00", 4),                                                  // begin again
    std::string("\x01\x01\x0c\x08\xff\xff\xfb\xff\x07\xf8\xbf\x3d", 12),                 // tell about everything, also Low Energy
    std::string("\x01\x01\x20\x08\x1f\x00\x00\x00\x00\x00\x00\x00", 12),
    std::string("\x01\x0b\x20\x07\x00", 5) + (char) Ble::INTERVAL + (char) (Ble::INTERVAL >> 8) + (char) Ble::WINDOW + (char) (Ble::WINDOW >> 8) + std::string("\x00\x00", 2),      // only listen
    std::string("\x01\x0c\x20\x02\x01\x00", 6),                                          // on, and repeat what is heard again
};
static constexpr int LAST = sizeof(COMMANDS) / sizeof(COMMANDS[0]) - 1;

void Ble::send_(int step) { platform_.ble_send(COMMANDS[step]); }

void Ble::want(std::set<uint16_t> services, std::set<uint16_t> companies) {
  std::lock_guard<std::mutex> g(mu_);
  services_ = std::move(services);
  companies_ = std::move(companies);
  known_.clear();                                      // whoever is new wants to hear it all
}

void Ble::work() {
  bool wanted;
  { std::lock_guard<std::mutex> g(mu_); wanted = !services_.empty() || !companies_.empty(); }
  const uint32_t now = platform_.millis();
  if (!wanted) {
    if (state_ == State::Off) return;
    platform_.ble_send(std::string("\x01\x0c\x20\x02\x00\x00", 6));
    platform_.ble_close();
    state_ = State::Off;
    return;
  }
  if (state_ == State::Listening) {                    // ten minutes without a sound: the radio chip may have been restarted
    if (heard_ != heard_before_) { heard_before_ = heard_; looked_at_ = now; }
    if (now - looked_at_ < DEAF_MS) return;
    looked_at_ = now;
    state_ = State::Off;
  }
  if (state_ != State::Off && now - asked_at_ < (tries_ < 4 ? ANSWER_MS : 60000)) return;
  if (state_ == State::Off) tries_ = 0;
  // Radio chips with older software are awake already, newer ones have to be asked for it.
  if (!platform_.ble_open(tries_ == 1, [this](const uint8_t *p, size_t n) { feed(p, n); })) { state_ = State::Silent; tries_ = 4; asked_at_ = now; return; }
  state_ = ++tries_ > 3 ? State::Silent : State::Starting;
  asked_at_ = now;
  looked_at_ = now;
  send_(0);
}

void Ble::feed(const uint8_t *p, size_t n) {
  if (n < 3 || p[0] != 4 || (size_t) p[2] + 3 > n) return;      // 4: an event
  const uint8_t event = p[1], size = p[2];
  p += 3;
  if (event == 0x0E && size >= 4) {                    // a command has been carried out
    if (state_ == State::Off) return;                  // the answer to switching it off
    const int command = p[1] | p[2] << 8;
    for (int i = 0; i <= LAST; i++) {
      if (command != ((uint8_t) COMMANDS[i][1] | (uint8_t) COMMANDS[i][2] << 8)) continue;
      if (i == LAST && p[3] == 0) state_ = State::Listening;
      else if (i < LAST) send_(i + 1);
    }
    return;
  }
  if (event != 0x3E || size < 2 || p[0] != 2) return;  // advertisements
  size_t at = 2;
  for (int i = 0; i < p[1]; i++) {
    if (at + 9 > size) return;
    const uint8_t *a = p + at + 2;
    const size_t length = p[at + 8];
    if (at + 9 + length + 1 > size) return;
    char address[13];
    snprintf(address, sizeof(address), "%02x%02x%02x%02x%02x%02x", a[5], a[4], a[3], a[2], a[1], a[0]);
    report_(address, (int8_t) p[at + 9 + length], p + at + 9, length);
    at += 10 + length;
  }
}

void Ble::report_(const std::string &address, int rssi, const uint8_t *p, size_t n) {
  std::string name;
  for (size_t at = 0; at + 1 < n && p[at];) {
    const size_t l = p[at];
    if (at + 1 + l > n) return;
    if (p[at + 1] == 8 || p[at + 1] == 9) name.assign((const char *) p + at + 2, l - 1);
    at += 1 + l;
  }
  for (size_t at = 0; at + 1 < n && p[at]; at += 1 + p[at]) {
    const uint8_t l = p[at], kind = p[at + 1];
    if ((kind != 0x16 && kind != 0xFF) || l < 3) continue;
    Advert a;
    a.company = kind == 0xFF;
    a.id = p[at + 2] | p[at + 3] << 8;
    a.data.assign((const char *) p + at + 4, l - 3);
    {
      std::lock_guard<std::mutex> g(mu_);
      heard_++;
      if (!(a.company ? companies_ : services_).count(a.id)) continue;
      const uint32_t now = platform_.millis();
      const size_t hash = std::hash<std::string>()(a.data);
      char key[24];
      snprintf(key, sizeof(key), "%s%c%04x", address.c_str(), a.company ? 'c' : 's', a.id);
      auto k = known_.find(key);
      if (k != known_.end() && k->second.hash == hash && now - k->second.at < REPEAT_MS) continue;
      if (now - second_ > 1000) { second_ = now; in_second_ = 0; }
      if (++in_second_ > PER_SECOND) continue;         // a crowd: the rest is heard next time
      if (k == known_.end() && known_.size() >= MAX_KNOWN)
        known_.erase(std::min_element(known_.begin(), known_.end(), [&](auto &x, auto &y) { return now - x.second.at > now - y.second.at; }));
      known_[key] = {hash, now};
    }
    a.address = address;
    a.name = name;
    a.rssi = rssi;
    if (on_advert) on_advert(std::move(a));
  }
}

}  // namespace kopplo
