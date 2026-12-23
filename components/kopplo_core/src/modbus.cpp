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

void ModbusTcp::close_all() {
  for (auto &l : links_) close_(l.second);
  links_.clear();
}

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

static uint16_t checksum(const uint8_t *p, size_t n) {
  uint16_t c = 0xFFFF;
  while (n--) {
    c ^= *p++;
    for (int i = 0; i < 8; i++) c = c & 1 ? c >> 1 ^ 0xA001 : c >> 1;
  }
  return c;
}

// One question and its answer, the way they look on the wire. There is no number that tells which question an answer
// belongs to, so after anything odd the connection is closed: nothing late can then be taken for the next answer.
ModbusResponse ModbusTcp::rtu_(Link &l, const std::vector<uint8_t> &q, const ModbusRequest &r, bool &again) {
  ModbusResponse out;
  const bool write = r.function >= 5;
  const uint32_t deadline = now_() + r.timeout_ms;
  auto fail = [&](const char *why) { close_(l); out.error = why; return out; };
  std::vector<uint8_t> ask(q.begin() + 6, q.end());
  const uint16_t sum = checksum(ask.data(), ask.size());
  ask.push_back((uint8_t) sum);
  ask.push_back((uint8_t) (sum >> 8));
  if (send(l.fd, ask.data(), ask.size(), MSG_NOSIGNAL) != (ssize_t) ask.size()) { again = true; return fail("the connection was lost"); }
  uint8_t a[260];
  auto more = [&](size_t from, size_t n) { return receive_(l.fd, a + from, n, deadline); };
  if (!more(0, 3)) {
    const bool late = (int32_t) (deadline - now_()) <= 0;
    again = !late && !write;
    return fail(late ? "no answer" : "the connection was lost");
  }
  const bool refused = a[1] == (r.function | 0x80);
  const size_t want = r.function <= 2 ? (r.count + 7) / 8 : r.count * 2;
  if (a[0] != r.unit || (!refused && (a[1] != r.function || (!write && a[2] != want)))) return fail("unexpected answer");
  const size_t size = refused ? 5 : write ? 8 : want + 5;
  if (!more(3, size - 3) || checksum(a, size) != 0) return fail("damaged answer");
  l.used = now_();
  if (refused) {
    out.exception = a[2];
    out.error = "the device refused it (" + std::to_string(a[2]) + ")";
  } else if (!write) {
    out.data.assign((const char *) a + 3, want);
  }
  return out;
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
    if (r.rtu) {
      bool again = false;
      out = rtu_(l, q, r, again);
      if (again && reused) continue;
      return out;
    }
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

// ---------------------------------------------------------------- several at once
void ModbusPool::ask(ModbusRequest req, ModbusDone done) {
  const std::string lane = req.host + ":" + std::to_string(req.port);
  const bool urgent = req.urgent;
  Job job{std::move(req), std::move(done)};
  if (lanes_.put(lane, urgent, std::move(job))) return;
  ModbusResponse r;
  r.error = "too many requests";
  job.done(std::move(r));
}

void ModbusPool::tidy_() {
  for (auto it = lines_.begin(); it != lines_.end();) it = !it->second->busy && now_() - it->second->used > ModbusTcp::IDLE_MS ? lines_.erase(it) : std::next(it);
}
ModbusPool::Line &ModbusPool::line_(const std::string &lane) {
  auto &l = lines_[lane];
  if (l) return *l;
  l.reset(new Line{ModbusTcp(now_, sleep_), now_(), true});
  while (lines_.size() > ModbusTcp::MAX_OPEN) {        // the one that has been quiet the longest makes room
    auto old = lines_.end();
    for (auto it = lines_.begin(); it != lines_.end(); ++it) if (!it->second->busy && (old == lines_.end() || now_() - it->second->used > now_() - old->second->used)) old = it;
    if (old == lines_.end()) break;
    lines_.erase(old);
  }
  return *l;
}

void ModbusPool::work(bool online, uint32_t ms) {
  { std::lock_guard<std::mutex> l(mu_); tidy_(); }
  std::string lane;
  Job job;
  if (!lanes_.take(lane, job, ms)) return;
  ModbusResponse r;
  if (online) {
    Line *line;
    { std::lock_guard<std::mutex> l(mu_); line = &line_(lane); line->busy = true; }
    r = line->tcp.transact(job.req);
    if (job.req.pause_ms) sleep_(std::min<uint32_t>(job.req.pause_ms, 1000));
    std::lock_guard<std::mutex> l(mu_);
    line->busy = false;
    line->used = now_();
  } else {
    r.error = "no connection";
  }
  lanes_.done(lane);
  job.done(std::move(r));
}

void ModbusPool::hang_up(uint32_t ms) {
  lanes_.close(ms);
  std::lock_guard<std::mutex> l(mu_);
  for (auto it = lines_.begin(); it != lines_.end();) it = it->second->busy ? std::next(it) : lines_.erase(it);
}

}  // namespace kopplo
