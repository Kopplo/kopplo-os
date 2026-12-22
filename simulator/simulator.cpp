// The core as a program on a computer. simulator.py talks to it over stdin and stdout, one JSON
// object per line, and does the network and the web page.
#include <ArduinoJson.h>
#include <malloc.h>
#include <unistd.h>
#include <openssl/evp.h>
#include <openssl/rand.h>
#include <chrono>
#include <condition_variable>
#include <ctime>
#include <iostream>
#include <map>
#include <thread>
#include "kopplo/api.h"
using namespace kopplo;

static void send(const JsonDocument &d) { std::string s; serializeJson(d, s); std::cout << s << std::endl; }
static std::string b64(const std::string &s) {
  std::string o(4 * ((s.size() + 2) / 3) + 1, 0);
  o.resize(EVP_EncodeBlock((uint8_t *) &o[0], (const uint8_t *) s.data(), (int) s.size()));
  return o;
}
static std::string from_b64(const std::string &s) {
  std::string o(3 * (s.size() / 4) + 1, 0);
  int n = EVP_DecodeBlock((uint8_t *) &o[0], (const uint8_t *) s.data(), (int) s.size());
  for (size_t i = s.size(); n > 0 && i > 0 && s[i - 1] == '='; i--) n--;
  o.resize(n < 0 ? 0 : n);
  return o;
}

struct Pc : Platform {
  size_t used = 0;
  std::map<int, HttpDone> open;
  int next = 0;
  uint64_t t0 = clock_us();
  static uint64_t clock_us() { return std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
  uint64_t micros() override { return clock_us() - t0; }
  uint32_t millis() override { return (uint32_t) (micros() / 1000); }
  int64_t now() override { return time(nullptr); }
  void log(char l, const std::string &tag, const std::string &t) override { std::cerr << l << " " << tag << ": " << t << std::endl; }
  void http(HttpRequest r, HttpDone done) override {
    open[++next] = std::move(done);
    JsonDocument d;
    d["kind"] = "http"; d["id"] = next; d["url"] = r.url; d["method"] = r.method; d["body"] = b64(r.body);
    d["timeout"] = r.timeout_ms / 1000.0; d["max_body"] = r.max_body;
    d["headers"].to<JsonObject>();
    for (auto &h : r.headers) d["headers"][h.first] = h.second;
    send(d);
  }
  void *big_realloc(void *p, size_t n) override {
    size_t old = p ? malloc_usable_size(p) : 0;
    void *q = realloc(p, n);
    if (q) used += malloc_usable_size(q) - old;
    return q;
  }
  void big_free(void *p) override { used -= malloc_usable_size(p); free(p); }
  size_t big_free_bytes() override { return 28 * 1024 * 1024 - used; }        // about what a Tab5 has
  bool verify(const std::string &, const std::string &, int) override { return false; }
  std::string digests;                                  // from simulator.py
  bool built_in(const std::string &d) override {
    std::string h; char x[3];
    for (unsigned char c : d) { snprintf(x, 3, "%02x", c); h += x; }
    return digests.find(h) != std::string::npos;
  }
  void random(void *p, size_t n) override { RAND_bytes((uint8_t *) p, (int) n); }
  std::string stretch(const std::string &pw, const std::string &salt) override {
    std::string out(32, 0);
    PKCS5_PBKDF2_HMAC(pw.data(), (int) pw.size(), (const uint8_t *) salt.data(), (int) salt.size(), 10000, EVP_sha256(), 32, (uint8_t *) &out[0]);
    return out;
  }
  std::string digest(const std::string &d) override {
    std::string o(32, 0);
    EVP_Digest(d.data(), d.size(), (uint8_t *) &o[0], nullptr, EVP_sha256(), nullptr);
    return o;
  }
};

int main(int argc, char **argv) {
  static Pc pc;
  static Core core(pc, argv[1]);
  static Api api(core, argv[1]);
  static std::mutex mu;
  static std::condition_variable cv;
  static bool woken = false;
  core.on_wake([] { std::lock_guard<std::mutex> l(mu); woken = true; cv.notify_one(); });
  // A make-believe Wi-Fi: "Home" works with any password but "wrong", after three seconds.
  static std::string ssid, state = "idle";
  static uint64_t joined = 0;
  if (argc > 2) pc.digests = argv[2];
  api.join_wifi = [](const std::string &s, const std::string &p, std::string &) {
    ssid = s; joined = pc.micros(); state = p == "wrong" ? "wrong_password" : s != "Home" ? "not_found" : "connected";
    return true;
  };
  api.list_wifi = [] {
    return std::string(R"({"scanning":false,"networks":[{"ssid":"Home","signal":-48,"secure":true},{"ssid":"Neighbour <b>5</b>","signal":-71,"secure":true},{"ssid":"Café guest","signal":-83,"secure":false}]})");
  };
  api.network_info = [] {
    std::string now = joined && pc.micros() - joined < 3000000 ? "connecting" : state;
    JsonDocument d;
    d["online"] = now == "connected"; d["wifi"] = now; d["ssid"] = now == "connected" ? ssid : ""; d["wanted"] = ssid; d["signal"] = -48;
    d["address"] = now == "connected" ? "localhost:8080" : "";
    std::string s;
    serializeJson(d, s);
    return s.substr(1, s.size() - 2);
  };
  std::string err;
  api.start();
  if (!core.start(err)) { std::cerr << err << std::endl; return 1; }
  std::thread([] {
    std::string line;
    while (std::getline(std::cin, line)) core.post([line] {
      JsonDocument d;
      if (deserializeJson(d, line)) return;
      int id = d["id"];
      if (d["kind"] == "http") {
        HttpResponse r;
        r.status = d["status"]; r.error = d["error"] | ""; r.body = from_b64(d["body"] | "");
        auto it = pc.open.find(id);
        if (it != pc.open.end()) { auto done = std::move(it->second); pc.open.erase(it); done(std::move(r)); }
        return;
      }
      ApiRequest q;
      q.method = d["method"] | ""; q.path = d["path"] | ""; q.body = d["body"] | ""; q.token = d["token"] | ""; q.setup_network = d["setup_network"] | false; q.host = d["host"] | ""; q.origin = d["origin"] | "";
      ApiResponse a = api.handle(q);
      JsonDocument o;
      o["kind"] = "api"; o["id"] = id; o["status"] = a.status; o["body"] = a.body; o["new_token"] = a.new_token; o["clear_token"] = a.clear_token;
      send(o);
    });
    _exit(0);
  }).detach();
  for (;;) {
    uint32_t wait = core.loop();
    std::unique_lock<std::mutex> l(mu);
    cv.wait_for(l, std::chrono::milliseconds(wait), [] { return woken; });
    woken = false;
  }
}
