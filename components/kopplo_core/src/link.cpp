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
  l.id = next_;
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
  for (auto &x : links_) if (x.second.from == id) { x.second.handler = nullptr; x.second.gone = true; }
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
  if (l.handler && !(l.from && l.state != State::Ready)) l.handler(l.id, LinkEvent::Closed, 0, why);      // a visitor who never came in is not mentioned
}

void Links::start_(Link &l) {
  l.since = l.heard = now_();
  sockaddr_in a = {};
  a.sin_family = AF_INET;
  a.sin_port = htons(l.req.port);
  if (!l.req.listen && inet_pton(AF_INET, l.req.host.c_str(), &a.sin_addr) != 1) return end_(l, "invalid address");
  l.fd = socket(AF_INET, l.req.udp ? SOCK_DGRAM : SOCK_STREAM, 0);
  if (l.fd < 0) return end_(l, "too many connections");
  fcntl(l.fd, F_SETFL, fcntl(l.fd, F_GETFL, 0) | O_NONBLOCK);
  if (l.req.listen) {
    int on = 1;
    setsockopt(l.fd, SOL_SOCKET, SO_REUSEADDR, &on, sizeof(on));
    if (bind(l.fd, (sockaddr *) &a, sizeof(a)) != 0 || ::listen(l.fd, 2) != 0) return end_(l, "the port is in use");
    l.state = State::Listening;
    return;
  }
  if (int on = 1; l.req.udp) setsockopt(l.fd, SOL_SOCKET, SO_BROADCAST, &on, sizeof(on));      // waking a computer is said to the whole network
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

// ---------------------------------------------------------------- WebSocket, RFC 6455
static std::string sha1(std::string s) {
  uint32_t h[5] = {0x67452301, 0xEFCDAB89, 0x98BADCFE, 0x10325476, 0xC3D2E1F0};
  const uint64_t bits = (uint64_t) s.size() * 8;
  s += (char) 0x80;
  while (s.size() % 64 != 56) s += '\0';
  for (int i = 56; i >= 0; i -= 8) s += (char) (bits >> i);
  auto turn = [](uint32_t v, int n) { return v << n | v >> (32 - n); };
  for (size_t at = 0; at < s.size(); at += 64) {
    uint32_t w[80], a = h[0], b = h[1], c = h[2], d = h[3], e = h[4];
    for (int i = 0; i < 16; i++) w[i] = (uint32_t) (uint8_t) s[at + i * 4] << 24 | (uint32_t) (uint8_t) s[at + i * 4 + 1] << 16 | (uint32_t) (uint8_t) s[at + i * 4 + 2] << 8 | (uint8_t) s[at + i * 4 + 3];
    for (int i = 16; i < 80; i++) w[i] = turn(w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16], 1);
    for (int i = 0; i < 80; i++) {
      const uint32_t f = i < 20 ? ((b & c) | (~b & d)) + 0x5A827999 : i < 40 ? (b ^ c ^ d) + 0x6ED9EBA1 : i < 60 ? ((b & c) | (b & d) | (c & d)) + 0x8F1BBCDC : (b ^ c ^ d) + 0xCA62C1D6;
      const uint32_t t = turn(a, 5) + f + e + w[i];
      e = d; d = c; c = turn(b, 30); b = a; a = t;
    }
    h[0] += a; h[1] += b; h[2] += c; h[3] += d; h[4] += e;
  }
  std::string out;
  for (uint32_t x : h) for (int i = 24; i >= 0; i -= 8) out += (char) (x >> i);
  return out;
}
static std::string base64(const std::string &s) {
  static const char A[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
  std::string out;
  for (size_t i = 0; i < s.size(); i += 3) {
    const uint32_t v = (uint32_t) (uint8_t) s[i] << 16 | (i + 1 < s.size() ? (uint32_t) (uint8_t) s[i + 1] << 8 : 0) | (i + 2 < s.size() ? (uint8_t) s[i + 2] : 0);
    out += A[v >> 18];
    out += A[v >> 12 & 63];
    out += i + 1 < s.size() ? A[v >> 6 & 63] : '=';
    out += i + 2 < s.size() ? A[v & 63] : '=';
  }
  return out;
}
static std::string accepted(const std::string &key) { return base64(sha1(key + "258EAFA5-E914-47DA-95CA-C5AB0DC85B11")); }
// One line of the head of a request or an answer. The name in small letters.
static std::string head(const std::string &all, const std::string &name) {
  for (size_t at = all.find("\r\n"); at != std::string::npos && at + 2 < all.size(); at = all.find("\r\n", at + 2)) {
    const size_t from = at + 2;
    size_t i = 0;
    while (i < name.size() && from + i < all.size() && tolower((uint8_t) all[from + i]) == name[i]) i++;
    if (i < name.size() || all[from + i] != ':') continue;
    const size_t end = all.find("\r\n", from), start = all.find_first_not_of(" \t", from + i + 1);
    return start == std::string::npos || start >= end ? "" : all.substr(start, end - start);
  }
  return "";
}

// Both sides begin with a few lines of HTTP.
void Links::upgrade_(Link &l) {
  const size_t end = l.in.find("\r\n\r\n");
  if (end == std::string::npos) { if (l.in.size() > 4096) end_(l, "unexpected answer"); return; }
  const std::string h = l.in.substr(0, end + 2);
  l.in.erase(0, end + 4);
  if (!l.from) {
    if (h.compare(0, 12, "HTTP/1.1 101") != 0 || head(h, "sec-websocket-accept") != accepted(l.part)) return end_(l, h.compare(0, 12, "HTTP/1.1 401") == 0 ? "a login is needed" : "the device does not accept a WebSocket here");
    l.part.clear();
    l.state = State::Ready;
    if (l.handler) l.handler(l.id, LinkEvent::Open, 0, "");
    return frames_(l);
  }
  const size_t a = h.find(' '), b = h.find(' ', a + 1);
  const std::string key = head(h, "sec-websocket-key"), offers = "," + head(h, "sec-websocket-protocol") + ",";
  std::string plain;
  for (char c : offers) if (c != ' ') plain += c;
  // Web pages may not do this behind the owner's back: a browser says where it comes from, a device does not.
  const bool fine = h.compare(0, 4, "GET ") == 0 && b != std::string::npos && key.size() == 24 && head(h, "origin").empty() && (l.req.protocol.empty() || plain.find("," + l.req.protocol + ",") != std::string::npos);
  if (!fine) {
    l.out = "HTTP/1.1 400 Bad Request\r\nConnection: close\r\nContent-Length: 0\r\n\r\n";
    flush_(l);
    return end_(l, "");
  }
  l.out = "HTTP/1.1 101 Switching Protocols\r\nUpgrade: websocket\r\nConnection: Upgrade\r\nSec-WebSocket-Accept: " + accepted(key) + "\r\n" + (l.req.protocol.empty() ? "" : "Sec-WebSocket-Protocol: " + l.req.protocol + "\r\n") + "\r\n";
  flush_(l);
  if (l.gone) return;
  l.state = State::Ready;
  if (l.handler) l.handler(l.id, LinkEvent::Open, 0, h.substr(a + 1, b - a - 1) + "\n" + l.req.host + "\n" + head(h, "authorization"));
  frames_(l);
}

void Links::frame_(Link &l, int kind, std::string data) {
  l.out += (char) (0x80 | kind);
  const int mask = l.from ? 0 : 0x80;                  // what goes to a server is masked
  if (data.size() < 126) l.out += (char) (mask | data.size());
  else { l.out += (char) (mask | 126); l.out += (char) (data.size() >> 8); l.out += (char) data.size(); }
  if (mask) {
    char m[4];
    crypto_.random(m, 4);
    l.out.append(m, 4);
    for (size_t i = 0; i < data.size(); i++) data[i] ^= m[i & 3];
  }
  l.out += data;
}

void Links::frames_(Link &l) {
  size_t at = 0;
  while (!l.gone && l.in.size() - at >= 2) {
    const uint8_t a = l.in[at], b = l.in[at + 1];
    size_t size = b & 127, p = at + 2;
    if (size == 127) return end_(l, "it sends too much");
    if (size == 126) {
      if (l.in.size() - at < 4) break;
      size = (size_t) (uint8_t) l.in[at + 2] << 8 | (uint8_t) l.in[at + 3];
      p += 2;
    }
    if (size > MAX_MESSAGE || l.part.size() + size > MAX_MESSAGE) return end_(l, "it sends too much");
    if ((a & 0x70) || ((b & 0x80) != 0) != (l.from != 0)) return end_(l, "unexpected answer");
    const size_t mask = b & 0x80 ? 4 : 0;
    if (l.in.size() < p + mask + size) break;
    std::string d = l.in.substr(p + mask, size);
    for (size_t i = 0; mask && i < d.size(); i++) d[i] ^= l.in[p + (i & 3)];
    at = p + mask + size;
    const int kind = a & 15;
    if (kind == 9) { frame_(l, 10, std::move(d)); flush_(l); continue; }
    if (kind == 10) continue;
    if (kind == 8) { frame_(l, 8, d.substr(0, 2)); flush_(l); return end_(l, "the device ended the connection"); }
    if (kind > 2 || (kind == 0) != (l.kind != 0)) return end_(l, "unexpected answer");
    if (kind) l.kind = kind;
    l.part += d;
    if (!(a & 0x80)) continue;
    const int whole = l.kind;
    std::string message = std::move(l.part);
    l.part.clear();
    l.kind = 0;
    if (!message_(l, whole, std::move(message))) return;
  }
  l.in.erase(0, at);
}

// Somebody calls the hub.
void Links::visit_(Link &l) {
  sockaddr_in a = {};
  socklen_t n = sizeof(a);
  const int fd = accept(l.fd, (sockaddr *) &a, &n);
  if (fd < 0) return;
  size_t others = 0;
  for (auto &x : links_) others += x.second.from == l.id && !x.second.gone;
  if (others >= MAX_VISITORS || links_.size() >= MAX) { ::close(fd); return; }
  int on = 1;
  setsockopt(fd, IPPROTO_TCP, TCP_NODELAY, &on, sizeof(on));
  setsockopt(fd, SOL_SOCKET, SO_KEEPALIVE, &on, sizeof(on));
  fcntl(fd, F_SETFL, fcntl(fd, F_GETFL, 0) | O_NONBLOCK);
  char ip[INET_ADDRSTRLEN] = "";
  inet_ntop(AF_INET, &a.sin_addr, ip, sizeof(ip));
  Link &v = links_[++next_];
  v.id = next_;
  v.from = l.id;
  v.req = l.req;
  v.req.listen = false;
  v.req.host = ip;
  v.handler = l.handler;
  v.fd = fd;
  v.since = v.heard = now_();
  v.state = v.req.websocket ? State::Upgrade : State::Ready;
  if (!v.req.websocket) v.handler(v.id, LinkEvent::Open, 0, std::string("\n") + ip + "\n");
}

static std::string framed(const std::string &s) { return std::string("\x01") + (char) (s.size() >> 8) + (char) s.size() + s; }
static void number(std::string &s, uint32_t v) {
  for (; v > 127; v >>= 7) s += (char) (v | 128);
  s += (char) v;
}

bool Links::put_(Link &l, int type, std::string data) {
  if (l.out.size() + data.size() > MAX_WAITING + MAX_MESSAGE) return false;
  if (l.req.udp) return ::send(l.fd, data.data(), data.size(), MSG_NOSIGNAL | MSG_DONTWAIT) == (ssize_t) data.size();
  if (l.req.websocket) {
    frame_(l, type == 2 ? 2 : 1, std::move(data));
  } else if (!l.req.esphome) {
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
  if (l.handler) l.handler(l.id, LinkEvent::Data, type, std::move(data));
  return !l.gone;
}

void Links::read_(Link &l) {
  char b[1460];
  ssize_t n = recv(l.fd, b, sizeof(b), MSG_DONTWAIT);
  if (n < 0 && (errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR)) return;
  if (n <= 0 && l.req.udp) { if (n < 0) end_(l, "no connection"); return; }
  if (n <= 0) return end_(l, l.state == State::Hello && l.noise ? "the device does not use encryption, or is busy" : "the connection was lost");
  const uint32_t now = now_();
  l.heard = now;
  l.asked = 0;
  if (l.req.esphome && now - l.counted_from > 10000) { l.counted_from = now; l.counted = 0; }
  l.counted += n;
  if (l.req.esphome && l.counted > FLOOD) return end_(l, "it sends too much");
  if (!l.req.esphome && !l.req.websocket) { message_(l, 0, std::string(b, n)); return; }
  l.in.append(b, n);
  if (l.req.websocket) return l.state == State::Upgrade ? upgrade_(l) : frames_(l);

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
        if (l.handler) l.handler(l.id, LinkEvent::Open, 0, "");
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
        if (l.state != State::Ready && l.state != State::Listening && now - l.since > 8000) end_(l, l.state == State::Connecting ? "no connection" : "no answer");
        else if (l.state == State::Ready && alive_(l) && now - l.heard > DEAD_MS) end_(l, "no answer");
        else if (l.state == State::Ready && alive_(l) && now - l.heard > QUIET_MS && !l.asked) {
          l.asked = 1;
          if (l.req.esphome) put_(l, 7, ""); else { frame_(l, 9, ""); flush_(l); }
        }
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
    if (l.gone || l.fd < 0 || l.state == State::New) continue;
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
      } else if (l.req.websocket) {
        std::string key(16, '\0');
        crypto_.random(&key[0], key.size());
        l.part = base64(key);                          // until the answer has come
        l.state = State::Upgrade;
        l.out = "GET " + l.req.path + " HTTP/1.1\r\nHost: " + l.req.host + ":" + std::to_string(l.req.port) + "\r\nUpgrade: websocket\r\nConnection: Upgrade\r\nSec-WebSocket-Key: " + l.part + "\r\nSec-WebSocket-Version: 13\r\n" + (l.req.protocol.empty() ? "" : "Sec-WebSocket-Protocol: " + l.req.protocol + "\r\n") + "\r\n";
        flush_(l);
      } else {
        l.state = State::Ready;
        if (l.handler) l.handler(l.id, LinkEvent::Open, 0, "");
      }
      continue;
    }
    if (l.state == State::Listening) { if (FD_ISSET(l.fd, &in)) visit_(l); continue; }
    if (FD_ISSET(l.fd, &out)) flush_(l);
    if (!l.gone && FD_ISSET(l.fd, &in)) read_(l);
  }
}

}  // namespace kopplo
