// Modbus TCP, for the many inverters, heat pumps and ventilation units that speak it, and Modbus RTU through
// an adapter that passes on what it gets (Home Assistant calls it "RTU over TCP"). Plain BSD
// sockets, so the same code runs on the device (lwIP), in the simulator and in the tests.
#pragma once
#include <cstdint>
#include <functional>
#include <map>
#include <string>
#include <vector>

namespace kopplo {

struct ModbusRequest {
  std::string host;                                    // an IPv4 address on the home network
  uint16_t port{502};
  uint8_t unit{1}, function{3};                        // 1, 2 bits; 3 holding, 4 input registers; 5, 6, 15, 16 write
  uint16_t start{0}, count{1};
  std::vector<uint16_t> values;                        // what to write
  uint32_t timeout_ms{5000};
  bool rtu{false};                                     // as on the RS485 wire, with a checksum
  uint32_t settle_ms{0};                               // some devices need a rest after connecting
};
struct ModbusResponse {
  std::string data;                                    // the registers as they came: two bytes each, high byte first
  std::string error;                                   // empty: it went well
  int exception{0};                                    // the device's own error number
};
using ModbusDone = std::function<void(ModbusResponse)>;

// Keeps one connection per device open and does one request at a time: many devices accept only a
// single client and dislike being called up again and again. Used by one thread.
class ModbusTcp {
 public:
  static constexpr size_t MAX_OPEN = 8;
  static constexpr uint32_t IDLE_MS = 180000, RETRY_MS = 15000;
  using Clock = std::function<uint32_t()>;             // milliseconds
  using Sleep = std::function<void(uint32_t)>;
  ModbusTcp(Clock now, Sleep sleep) : now_(std::move(now)), sleep_(std::move(sleep)) {}
  ~ModbusTcp();
  ModbusResponse transact(const ModbusRequest &r);
  void close_idle();                                   // call now and then
  void close_all();
  size_t open() const { return links_.size(); }

 private:
  struct Link { int fd{-1}; uint32_t used{0}, blocked_until{0}; bool blocked{false}; };
  bool connect_(Link &l, const ModbusRequest &r, std::string &err);
  ModbusResponse rtu_(Link &l, const std::vector<uint8_t> &q, const ModbusRequest &r, bool &again);
  bool receive_(int fd, uint8_t *p, size_t n, uint32_t deadline);
  static void close_(Link &l);

  Clock now_;
  Sleep sleep_;
  std::map<std::string, Link> links_;
  uint16_t transaction_{0};
};

}  // namespace kopplo
