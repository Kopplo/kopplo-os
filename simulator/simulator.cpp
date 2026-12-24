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
#include "../tests/openssl_crypto.h"
#include "kopplo/api.h"
#ifdef SCREEN
#include "screen_sim.h"
#endif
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
  // KOPPLO_START: another day than today, in seconds since 1970, for devices whose answers belong to a day.
  int64_t from = getenv("KOPPLO_START") ? atoll(getenv("KOPPLO_START")) : 0, began = time(nullptr);
  int64_t now() override { return from ? from + time(nullptr) - began : time(nullptr); }
  // A Bluetooth radio, when somebody (tools/devices.py) says what is in the air.
  std::function<void(const uint8_t *, size_t)> radio;
  bool ble_open(bool, std::function<void(const uint8_t *, size_t)> heard) override { if (getenv("KOPPLO_AIR")) radio = std::move(heard); return radio != nullptr; }
  bool ble_send(const std::string &p) override {
    const std::string done = {4, 14, 4, 1, p[1], p[2], 0};
    if (radio) radio((const uint8_t *) done.data(), done.size());
    return true;
  }
  void ble_close() override { radio = nullptr; }
  void log(char l, const std::string &tag, const std::string &t) override { std::cerr << l << " " << tag << ": " << t << std::endl; }
  void http(HttpRequest r, HttpDone done) override {
    open[++next] = std::move(done);
    JsonDocument d;
    d["kind"] = "http"; d["id"] = next; d["url"] = r.url; d["method"] = r.method; d["body"] = b64(r.body);
    d["timeout"] = r.timeout_ms / 1000.0; d["max_body"] = r.max_body;
    d["headers"].to<JsonObject>();
    for (auto &h : r.headers) d["headers"][h.first] = h.second;
    d["keep"].to<JsonArray>();
    for (auto &h : r.keep) d["keep"].add(h.first);
    send(d);
  }
  std::string x25519(const std::string &secret, const std::string &other) override { return openssl_x25519(secret, other); }
  std::string hash(const std::string &kind, const std::string &data, const std::string &key) override { return openssl_hash(kind, data, key); }
  bool aes(const std::string &mode, bool seal, const std::string &key, const std::string &iv, const std::string &also, std::string &text) override { return openssl_aes(mode, seal, key, iv, also, text); }
  bool chacha(bool seal, const std::string &key, uint64_t nonce, const std::string &also, std::string &text) override { return openssl_chacha(seal, key, nonce, also, text); }
  Links links{*this, [] { return (uint32_t) (clock_us() / 1000); }};
  std::once_flag linked;
  int link_open(LinkRequest r, LinkHandler h) override {
    std::call_once(linked, [this] {
      std::thread([this] { for (;;) if (links.idle()) std::this_thread::sleep_for(std::chrono::milliseconds(50)); else links.work(200); }).detach();
    });
    return links.open(std::move(r), std::move(h));
  }
  bool link_send(int id, int type, const std::string &data) override { return links.send(id, type, data); }
  void link_close(int id) override { links.close(id); }
  ModbusPool pool{[] { return (uint32_t) (clock_us() / 1000); }, [](uint32_t ms) { std::this_thread::sleep_for(std::chrono::milliseconds(ms)); }};
  std::once_flag pooled;
  void modbus(ModbusRequest r, ModbusDone done) override {
    std::call_once(pooled, [this] { for (int i = 0; i < 3; i++) std::thread([this] { for (;;) pool.work(true, 1000); }).detach(); });
    pool.ask(std::move(r), std::move(done));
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
  core.finder.look = [](const std::vector<std::string> &) {
    core.post([] { core.finder.heard({{"_shelly._tcp", "shellyplus1pm-a1b2c3", "192.168.1.31"}, {"_shelly._tcp", "shelly2pmg3-d4e5f6", "192.168.1.33"}, {"_hue._tcp", "Hue Bridge - 01AB23", "192.168.1.20"}}); });
  };
  core.finder.ask_all = [](const std::vector<std::string> &) {
    std::thread([] {
      std::this_thread::sleep_for(std::chrono::seconds(4));
      core.post([] { core.finder.heard({{"GET /shelly mac", "Bathroom fan", "192.168.1.31"}, {"GET /shelly mac", "shellyht-9A21", "192.168.1.48"}}, true); });
    }).detach();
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
  static std::string guide;
  const std::string here = __FILE__;
  read_file(here.substr(0, here.rfind("/simulator")) + "/../docs/packages.md", guide, 65536);
  api.mcp.guide = guide.c_str();
  api.restart = [] {};
  static const std::string shipped = std::string(argv[1]) + "/../packages/";
  core.catalog.built_in = [](const std::string &part) { std::string s; read_file(shipped + part + ".json", s, 4 * 1024 * 1024); return s; };
  api.board_load = [] { return std::string(R"("processor":[7,3],"memory_total":33554432,"fast_total":620000,"fast_free":441000,"fast_least":402000,"storage_total":7340032,"storage_used":180224)"); };
  static bool tailscale = false;
  api.set_tailscale = [](bool on, const std::string &key, std::string &err) {
    if (on && key.compare(0, 11, "tskey-auth-") != 0) { err = "That is not a Tailscale auth key. It begins with tskey-auth-"; return false; }
    tailscale = on;
    return true;
  };
  api.hub_info = [] { return std::string(tailscale ? R"("tailscale":{"on":true,"state":"connected","address":"100.64.0.5","expires":1813900000})" : R"("tailscale":{"on":false})"); };
#ifdef SCREEN
  api.default_rotation = 270;
  screen_start(core, api, argc > 3 ? argv[3] : "{}");
#endif
  // A folder "sd" beside the settings is the card; without it there is none.
  static const std::string sd = std::string(argv[1]) + "/sd";
  core.history.card.path = sd;
  core.history.card.mount = [](std::string &) { return access(sd.c_str(), W_OK) == 0 ? HistoryCard::Ok : HistoryCard::None; };
  core.history.card.unmount = [] {};
  core.history.card.space = [](uint64_t &total, uint64_t &free) { total = 15931539456; free = 15818293248; };
  core.history.card.format = [](std::string &err) { err = "the simulator does not erase"; return false; };
  std::thread([] { for (;;) std::this_thread::sleep_for(std::chrono::milliseconds(core.history.work())); }).detach();
  api.start();
  if (!core.start(err)) { std::cerr << err << std::endl; return 1; }
  std::thread([] {
    std::string line;
    while (std::getline(std::cin, line)) core.post([line] {
      JsonDocument d;
      if (deserializeJson(d, line)) return;
      int id = d["id"];
      if (d["kind"] == "air") {
        const std::string p = from_b64(d["packet"] | "");
        if (pc.radio) pc.radio((const uint8_t *) p.data(), p.size());
        return;
      }
#ifdef SCREEN
      if (d["kind"] == "screen") {
        if (d["x"].is<int>()) screen_touch(d["down"], d["x"], d["y"]);
        int w, h, light;
        std::string p = screen_picture(w, h, light);
        std::cout << "{\"kind\":\"screen\",\"id\":" << id << ",\"width\":" << w << ",\"height\":" << h << ",\"light\":" << light
                  << ",\"wrong\":" << (d["check"] ? screen_check() : 0) << ",\"picture\":\"" << (d["picture"] ? b64(p) : "") << "\"}" << std::endl;     // too long for ArduinoJson
        return;
      }
#endif
      if (d["kind"] == "http") {
        HttpResponse r;
        r.status = d["status"]; r.error = d["error"] | ""; for (JsonVariantConst x : d["body"].as<JsonArrayConst>()) r.body += from_b64(x | "");
        for (JsonPair h : d["headers"].as<JsonObject>()) r.headers[h.key().c_str()] = h.value().as<const char *>();
        auto it = pc.open.find(id);
        if (it != pc.open.end()) { auto done = std::move(it->second); pc.open.erase(it); done(std::move(r)); }
        return;
      }
      ApiRequest q;
      q.method = d["method"] | ""; q.path = d["path"] | ""; q.body = d["body"] | ""; q.token = d["token"] | ""; q.setup_network = d["setup_network"] | false; q.host = d["host"] | ""; q.origin = d["origin"] | "";
      q.authorization = d["authorization"] | ""; q.mcp_version = d["mcp_version"] | ""; q.mcp_method = d["mcp_method"] | ""; q.mcp_name = d["mcp_name"] | "";
      ApiResponse a = api.handle(q);
      JsonDocument o;
      o["kind"] = "api"; o["id"] = id; o["status"] = a.status;             // one text holds 64 KB at most: the body in pieces
      for (size_t i = 0; i < a.body.size(); i += 45000) o["body"].add(b64(a.body.substr(i, 45000)));
      o["new_token"] = a.new_token; o["clear_token"] = a.clear_token;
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
