#include "kopplo/modbus.h"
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
#include <cstring>

namespace kopplo {

ModbusTcp::~ModbusTcp() { for (auto &l : links_) close_(l.second); }
void ModbusTcp::close_(Link &l) { if (l.fd >= 0) ::close(l.fd); l.fd = -1; }

void ModbusTcp::close_idle() {
  for (auto it = links_.begin(); it != links_.end();) {
    if (now_() - it->second.used > IDLE_MS) { close_(it->second); it = links_.erase(it); } else ++it;
  }
}

static bool wait_for(int fd, bool write, int32_t ms) {
  if (ms <= 0) return false;
  fd_set set;
  FD_ZERO(&set);
  FD_SET(fd, &set);
  timeval tv = {ms / 1000, (ms % 1000) * 1000};
  return select(fd + 1, write ? nullptr : &set, write ? &set : nullptr, nullptr, &tv) > 0;
}

bool ModbusTcp::connect_(Link &l, const ModbusRequest &r, std::string &err) {
  if (l.blocked && (int32_t) (l.blocked_until - now_()) > 0) { err = "no connection"; return false; }
  l.blocked = false;
  sockaddr_in a = {};
  a.sin_family = AF_INET;
  a.sin_port = htons(r.port);
  if (inet_pton(AF_INET, r.host.c_str(), &a.sin_addr) != 1) { err = "invalid address"; return false; }
  int fd = socket(AF_INET, SOCK_STREAM, 0);
  if (fd < 0) { err = "too many connections"; return false; }
  fcntl(fd, F_SETFL, fcntl(fd, F_GETFL, 0) | O_NONBLOCK);
  int failed = 0, on = 1;
  socklen_t n = sizeof(failed);
  bool ok = ::connect(fd, (sockaddr *) &a, sizeof(a)) == 0 ||
            (errno == EINPROGRESS && wait_for(fd, true, (int32_t) std::min<uint32_t>(r.timeout_ms, 4000)) &&
             getsockopt(fd, SOL_SOCKET, SO_ERROR, &failed, &n) == 0 && !failed);
  if (!ok) {
    ::close(fd);
    // One device that is switched off must not hold up the others at every request.
    l.blocked = true;
    l.blocked_until = now_() + RETRY_MS;
    err = "no connection";
    return false;
  }
  setsockopt(fd, IPPROTO_TCP, TCP_NODELAY, &on, sizeof(on));
  setsockopt(fd, SOL_SOCKET, SO_KEEPALIVE, &on, sizeof(on));
  l.fd = fd;
  if (r.settle_ms) sleep_(std::min<uint32_t>(r.settle_ms, 5000));
  return true;
}

bool ModbusTcp::receive_(int fd, uint8_t *p, size_t n, uint32_t deadline) {
  while (n) {
    if (!wait_for(fd, false, (int32_t) (deadline - now_()))) return false;
    ssize_t k = recv(fd, p, n, 0);
    if (k == 0 || (k < 0 && errno != EAGAIN && errno != EWOULDBLOCK && errno != EINTR)) return false;
    if (k > 0) { p += k; n -= k; }
  }
  return true;
}

ModbusResponse ModbusTcp::transact(const ModbusRequest &r) {
  ModbusResponse out;
  std::vector<uint8_t> q = {0, 0, 0, 0, 0, 0, r.unit, r.function, (uint8_t) (r.start >> 8), (uint8_t) r.start};
  auto put = [&q](uint16_t v) { q.push_back(v >> 8); q.push_back((uint8_t) v); };
  const bool write = r.function == 5 || r.function == 6 || r.function == 15 || r.function == 16, bits = r.function <= 2;
  if (r.function == 5 || r.function == 6) {
    put(r.function == 5 ? (r.values.at(0) ? 0xFF00 : 0) : r.values.at(0));
  } else if (r.function == 16) {
    put((uint16_t) r.values.size());
    q.push_back((uint8_t) (r.values.size() * 2));
    for (uint16_t v : r.values) put(v);
  } else if (r.function == 15) {
    put((uint16_t) r.values.size());
    std::vector<uint8_t> b((r.values.size() + 7) / 8);
    for (size_t i = 0; i < r.values.size(); i++) if (r.values[i]) b[i / 8] |= 1 << (i % 8);
    q.push_back((uint8_t) b.size());
    q.insert(q.end(), b.begin(), b.end());
  } else {
    put(r.count);
  }
  q[4] = (uint8_t) ((q.size() - 6) >> 8);
  q[5] = (uint8_t) (q.size() - 6);

  std::string key = r.host + ":" + std::to_string(r.port);
  if (!links_.count(key) && links_.size() >= MAX_OPEN) {
    auto old = std::min_element(links_.begin(), links_.end(), [this](const auto &a, const auto &b) { return now_() - a.second.used > now_() - b.second.used; });
    close_(old->second);
    links_.erase(old);
  }
  Link &l = links_[key];
  // An open connection can have been closed by the device since the last time. Then once more, on a
  // new one; but a write that may have arrived is never sent twice.
  for (int attempt = 0; attempt < 2; attempt++) {
    bool reused = l.fd >= 0;
    l.used = now_();
    if (!reused && !connect_(l, r, out.error)) return out;
    uint8_t rest[256];
    while (recv(l.fd, rest, sizeof(rest), MSG_DONTWAIT) > 0) {}      // a late answer to an older question
    transaction_++;
    q[0] = (uint8_t) (transaction_ >> 8);
    q[1] = (uint8_t) transaction_;
    const uint32_t deadline = now_() + r.timeout_ms;
    if (send(l.fd, q.data(), q.size(), MSG_NOSIGNAL) != (ssize_t) q.size()) {
      close_(l);
      out.error = "the connection was lost";
      if (reused) continue;
      return out;
    }
    for (;;) {
      uint8_t h[8], body[256];
      if (!receive_(l.fd, h, 8, deadline)) {
        bool late = (int32_t) (deadline - now_()) <= 0;
        close_(l);
        out.error = late ? "no answer" : "the connection was lost";
        if (reused && !late && !write) break;          // try again on a new connection
        return out;
      }
      const size_t len = (h[4] << 8 | h[5]);
      if (h[2] || h[3] || len < 3 || len > 255 || !receive_(l.fd, body, len - 2, deadline)) {
        close_(l);
        out.error = "unexpected answer";
        return out;
      }
      if ((h[0] << 8 | h[1]) != transaction_) continue;     // belongs to an older question
      l.used = now_();
      if (h[7] == (r.function | 0x80)) {
        out.exception = body[0];
        out.error = "the device refused it (" + std::to_string(body[0]) + ")";
        return out;
      }
      const size_t want = write ? 0 : bits ? (r.count + 7) / 8 : r.count * 2;
      if (h[7] != r.function || h[6] != r.unit || (!write && (body[0] != want || len - 3 != want))) {
        close_(l);
        out.error = "unexpected answer";
        return out;
      }
      out.error.clear();
      if (!write) out.data.assign((const char *) body + 1, want);
      return out;
    }
  }
  return out;
}

}  // namespace kopplo
