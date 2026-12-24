// Everything the core needs from the machine it runs on. The core itself is plain C++17, so the
// same code runs on the device (main/platform_esp.cpp) and in the tests on a computer.
#pragma once
#include <cstdint>
#include <functional>
#include <map>
#include <string>
#include "kopplo/link.h"
#include "kopplo/modbus.h"

namespace kopplo {

struct HttpRequest {
  std::string method{"GET"}, url, body;
  std::map<std::string, std::string> headers;
  uint32_t timeout_ms{15000};
  size_t max_body{65536};   // the platform must stop reading above this and report an error
  bool own_certificate{false};      // a device at home that has made its own: nobody can vouch for it
  std::map<std::string, std::string> keep;   // names of answer headers that are wanted, in small letters
  bool urgent{false};       // somebody waits for it: before the routine readings
};
struct HttpResponse {
  int status{0};            // 0 = no answer, see error
  std::string body, error;
  std::map<std::string, std::string> headers;      // those of HttpRequest::keep that came
};
using HttpDone = std::function<void(HttpResponse)>;

class Platform : public Crypto {
 public:
  virtual uint32_t millis() = 0;
  virtual uint64_t micros() = 0;
  virtual int64_t now() = 0;                    // epoch seconds, 0 while the clock is not set
  virtual void log(char level, const std::string &tag, const std::string &text) = 0;
  // Starts the request and returns at once. `done` is called later, from any thread.
  // One at a time for each device, and several devices side by side, see lanes.h.
  // Redirects must NOT be followed: the core only checked the address it was given.
  virtual void http(HttpRequest req, HttpDone done) = 0;
  virtual void modbus(ModbusRequest req, ModbusDone done) = 0;      // the same way
  // A connection that stays open, see link.h. 0: there are too many.
  virtual int link_open(LinkRequest req, LinkHandler handler) = 0;
  virtual bool link_send(int id, int type, const std::string &data) = 0;
  virtual void link_close(int id) = 0;
  // Before a restart: says goodbye to the devices. Many take one client only, and would wait for the old one.
  virtual void hang_up() {}
  // The Bluetooth radio, as HCI packets with their kind in the first byte, see ble.h. false: this hub has none.
  // `wake`: the radio chip did not answer, so ask it to start its Bluetooth. `heard` is called from any thread.
  virtual bool ble_open(bool /*wake*/, std::function<void(const uint8_t *, size_t)> /*heard*/) { return false; }
  virtual bool ble_send(const std::string &) { return false; }
  virtual void ble_close() {}
  // Memory for packages (external RAM on the device). Same contract as realloc/free.
  virtual void *big_realloc(void *p, size_t size) = 0;
  virtual void big_free(void *p) = 0;
  virtual size_t big_free_bytes() = 0;          // what is left of that memory
  virtual std::string start_reason() { return ""; }      // why it started, when that was not planned
  // ECDSA P-256 / SHA-256 signature (DER) made with the Kopplo release key `key_id`.
  virtual bool verify(const std::string &data, const std::string &signature, int key_id) = 0;

  // Is this SHA-256 that of a package that was built into the firmware?
  virtual bool built_in(const std::string &) { return false; }

  // For logging in: a slow password hash (PBKDF2).
  virtual std::string stretch(const std::string &password, const std::string &salt) = 0;
};

}  // namespace kopplo
