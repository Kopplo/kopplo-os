#include "kopplo/link.h"
#include <arpa/inet.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <netinet/tcp.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>
#include <algorithm>
#include <cerrno>
#include <vector>

namespace kopplo {

// ---------------------------------------------------------------- the encryption of ESPHome
static std::string hmac(Crypto &c, const std::string &key, const std::string &data) {
  std::string in(64, '\x36'), out(64, '\x5c');
  for (size_t i = 0; i < key.size(); i++) { in[i] ^= key[i]; out[i] ^= key[i]; }
  return c.digest(out + c.digest(in + data));
}

Noise::Noise(Crypto &crypto, const std::string &key, const std::string &secret) : c_(crypto), shared_(key), secret_(secret) {
  hash_ = chain_ = c_.digest("Noise_NNpsk0_25519_ChaChaPoly_SHA256");
  mix_(std::string("NoiseAPIInit\0\0", 14));
}

std::string Noise::next_(const std::string &data, int n) {
  const std::string t = hmac(c_, chain_, data);
  chain_ = hmac(c_, t, "\x01");
  const std::string second = hmac(c_, t, chain_ + "\x02");
  return n == 1 ? second : second + hmac(c_, t, second + "\x03");
}

std::string Noise::hello() {
  const std::string two = next_(shared_, 2);
  mix_(two.substr(0, 32));
  key_ = two.substr(32);
  const std::string mine = c_.x25519(secret_, "");
  mix_(mine);
  key_ = next_(mine, 1);
  std::string nothing;
  c_.chacha(true, key_, 0, hash_, nothing);
  mix_(nothing);
  return mine + nothing;
}

bool Noise::answer(const std::string &m) {
  if (m.size() < 48) return false;
  const std::string theirs = m.substr(0, 32);
  std::string rest = m.substr(32);
  mix_(theirs);
  key_ = next_(theirs, 1);
  const std::string both = c_.x25519(secret_, theirs);
  secret_.assign(32, '\0');
  if (both.empty()) return false;
  key_ = next_(both, 1);
  if (!c_.chacha(false, key_, 0, hash_, rest)) return false;
  const std::string t = hmac(c_, chain_, "");
  out_ = hmac(c_, t, "\x01");
  in_ = hmac(c_, t, out_ + "\x02");
  return true;
}

// ---------------------------------------------------------------- connections
Links::~Links() { for (auto &l : links_) if (l.second.fd >= 0) ::close(l.second.fd); }

bool Links::idle() { std::lock_guard<std::mutex> g(mu_); return links_.empty(); }

int Links::open(LinkRequest r, LinkHandler h) {
  std::lock_guard<std::mutex> g(mu_);
  if (links_.size() >= MAX) return 0;
  Link &l = links_[++next_];
  l.req = std::move(r);
  l.handler = std::move(h);
  return next_;
}

void Links::close(int id) {
  std::lock_guard<std::mutex> g(mu_);
  auto it = links_.find(id);
  if (it == links_.end()) return;
  it->second.handler = nullptr;
  it->second.gone = true;                              // the worker may be waiting for it just now
}

bool Links::send(int id, int type, const std::string &data) {
  std::lock_guard<std::mutex> g(mu_);
  auto it = links_.find(id);
  if (it == links_.end() || it->second.gone || it->second.state != State::Ready || data.size() > MAX_MESSAGE) return false;
  return put_(it->second, type, data);
}

void Links::end_(Link &l, const std::string &why) {
  if (l.gone) return;
  l.gone = true;
  if (l.handler) l.handler(LinkEvent::Closed, 0, why);
}

void Links::start_(Link &l) {
  l.since = l.heard = now_();
  sockaddr_in a = {};
  a.sin_family = AF_INET;
  a.sin_port = htons(l.req.port);
  if (inet_pton(AF_INET, l.req.host.c_str(), &a.sin_addr) != 1) return end_(l, "invalid address");
  l.fd = socket(AF_INET, SOCK_STREAM, 0);
  if (l.fd < 0) return end_(l, "too many connections");
  fcntl(l.fd, F_SETFL, fcntl(l.fd, F_GETFL, 0) | O_NONBLOCK);
  l.state = State::Connecting;
  if (::connect(l.fd, (sockaddr *) &a, sizeof(a)) != 0 && errno != EINPROGRESS) end_(l, "no connection");
}

void Links::flush_(Link &l) {
  while (!l.out.empty()) {
    ssize_t n = ::send(l.fd, l.out.data(), l.out.size(), MSG_NOSIGNAL | MSG_DONTWAIT);
    if (n > 0) { l.out.erase(0, n); continue; }
    if (n < 0 && (errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR)) return;
    return end_(l, "the connection was lost");
  }
}

static std::string framed(const std::string &s) { return std::string("\x01") + (char) (s.size() >> 8) + (char) s.size() + s; }
static void number(std::string &s, uint32_t v) {
  for (; v > 127; v >>= 7) s += (char) (v | 128);
  s += (char) v;
}

bool Links::put_(Link &l, int type, std::string data) {
  if (l.out.size() + data.size() > MAX_WAITING + MAX_MESSAGE) return false;
  if (!l.req.esphome) {
    l.out += data;
  } else if (l.noise) {
    std::string s = {(char) (type >> 8), (char) type, (char) (data.size() >> 8), (char) data.size()};
    s += data;
    l.noise->seal(s);
    l.out += framed(s);
  } else {
    l.out += '\0';
    number(l.out, (uint32_t) data.size());
    number(l.out, (uint32_t) type);
    l.out += data;
  }
  flush_(l);
  return !l.gone;
}

// What every ESPHome connection needs is answered here; the package gets the rest.
bool Links::message_(Link &l, int type, std::string data) {
  if (l.req.esphome) {
    if (type == 8) return true;                        // it is there
    if (type == 7) return put_(l, 8, "");
    if (type == 5) { put_(l, 6, ""); end_(l, "the device ended the connection"); return false; }
  }
  if (l.handler) l.handler(LinkEvent::Data, type, std::move(data));
  return !l.gone;
}

void Links::read_(Link &l) {
  char b[1460];
  ssize_t n = recv(l.fd, b, sizeof(b), MSG_DONTWAIT);
  if (n < 0 && (errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR)) return;
  if (n <= 0) return end_(l, l.state == State::Hello && l.noise ? "the device does not use encryption, or is busy" : "the connection was lost");
  const uint32_t now = now_();
  l.heard = now;
  l.asked = 0;
  if (l.req.esphome && now - l.counted_from > 10000) { l.counted_from = now; l.counted = 0; }
  l.counted += n;
  if (l.req.esphome && l.counted > FLOOD) return end_(l, "it sends too much");
  if (!l.req.esphome) { message_(l, 0, std::string(b, n)); return; }
  l.in.append(b, n);

  size_t at = 0;
  while (!l.gone && at < l.in.size()) {
    if (l.in[at] != (l.noise ? 1 : 0)) return end_(l, l.noise ? "the device does not use encryption" : l.in[at] == 1 ? "the device needs its encryption key" : "unexpected answer");
    if (l.noise) {
      if (l.in.size() - at < 3) break;
      const size_t size = (uint8_t) l.in[at + 1] << 8 | (uint8_t) l.in[at + 2];
      if (size > MAX_MESSAGE) return end_(l, "it sends too much");
      if (l.in.size() - at - 3 < size) break;
      std::string f = l.in.substr(at + 3, size);
      at += 3 + size;
      if (l.state == State::Hello) {
        if (f.empty() || f[0] != 1) return end_(l, "unknown encryption");
        l.state = State::Answer;
      } else if (l.state == State::Answer) {
        if (f.empty() || f[0] || !l.noise->answer(f.substr(1))) return end_(l, "wrong encryption key");
        l.state = State::Ready;
        if (l.handler) l.handler(LinkEvent::Open, 0, "");
      } else {
        if (!l.noise->open(f) || f.size() < 4) return end_(l, "damaged message");
        const int type = (uint8_t) f[0] << 8 | (uint8_t) f[1];
        if (!message_(l, type, f.substr(4))) break;
      }
      continue;
    }
    uint32_t v[2] = {0, 0};
    size_t p = at + 1;
    bool whole = true;
    for (uint32_t &x : v) {
      int shift = 0;
      for (;; shift += 7) {
        if (p >= l.in.size()) { whole = false; break; }
        const uint8_t c = l.in[p++];
        if (shift > 21) return end_(l, "unexpected answer");
        x |= (uint32_t) (c & 127) << shift;
        if (c < 128) break;
      }
      if (!whole) break;
    }
    if (!whole) break;
    if (v[0] > MAX_MESSAGE) return end_(l, "it sends too much");
    if (l.in.size() - p < v[0]) break;
    std::string f = l.in.substr(p, v[0]);
    at = p + v[0];
    if (!message_(l, (int) v[1], std::move(f))) break;
  }
  l.in.erase(0, at);
}

void Links::work(uint32_t wait_ms) {
  fd_set in, out;
  FD_ZERO(&in);
  FD_ZERO(&out);
  int top = -1;
  {
    std::lock_guard<std::mutex> g(mu_);
    for (auto it = links_.begin(); it != links_.end();) {
      Link &l = it->second;
      if (!l.gone && l.state == State::New) start_(l);
      const uint32_t now = now_();
      if (!l.gone) {
        if (l.state != State::Ready && now - l.since > 8000) end_(l, l.state == State::Connecting ? "no connection" : "no answer");
        else if (l.state == State::Ready && l.req.esphome && now - l.heard > DEAD_MS) end_(l, "no answer");
        else if (l.state == State::Ready && l.req.esphome && now - l.heard > QUIET_MS && !l.asked) { l.asked = 1; put_(l, 7, ""); }
      }
      if (l.gone) {
        if (l.fd >= 0) ::close(l.fd);
        it = links_.erase(it);
        continue;
      }
      // Bytes as they come: no faster than the core can use them. The rest waits at the other side, as TCP is made for.
      if (!l.req.esphome && now - l.counted_from > 1000) { l.counted_from = now; l.counted = 0; }
      if (l.req.esphome || l.counted < STREAM) FD_SET(l.fd, &in);
      if (l.state == State::Connecting || !l.out.empty()) FD_SET(l.fd, &out);
      top = std::max(top, l.fd);
      ++it;
    }
  }
  if (top < 0) return;
  timeval tv = {(time_t) (wait_ms / 1000), (suseconds_t) (wait_ms % 1000 * 1000)};
  if (select(top + 1, &in, &out, nullptr, &tv) <= 0) return;
  std::lock_guard<std::mutex> g(mu_);
  for (auto &x : links_) {
    Link &l = x.second;
    if (l.gone || l.fd < 0) continue;
    if (l.state == State::Connecting) {
      if (!FD_ISSET(l.fd, &out) && !FD_ISSET(l.fd, &in)) continue;
      int failed = 0, on = 1;
      socklen_t n = sizeof(failed);
      if (getsockopt(l.fd, SOL_SOCKET, SO_ERROR, &failed, &n) != 0 || failed) { end_(l, "no connection"); continue; }
      setsockopt(l.fd, IPPROTO_TCP, TCP_NODELAY, &on, sizeof(on));
      setsockopt(l.fd, SOL_SOCKET, SO_KEEPALIVE, &on, sizeof(on));
      l.heard = now_();
      if (l.req.esphome && !l.req.key.empty()) {
        std::string secret(32, '\0');
        crypto_.random(&secret[0], secret.size());
        l.noise.reset(new Noise(crypto_, l.req.key, secret));
        l.req.key.assign(32, '\0');
        l.state = State::Hello;
        l.out = framed("") + framed(std::string(1, '\0') + l.noise->hello());
        flush_(l);
      } else {
        l.state = State::Ready;
        if (l.handler) l.handler(LinkEvent::Open, 0, "");
      }
      continue;
    }
    if (FD_ISSET(l.fd, &out)) flush_(l);
    if (!l.gone && FD_ISSET(l.fd, &in)) read_(l);
  }
}

}  // namespace kopplo
