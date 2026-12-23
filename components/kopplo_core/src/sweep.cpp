#include "kopplo/sweep.h"
#include <ArduinoJson.h>
#include <arpa/inet.h>
#include <fcntl.h>
#include <netinet/in.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>
#include <algorithm>
#include <cerrno>
#include <chrono>

namespace kopplo {

static constexpr size_t AT_ONCE = 8;                   // the hub has few sockets, and others need them too
static constexpr size_t MOST = 8192;                   // of an answer

static uint32_t now_ms() { return (uint32_t) std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
static std::string text_of(uint32_t ip) { return std::to_string(ip >> 24) + "." + std::to_string(ip >> 16 & 255) + "." + std::to_string(ip >> 8 & 255) + "." + std::to_string(ip & 255); }
static int begin(uint32_t ip, uint16_t port, bool &open) {
  int fd = socket(AF_INET, SOCK_STREAM, 0);
  if (fd < 0) return -1;
  fcntl(fd, F_SETFL, fcntl(fd, F_GETFL, 0) | O_NONBLOCK);
  sockaddr_in a = {};
  a.sin_family = AF_INET;
  a.sin_port = htons(port);
  a.sin_addr.s_addr = htonl(ip);
  open = ::connect(fd, (sockaddr *) &a, sizeof(a)) == 0;
  if (!open && errno != EINPROGRESS) { ::close(fd); return -1; }
  return fd;
}
static bool ready(int fd, bool write, int32_t ms) {
  if (ms <= 0) return false;
  fd_set set;
  FD_ZERO(&set);
  FD_SET(fd, &set);
  timeval tv = {ms / 1000, (ms % 1000) * 1000};
  return select(fd + 1, write ? nullptr : &set, write ? &set : nullptr, nullptr, &tv) > 0;
}
static bool connected(int fd) {
  int failed = 0;
  socklen_t n = sizeof(failed);
  return getsockopt(fd, SOL_SOCKET, SO_ERROR, &failed, &n) == 0 && !failed;
}

// The body of the answer, or "" when there is none that fits.
static std::string get(uint32_t ip, uint16_t port, const std::string &path) {
  uint32_t end = now_ms() + 3000;
  bool open = false;
  int fd = begin(ip, port, open);
  if (fd < 0) return "";
  std::string s = "GET " + path + " HTTP/1.0\r\nHost: " + text_of(ip) + "\r\nConnection: close\r\n\r\n", in;
  bool ok = (open || (ready(fd, true, end - now_ms()) && connected(fd))) && send(fd, s.data(), s.size(), MSG_NOSIGNAL) == (ssize_t) s.size();
  char b[512];
  while (ok && in.size() < MOST && ready(fd, false, end - now_ms())) {
    ssize_t n = recv(fd, b, sizeof(b), 0);
    if (n <= 0) break;
    in.append(b, n);
  }
  ::close(fd);
  size_t body = in.find("\r\n\r\n");
  return in.compare(0, 5, "HTTP/") == 0 && in.compare(8, 5, " 200 ") == 0 && body != std::string::npos ? in.substr(body + 4) : "";
}

// Who has a web server at all: a few addresses at a time, each batch over as soon as all have said something.
static std::vector<uint32_t> servers(uint32_t own, uint16_t port, uint32_t wait_ms) {
  struct Try { uint32_t ip; int fd; };
  std::vector<uint32_t> found;
  for (uint32_t next = 1; next < 255;) {
    std::vector<Try> batch;
    for (; next < 255 && batch.size() < AT_ONCE; next++) {
      uint32_t ip = (own & 0xFFFFFF00) | next;
      if (ip == own) continue;
      bool open = false;
      int fd = begin(ip, port, open);
      if (fd < 0) continue;
      if (open) { found.push_back(ip); ::close(fd); } else batch.push_back({ip, fd});
    }
    for (uint32_t end = now_ms() + wait_ms; !batch.empty();) {
      int32_t left = (int32_t) (end - now_ms());
      if (left <= 0) break;
      fd_set set;
      FD_ZERO(&set);
      int top = 0;
      for (auto &t : batch) { FD_SET(t.fd, &set); top = std::max(top, t.fd); }
      timeval tv = {left / 1000, (left % 1000) * 1000};
      if (select(top + 1, nullptr, &set, nullptr, &tv) <= 0) break;
      for (size_t i = batch.size(); i--;) if (FD_ISSET(batch[i].fd, &set)) {
        if (connected(batch[i].fd)) found.push_back(batch[i].ip);
        ::close(batch[i].fd);
        batch.erase(batch.begin() + i);
      }
    }
    for (auto &t : batch) ::close(t.fd);
  }
  std::sort(found.begin(), found.end());
  return found;
}

std::vector<Neighbour> sweep(uint32_t own, const std::vector<std::string> &questions, uint16_t port, uint32_t wait_ms) {
  std::vector<Neighbour> all;
  if (questions.empty() || !own) return all;
  for (uint32_t ip : servers(own, port, wait_ms)) {
    for (const std::string &q : questions) {           // "GET /path key"
      size_t end = q.find(' ', 4);
      std::string body = get(ip, port, q.substr(4, end - 4));
      JsonDocument d;
      if (body.empty() || deserializeJson(d, body, DeserializationOption::NestingLimit(8)) || d[q.substr(end + 1)].isNull()) continue;
      std::string name;
      for (const char *k : {"name", "id", "type"}) if (name.empty()) name = d[k] | "";
      if (name.size() > 60) name.resize(60);
      all.push_back({q, name.empty() ? text_of(ip) : name, text_of(ip)});
      break;
    }
  }
  return all;
}

}  // namespace kopplo
