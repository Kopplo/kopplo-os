// Connections that stay open, for devices that tell things by themselves: plain TCP, UDP, WebSocket, and the native API
// of ESPHome with its encryption (Noise_NNpsk0_25519_ChaChaPoly_SHA256). Also the other way round, for devices that call the hub. Plain BSD sockets, so the same code runs on the device,
// in the simulator and in the tests.
#pragma once
#include <cstdint>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <string>

namespace kopplo {

// What the machine can do faster or more safely than we can.
class Crypto {
 public:
  virtual ~Crypto() = default;
  virtual void random(void *out, size_t n) = 0;
  virtual std::string digest(const std::string &data) = 0;                                       // SHA-256
  virtual std::string x25519(const std::string &secret, const std::string &other) = 0;           // no other: the public half; empty: refused
  // "md5", "sha1" or "sha256"; with a key the HMAC of it. Empty: no such kind.
  virtual std::string hash(const std::string &kind, const std::string &data, const std::string &key) = 0;
  // AES as "ecb", "cbc", "ctr" or "gcm" (its tag at the end), in place and without padding. false: it could not be done, or was not made with this key.
  virtual bool aes(const std::string &mode, bool seal, const std::string &key, const std::string &iv, const std::string &also, std::string &text) = 0;
  // ChaCha20-Poly1305 with the tag at the end, in place. false: the text was not made with this key.
  virtual bool chacha(bool seal, const std::string &key, uint64_t nonce, const std::string &also, std::string &text) = 0;
};

class Noise {
 public:
  Noise(Crypto &crypto, const std::string &key, const std::string &secret);
  std::string hello();
  bool answer(const std::string &message);
  bool seal(std::string &text) { return c_.chacha(true, out_, sent_++, "", text); }
  bool open(std::string &text) { return c_.chacha(false, in_, got_++, "", text); }

 private:
  void mix_(const std::string &data) { hash_ = c_.digest(hash_ + data); }
  std::string next_(const std::string &data, int n);   // a new chain, and one or two keys
  Crypto &c_;
  std::string hash_, chain_, shared_, secret_, key_, in_, out_;
  uint64_t nonce_{0}, sent_{0}, got_{0};
};

struct LinkRequest {
  std::string host;                                    // an IPv4 address on the home network
  uint16_t port{0};
  bool esphome{false};                                 // messages with a type, otherwise bytes as they come
  std::string key;                                     // 32 bytes, or empty: not encrypted
  bool udp{false};                                     // every datagram is one message
  bool listen{false};                                  // wait for others on this port; the host is not used
  bool websocket{false};                               // whole messages, type 1 text and 2 bytes; pings are answered here
  std::string path{"/"}, protocol;                     // of a WebSocket: where, and the subprotocol such as ocpp1.6
};
enum class LinkEvent { Open, Data, Closed };
// Called from the worker's thread. With `listen` every visitor has a number of its own; Open then brings "path\naddress\nauthorization".
using LinkHandler = std::function<void(int link, LinkEvent, int type, std::string data)>;

class Links {
 public:
  static constexpr size_t MAX = 12, MAX_MESSAGE = 32768, MAX_WAITING = 16384, MAX_VISITORS = 4;
  static constexpr uint32_t QUIET_MS = 60000, DEAD_MS = 130000, FLOOD = 400000, STREAM = 80000;
  using Clock = std::function<uint32_t()>;             // milliseconds
  Links(Crypto &crypto, Clock now) : crypto_(crypto), now_(std::move(now)) {}
  ~Links();
  int open(LinkRequest r, LinkHandler h);              // 0: too many
  bool send(int id, int type, const std::string &data);
  void close(int id);                                  // the handler is not called any more
  void work(uint32_t wait_ms);                         // by one thread, again and again
  bool idle();

 private:
  enum class State { New, Connecting, Hello, Answer, Upgrade, Listening, Ready };
  struct Link {
    LinkRequest req;
    LinkHandler handler;
    State state{State::New};
    int fd{-1};
    int id{0}, from{0};                                // from: the one that listens
    bool gone{false};
    int kind{0};                                       // of a message that comes in several frames
    std::string part;
    uint32_t since{0}, heard{0}, asked{0}, counted_from{0}, counted{0};
    std::string in, out;
    std::unique_ptr<Noise> noise;
  };
  void start_(Link &l);
  void read_(Link &l);
  void visit_(Link &l);
  void upgrade_(Link &l);
  void frames_(Link &l);
  void frame_(Link &l, int kind, std::string data);
  bool alive_(const Link &l) const { return l.req.esphome || l.req.websocket; }      // has pings of its own
  bool message_(Link &l, int type, std::string data);
  bool put_(Link &l, int type, std::string data);
  void flush_(Link &l);
  void end_(Link &l, const std::string &why);

  Crypto &crypto_;
  Clock now_;
  std::mutex mu_;
  std::map<int, Link> links_;
  int next_{0};
};

}  // namespace kopplo
