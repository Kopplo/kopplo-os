// Listens to small Bluetooth sensors that call out their values by themselves. The hub only listens: it does not
// connect, does not pair and does not send. Without a Bluetooth stack: a handful of HCI commands is all it takes.
#pragma once
#include <cstdint>
#include <functional>
#include <map>
#include <mutex>
#include <set>
#include <string>

namespace kopplo {

class Platform;

struct Advert {
  std::string address;                                 // a4c138112233
  std::string name;
  int rssi{0};                                         // dBm: -40 is beside the hub, -95 hardly heard
  bool company{false};                                 // id: the maker's number, otherwise a service
  uint16_t id{0};
  std::string data;
};

class Ble {
 public:
  static constexpr uint32_t REPEAT_MS = 30000, ANSWER_MS = 2500, DEAF_MS = 600000;
  static constexpr size_t MAX_KNOWN = 160, PER_SECOND = 25;
  // The radio hears for 30 of every 100 ms, so that Wi-Fi on the same chip has the rest.
  static constexpr uint16_t INTERVAL = 160, WINDOW = 48;      // in 0.625 ms
  enum class State { Off, Starting, Listening, Silent };

  Ble(Platform &platform) : platform_(platform) {}
  // Called on the core's thread: what the packages listen for. Nothing: the radio is off.
  void want(std::set<uint16_t> services, std::set<uint16_t> companies);
  void work();                                         // once a second or more often
  State state() const { return state_; }
  uint32_t heard() const { return heard_; }
  std::function<void(Advert)> on_advert;               // from the radio's thread

  void feed(const uint8_t *p, size_t n);               // one HCI packet, with its kind first

 private:
  struct Known { size_t hash; uint32_t at; };
  void send_(int step);
  void report_(const std::string &address, int rssi, const uint8_t *p, size_t n);
  Platform &platform_;
  std::mutex mu_;
  std::set<uint16_t> services_, companies_;
  std::map<std::string, Known> known_;                 // what was heard last, so that the same is not told again and again
  volatile State state_{State::Off};
  uint32_t asked_at_{0}, second_{0}, heard_{0}, heard_before_{0}, looked_at_{0};
  size_t in_second_{0};
  int tries_{0};
};

}  // namespace kopplo
