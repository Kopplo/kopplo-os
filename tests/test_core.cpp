// Runs the real core and the real packages on a computer, with a fake network and clock.
#include <ArduinoJson.h>
#include <openssl/ec.h>
#include <openssl/evp.h>
#include <openssl/rand.h>
#include <arpa/inet.h>
#include <dirent.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <unistd.h>
#include <atomic>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <functional>
#include <map>
#include <set>
#include <sstream>
#include <thread>
#include "openssl_crypto.h"
#include "kopplo/api.h"
#include "kopplo/sweep.h"
using namespace kopplo;

static int checks = 0, failures = 0;
#define CHECK(x) do { checks++; if (!(x)) { failures++; printf("  FAILED %s:%d  %s\n", __FILE__, __LINE__, #x); } } while (0)
#define CHECK_HAS(s, part) do { checks++; if ((s).find(part) == std::string::npos) { failures++; printf("  FAILED %d: '%s' not in '%s'\n", __LINE__, std::string(part).c_str(), (s).c_str()); } } while (0)

struct Fake : Platform {
  std::string x25519(const std::string &secret, const std::string &other) override { return openssl_x25519(secret, other); }
  std::string hash(const std::string &kind, const std::string &data, const std::string &key) override { return openssl_hash(kind, data, key); }
  bool aes(const std::string &mode, bool seal, const std::string &key, const std::string &iv, const std::string &also, std::string &text) override { return openssl_aes(mode, seal, key, iv, also, text); }
  bool chacha(bool seal, const std::string &key, uint64_t nonce, const std::string &also, std::string &text) override { return openssl_chacha(seal, key, nonce, also, text); }
  // Connections: opened by hand, or by what a test puts in `peer`, which gets every message and answers with others.
  struct Peer { LinkRequest req; LinkHandler tell; };
  std::map<int, Peer> links;
  int next_link = 0;
  // The Bluetooth chip: takes the commands and hears what a test lets it hear.
  std::function<void(const uint8_t *, size_t)> radio;
  bool has_radio = false, radio_answers = true;
  std::vector<int> commands;
  bool ble_open(bool, std::function<void(const uint8_t *, size_t)> heard) override { if (has_radio) radio = std::move(heard); return has_radio; }
  bool ble_send(const std::string &p) override {
    commands.push_back((uint8_t) p[1] | (uint8_t) p[2] << 8);
    const std::string done = {4, 14, 4, 1, p[1], p[2], 0};
    if (radio_answers) radio((const uint8_t *) done.data(), done.size());
    return true;
  }
  void ble_close() override { radio = nullptr; }
  void hear(const std::string &address, int rssi, const std::string &parts) {      // address in hex, parts as they are in the air
    std::string p = {4, 62, (char) (12 + parts.size()), 2, 1, 0, 0};
    for (int i = 5; i >= 0; i--) p += (char) strtol(address.substr(i * 2, 2).c_str(), nullptr, 16);
    p += (char) parts.size();
    p += parts + (char) rssi;
    if (radio) radio((const uint8_t *) p.data(), p.size());
  }
  bool link_full = false;                              // no room for one more
  std::string link_error = "no connection";             // empty: it can be reached
  std::string greeting;                                // what the other side says by itself, in pieces
  std::function<void(int id, int type, const std::string &data)> peer;
  std::set<std::string> *where = nullptr;              // which doors of the device are used, see tools/devices.py
  int link_open(LinkRequest r, LinkHandler h) override {
    if (link_full) return 0;
    if (!link_error.empty()) { ++next_link; h(next_link, LinkEvent::Closed, 0, link_error); return next_link; }
    const bool waits = r.listen;
    if (where) where->insert(std::string(r.listen ? "listen" : r.websocket ? "websocket" : r.esphome ? "esphome" : r.udp ? "udp" : "tcp") + "\t" + r.host + "\t" + std::to_string(r.port));
    links[++next_link] = {std::move(r), h};
    if (waits) return next_link;
    h(next_link, LinkEvent::Open, 0, "");
    for (size_t i = 0; i < greeting.size(); i += 100) h(next_link, LinkEvent::Data, 0, greeting.substr(i, 100));
    return next_link;
  }
  bool link_send(int id, int type, const std::string &data) override { if (!links.count(id)) return false; if (peer) peer(id, type, data); return true; }
  void link_close(int id) override { links.erase(id); }
  uint32_t skew = 0;
  int64_t epoch = 1766404800;                           // 2025-12-22 12:00 UTC
  size_t used = 0, blocks = 0, total = 16 * 1024 * 1024;
  std::map<void *, size_t> sizes;
  std::function<HttpResponse(const HttpRequest &)> net;
  std::vector<std::pair<HttpRequest, HttpDone>> waiting;
  bool hold = false;
  EVP_PKEY *key = EVP_EC_gen("P-256");
  ~Fake() override { EVP_PKEY_free(key); }
  static uint64_t real() { return std::chrono::duration_cast<std::chrono::microseconds>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
  uint32_t millis() override { return (uint32_t) (real() / 1000) + skew; }
  uint64_t micros() override { return real(); }
  int64_t now() override { return epoch; }
  void log(char l, const std::string &w, const std::string &t) override { if (getenv("VERBOSE")) printf("    %c %s: %s\n", l, w.c_str(), t.c_str()); }
  void http(HttpRequest r, HttpDone done) override {
    if (hold) { waiting.emplace_back(std::move(r), std::move(done)); return; }
    done(net ? net(r) : HttpResponse{});
  }
  std::function<ModbusResponse(const ModbusRequest &)> bus;
  void modbus(ModbusRequest r, ModbusDone done) override {
    ModbusResponse none;
    none.error = "no connection";
    if (where) where->insert(std::string(r.rtu ? "rtu" : "modbus") + "\t" + r.host + "\t" + std::to_string(r.port) + "\t" + std::to_string(r.unit));
    done(bus ? bus(r) : none);
  }
  void *big_realloc(void *p, size_t n) override {
    size_t old = p ? sizes.at(p) : 0;
    if (used - old + n > total) return nullptr;
    if (p) sizes.erase(p); else blocks++;
    void *q = realloc(p, n);
    sizes[q] = n;
    used += n - old;
    return q;
  }
  void big_free(void *p) override { used -= sizes.at(p); sizes.erase(p); blocks--; free(p); }
  size_t big_free_bytes() override { return total - used; }
  bool verify(const std::string &d, const std::string &sig, int id) override {
    EVP_MD_CTX *c = EVP_MD_CTX_new();
    bool ok = id == 1 && EVP_DigestVerifyInit(c, nullptr, EVP_sha256(), nullptr, key) == 1 &&
              EVP_DigestVerify(c, (const uint8_t *) sig.data(), sig.size(), (const uint8_t *) d.data(), d.size()) == 1;
    EVP_MD_CTX_free(c);
    return ok;
  }
  std::string shipped;
  bool built_in(const std::string &h) override { return !shipped.empty() && h == digest(shipped); }
  int same{-1};                                              // what `random` gives each time, to have the same secrets as an answer
  void random(void *p, size_t n) override { if (same >= 0) memset(p, same, n); else RAND_bytes((uint8_t *) p, (int) n); }
  std::string stretch(const std::string &pw, const std::string &salt) override {
    std::string out(32, 0);
    PKCS5_PBKDF2_HMAC(pw.data(), pw.size(), (const uint8_t *) salt.data(), salt.size(), 1000, EVP_sha256(), 32, (uint8_t *) &out[0]);
    return out;
  }
  std::string digest(const std::string &d) override { std::string o(32, 0); EVP_Digest(d.data(), d.size(), (uint8_t *) &o[0], nullptr, EVP_sha256(), nullptr); return o; }
  std::string sign(const std::string &d) {
    EVP_MD_CTX *c = EVP_MD_CTX_new();
    uint8_t b[128]; size_t n = sizeof(b);
    EVP_DigestSignInit(c, nullptr, EVP_sha256(), nullptr, key);
    EVP_DigestSign(c, b, &n, (const uint8_t *) d.data(), d.size());
    EVP_MD_CTX_free(c);
    std::string h; char x[3];
    for (size_t i = 0; i < n; i++) { snprintf(x, 3, "%02x", b[i]); h += x; }
    return h;
  }
};

static std::string slurp(const std::string &p) { std::ifstream f(p); std::stringstream s; s << f.rdbuf(); return s.str(); }
// The lines "--@use name" become the parts from shared/, as tools/pack.py does it.
static std::string with_parts(const std::string &code, std::set<std::string> &done, bool part = false) {
  std::stringstream in(code); std::string line, out;
  while (std::getline(in, line)) {
    if (line.compare(0, 7, "--@use ") == 0) { const std::string name = line.substr(7); if (done.insert(name).second) out += with_parts(slurp(ROOT "/shared/" + name + ".lua"), done, true); continue; }
    if (part && line.compare(0, 2, "--") == 0) continue;
    out += line + "\n";
  }
  return out;
}
static std::string with_parts(const std::string &code) { std::set<std::string> done; return with_parts(code, done); }
static std::string body_of(const std::string &manifest, const std::string &code) {
  JsonDocument d, m;
  if (deserializeJson(m, manifest)) { printf("bad test manifest\n"); abort(); }
  d["manifest"] = m; d["code"] = code;
  std::string s; serializeJson(d, s); return s;
}
static std::string pack(Fake &f, const std::string &body, bool sign = true) { return sign ? "KPKG1 1 " + f.sign(body) + "\n" + body : "KPKG1 0 -\n" + body; }
static std::string pack_dir(Fake &f, const std::string &dir) { return pack(f, body_of(slurp(ROOT "/" + dir + "/manifest.json"), with_parts(slurp(ROOT "/" + dir + "/main.lua")))); }
static std::string simple(Fake &f, const std::string &code, const std::string &extra = "", const std::string &version = "1.0.0", const std::string &id = "demo") {
  return pack(f, body_of("{\"id\":\"" + id + "\",\"name\":\"Demo\",\"version\":\"" + version + "\"" + (extra.empty() ? "" : "," + extra) + "}", code));
}
struct Dir {
  std::string p;
  Dir() { char t[] = "/tmp/kopplo-test-XXXXXX"; p = mkdtemp(t); }
  ~Dir() { if (system(("rm -rf " + p).c_str())) {} }
  int files(const char *sub) { FILE *f = popen(("ls -A " + p + "/" + sub + " | wc -l").c_str(), "r"); int n = -1; if (fscanf(f, "%d", &n)) {} pclose(f); return n; }
};
static void run(Fake &f, Core &c, uint32_t seconds) {
  for (uint32_t s = 0; s < seconds; s++) { f.skew += 1000; f.epoch++; for (int i = 0; i < 4; i++) c.loop(); }
}
static Value val(Core &c, const std::string &id) { Entity *e = c.entities().find(id); return e ? e->value : Value::string("missing entity"); }

static void test_life() {
  Fake f; Dir d; std::string err;
  {
    Core c(f, d.p);
    CHECK(c.start(err));
    CHECK(c.packages().empty() && c.entities().all().empty());      // starts empty
    CHECK(c.install(simple(f, "kopplo.entity{key='a'} kopplo.update('a', 1)"), false, err));
    CHECK(val(c, "demo.a").num == 1);
    CHECK(c.install(simple(f, "kopplo.entity{key='a'} kopplo.update('a', 2)", "", "1.1.0"), false, err));
    CHECK(val(c, "demo.a").num == 2);
    CHECK(!c.install(simple(f, "", "", "1.0.0"), false, err)); CHECK_HAS(err, "newer version");
    // an update that does not start is undone
    CHECK(!c.install(simple(f, "error('broken')", "", "1.2.0"), false, err)); CHECK_HAS(err, "broken");
    CHECK(c.packages().at("demo").manifest.version == "1.1.0" && val(c, "demo.a").num == 2);
    CHECK(c.install(simple(f, "kopplo.entity{key='b'}", "", "2.0.0"), false, err));
    CHECK(!c.entities().find("demo.a"));
    CHECK(c.rollback("demo", err) && c.packages().at("demo").manifest.version == "1.1.0" && val(c, "demo.a").num == 2);
    CHECK(c.set_enabled("demo", false, err) && !c.entities().find("demo.a"));
  }
  CHECK(f.used == 0 && f.blocks == 0);
  {
    Core c(f, d.p);                                                 // after a restart
    CHECK(c.start(err));
    CHECK(c.packages().at("demo").state == PackageState::Off);
    CHECK(c.set_enabled("demo", true, err) && val(c, "demo.a").num == 2);
    CHECK(c.uninstall("demo", err));
    CHECK(c.packages().empty() && c.entities().all().empty());
    CHECK(f.used == 0 && f.blocks == 0);                            // everything given back
    CHECK(d.files("pkg") == 0 && d.files("set") == 0);
    CHECK(!c.install(simple(f, "error('x')"), false, err));         // a failed first install leaves nothing
    CHECK(c.packages().empty() && d.files("pkg") == 0);
  }
}

static void test_signatures() {
  Fake f; Dir d; std::string err; Core c(f, d.p); c.start(err);
  std::string body = body_of(R"({"id":"demo","name":"Demo","version":"1.0.0"})", "");
  std::string good = pack(f, body), changed = good;
  changed[changed.size() - 3] = 'x';
  CHECK(!c.install(changed, true, err)); CHECK_HAS(err, "signature");
  CHECK(!c.install("KPKG1 2 " + f.sign(body) + "\n" + body, true, err));
  CHECK(!c.install(pack(f, body, false), false, err)); CHECK_HAS(err, "not signed");
  CHECK(c.install(pack(f, body, false), true, err) && !c.packages().at("demo").is_signed);
  CHECK(c.install(good, false, err) && c.packages().at("demo").is_signed);
  for (const char *bad : {"", "KPKG1", "KPKG1 1 \n{}", "KPKG1 0 -\n", "KPKG1 0 -\n{}", "KPKG1 0 -\n{\"manifest\":{},\"code\":\"\"}", "hello\nworld"}) CHECK(!c.install(bad, true, err));
  auto manifest = [&](const char *m) { return c.install(pack(f, body_of(m, "")), false, err); };
  CHECK(!manifest(R"({"id":"../x","name":"a","version":"1.0.0"})"));
  CHECK(!manifest(R"({"id":"ab","name":"a","version":"1.0"})"));
  CHECK(!manifest(R"({"id":"ab","name":"a","version":"1.0.0","api":99})")); CHECK_HAS(err, "newer Kopplo OS");
  CHECK(!manifest(R"({"id":"ab","name":"a","version":"1.0.0","permissions":{"hosts":["a.com/@b.com"]}})"));
  CHECK(!manifest(R"({"id":"ab","name":"a","version":"1.0.0","settings":[{"key":"x1","label":"x","type":"magic"}]})"));
}

static void test_addresses() {
  Permissions p; std::string e;
  p.hosts = {"api.example.com"};
  CHECK(url_allowed("https://api.example.com/x?y=1", p, e));
  CHECK(url_allowed("https://API.example.com:8443/", p, e));
  for (const char *u : {"http://api.example.com/", "https://evil.com/", "https://api.example.com@evil.com/", "https://api.example.com.evil.com/",
                        "https://evil.com#api.example.com", "https://evil.com\\@api.example.com/", "ftp://api.example.com", "https://", "https://api.example.com:0/",
                        "http://192.168.1.5/", "https://[::1]/", "https://api.example.com%2eevil.com/", "https://api.example.com:80:90/"}) CHECK(!url_allowed(u, p, e));
  p.lan = true;
  CHECK(url_allowed("http://192.168.1.5:502/x", p, e) && url_allowed("http://10.0.0.1/", p, e) && url_allowed("http://172.16.0.1", p, e));
  for (const char *u : {"http://127.0.0.1/", "http://8.8.8.8/", "http://172.32.0.1/", "http://192.168.1.256/", "http://192.168.001.5/", "http://3232235777/", "http://0xc0.168.1.1/", "http://169.254.1.1/"}) CHECK(!url_allowed(u, p, e));
}

static void test_limits() {
  Fake f; Dir d; std::string err; Core c(f, d.p); c.start(err);
  auto broken = [&](const std::string &code, const char *why) { if (getenv("VERBOSE")) { printf("    %s\n", code.c_str()); fflush(stdout); } bool ok = !c.install(simple(f, code), false, err); CHECK(ok); CHECK_HAS(err, why); };
  broken("while true do end", "too long");
  broken("while true do pcall(function() while true do end end) end", "too long");
  broken("while true do xpcall(function() while true do end end, function() while true do end end) end", "too long");
  CHECK(c.install(simple(f, "local ok, e = xpcall(function(a) error({a}) end, function(x) return x[1] + 1 end, 4) assert(not ok and e == 5) assert(select(2, xpcall(math.max, print, 3, 9)) == 9) assert(select('#', pcall(error)) == 2)"), false, err));
  CHECK(c.uninstall("demo", err));
  broken("local t = {} while true do t[#t+1] = string.rep('x', 1000) end", "memory");
  broken("return string.rep('x', 1e9)", "memory");
  broken("return string.find(string.rep('a', 3000), string.rep('a*', 200)..'b')", "");
  broken("setmetatable({}, {__gc = function() end})", "__gc");
  broken("local function f() return f() + 1 end f()", "memory");
  broken("os.execute('x')", "os");
  broken("io.open('x')", "io");
  for (const char *n : {"os", "io", "debug", "package", "coroutine", "require", "load", "loadfile", "dofile", "collectgarbage"})
    broken(std::string("assert(") + n + " ~= nil, 'gone')", "gone");
  broken("assert(string.dump ~= nil, 'gone')", "gone");
  broken("\x1bLuaT", "");
  broken("kopplo.http({url='https://example.com/'}, function() end)", "may not contact");
  broken("kopplo.get('other.x')", "may not read");
  broken("kopplo.set('other.x', 1)", "may not control");
  broken("kopplo.setting('zz')", "no setting");
  broken("for i=1,1000 do kopplo.entity{key='k'..i} end", "");
  broken("for i=1,1000 do kopplo.after(1, function() end) end", "too many timers");
  CHECK(f.used == 0 && f.blocks == 0 && c.packages().empty());
  // the others keep working while one runs too long, and it is started again later
  CHECK(c.install(simple(f, "kopplo.entity{key='n'} local n=0 kopplo.every(1, function() n=n+1 kopplo.update('n', n) end)", "", "1.0.0", "good"), false, err));
  CHECK(c.install(simple(f, "kopplo.entity{key='x'} kopplo.after(2, function() while true do end end)"), false, err));
  run(f, c, 6);
  CHECK(c.packages().at("demo").state == PackageState::Error && !c.entities().find("demo.x"));
  CHECK(val(c, "good.n").num >= 5);
  bool back = false;
  for (int i = 0; i < 70 && !back; i++) { run(f, c, 1); back = c.entities().find("demo.x") != nullptr; }
  CHECK(back);
  // an ordinary mistake in one call does not stop the package
  CHECK(c.install(simple(f, "kopplo.entity{key='n'} local n=0 kopplo.every(1, function() n=n+1 kopplo.update('n', n) error('oops') end)", "", "1.0.1"), false, err));
  run(f, c, 5);
  CHECK(val(c, "demo.n").num >= 4 && c.packages().at("demo").script->usage().errors >= 4);
  // not enough memory on the hub: refused before anything changes
  f.total = f.used + Core::MEMORY_RESERVE + 1000;
  CHECK(!c.install(simple(f, "", "", "1.0.0", "more"), false, err)); CHECK_HAS(err, "enough free memory");
}

static void test_settings() {
  Fake f; Dir d; std::string err;
  std::string pkg = simple(f, "kopplo.entity{key='a'} kopplo.update('a', kopplo.setting('limit')) kopplo.entity{key='p'} kopplo.update('p', #kopplo.setting('password'))",
    R"("settings":[{"key":"limit","label":"Limit","type":"number","min":1,"max":10,"default":5},{"key":"password","label":"Password","type":"secret","required":true}])");
  {
    Core c(f, d.p); c.start(err);
    CHECK(c.install(pkg, false, err) && c.packages().at("demo").state == PackageState::NeedsSetup);
    CHECK(!c.set_settings("demo", {{"limit", Value::number(11)}}, err)); CHECK_HAS(err, "range");
    CHECK(!c.set_settings("demo", {{"limit", Value::string("5")}}, err));
    CHECK(!c.set_settings("demo", {{"other", Value::number(1)}}, err));
    CHECK(c.set_settings("demo", {{"password", Value::string("hemligt")}}, err));
    CHECK(val(c, "demo.a").num == 5 && val(c, "demo.p").num == 7);
    CHECK(c.set_settings("demo", {{"limit", Value::number(7)}}, err) && val(c, "demo.a").num == 7);
    CHECK(c.packages_json().find("hemligt") == std::string::npos);
    CHECK_HAS(c.packages_json(), "\"set\":true");
  }
  Core c(f, d.p); c.start(err);
  CHECK(val(c, "demo.a").num == 7 && val(c, "demo.p").num == 7);
}

static void test_control() {
  Fake f; Dir d; std::string err; Core c(f, d.p); c.start(err);
  CHECK(c.install(simple(f, "kopplo.entity{key='target', type='number', min=10, max=25, on_set=function(v) kopplo.update('target', v) end} kopplo.entity{key='ro'}", "", "1.0.0", "pump"), false, err));
  CHECK(c.install(simple(f, "kopplo.after(1, function() kopplo.set('pump.target', 21) end) kopplo.entity{key='seen'} kopplo.on_change('pump.target', function(v) kopplo.update('seen', v) end)",
    R"("type":"addon","permissions":{"control":["pump.*"]})", "1.0.0", "helper"), false, err));
  run(f, c, 3);
  CHECK(val(c, "pump.target").num == 21 && val(c, "helper.seen").num == 21);
  CHECK(!c.set_value("pump.target", Value::number(50), "test", err));
  CHECK(!c.set_value("pump.ro", Value::number(1), "test", err));
  CHECK(!c.set_value("pump.none", Value::number(1), "test", err));
  CHECK(c.uninstall("pump", err));
  run(f, c, 2);
  CHECK(!c.set_value("pump.target", Value::number(20), "test", err));
}

static void test_network() {
  Fake f; Dir d; std::string err; Core c(f, d.p); c.start(err);
  std::string pkg = simple(f, "kopplo.http({url='https://a.example.com/'}, function(r) kopplo.entity{key='r'} kopplo.update('r', r.body) end)", R"("permissions":{"hosts":["a.example.com"]})");
  f.hold = true;
  CHECK(c.install(pkg, false, err) && f.waiting.size() == 1);
  HttpResponse r; r.status = 200; r.body = "hello";
  CHECK(c.uninstall("demo", err));                                  // the answer comes after it was removed
  f.waiting[0].second(r); run(f, c, 1);
  CHECK(c.entities().all().empty());
  CHECK(c.install(pkg, false, err));
  f.waiting[1].second(r); run(f, c, 1);
  CHECK(val(c, "demo.r").text == "hello");
  r.body.assign(200000, 'x');                                       // larger than the package's memory
  CHECK(c.set_enabled("demo", false, err) && c.set_enabled("demo", true, err));
  f.waiting[2].second(r); run(f, c, 1);
  CHECK(c.packages().at("demo").script->error() == "not enough memory");

  // The requests are written down only when the owner asks for it, and without what can be a password.
  f.hold = false;
  CHECK(c.details().empty() && !c.set_detailed("nobody", true) && c.set_detailed("demo", true));
  CHECK(c.install(simple(f, "kopplo.http({url='https://a.example.com/v1?key=geheim'}, function() end)", R"("permissions":{"hosts":["a.example.com"]})"), false, err));
  run(f, c, 1);
  CHECK_HAS(c.details(), "demo: GET https://a.example.com/v1 -> ");
  CHECK(c.details().find("geheim") == std::string::npos && c.details_json().find("\"on\":[\"demo\"]") != std::string::npos);
  for (int i = 0; i < 2000; i++) c.detail("demo", std::string(60, 'x') + std::to_string(i));
  CHECK(c.details().size() <= 32 * 1024); CHECK_HAS(c.details(), "x1999\n");
  CHECK(c.set_detailed("demo", false) && !c.detailed("demo"));
}

static void test_safe_mode() {
  Fake f; Dir d; std::string err;
  for (int i = 0; i < 4; i++) {
    Core c(f, d.p); c.start(err);
    if (i == 0) CHECK(c.install(simple(f, "kopplo.entity{key='a'}"), false, err));
    CHECK(c.safe_mode() == (i == 3));
    CHECK((c.packages().at("demo").state == PackageState::Running) == (i < 3));
    if (i == 3) run(f, c, 125);                                     // healthy again
  }
  Core c(f, d.p); c.start(err);
  CHECK(!c.safe_mode() && c.packages().at("demo").state == PackageState::Running);
  for (int i = 0; i < 6; i++) { Core n(f, d.p); n.start(err); CHECK(!n.safe_mode()); n.before_restart(); }      // updates and the like
}

static void test_power_cut() {
  Fake f; Dir d; std::string err;
  { Core c(f, d.p); c.start(err); c.install(simple(f, "kopplo.entity{key='a'}"), false, err); }
  CHECK(rename((d.p + "/pkg/demo.kpkg").c_str(), (d.p + "/pkg/demo.prev").c_str()) == 0);  // between the two renames
  { std::ofstream(d.p + "/pkg/demo.new") << "half"; std::ofstream(d.p + "/pkg/demo.new.tmp") << "h"; std::ofstream(d.p + "/pkg/zz.kpkg") << "rubbish"; }
  Core c(f, d.p); CHECK(c.start(err));
  CHECK(c.packages().size() == 1 && c.packages().at("demo").state == PackageState::Running);
  CHECK(d.files("pkg") == 2);
}

static std::string prices(int64_t midnight) {
  std::string s = "[";
  for (int i = 0; i < 96; i++) {
    char b[200], t1[30], t2[30];
    for (int k = 0; k < 2; k++) { time_t t = midnight + (i + k) * 900; struct tm m; localtime_r(&t, &m); strftime(k ? t2 : t1, 30, "%Y-%m-%dT%H:%M:%S+01:00", &m); }
    snprintf(b, sizeof(b), "%s{\"SEK_per_kWh\":%.5f,\"EUR_per_kWh\":0.1,\"EXR\":10.9,\"time_start\":\"%s\",\"time_end\":\"%s\"}", i ? "," : "", i >= 8 && i < 20 ? 0.1 : 1 + i * 0.01, t1, t2);
    s += b;
  }
  return s + "]";
}
static std::string weather(int64_t t) {
  t -= t % 3600;
  std::string a, b, c;
  for (int i = 0; i < 48; i++) { a += (i ? "," : "") + std::to_string(t + i * 3600); b += (i ? ",-" : "-") + std::to_string(i % 9) + ".5"; c += i ? ",120.0" : "0.0"; }
  return "{\"current\":{\"time\":1,\"temperature_2m\":-3.4,\"weather_code\":71,\"wind_speed_10m\":4.2},\"hourly\":{\"time\":[" + a + "],\"temperature_2m\":[" + b + "],\"shortwave_radiation\":[" + c + "]}}";
}

static void test_real_packages() {
  setenv("TZ", "CET-1CEST,M3.5.0,M10.5.0/3", 1); tzset();
  Fake f; Dir d; std::string err; Core c(f, d.p); c.start(err);
  int asked = 0; std::vector<std::string> urls;
  f.net = [&](const HttpRequest &r) {
    HttpResponse x; asked++; urls.push_back(r.url);
    x.status = 200;
    if (r.url.find("open-meteo") != std::string::npos) x.body = weather(f.epoch);
    else if (r.url.find("/2025/12-22_SE3") != std::string::npos) x.body = prices(1766358000);
    else if (r.url.find("/2025/12-23_SE3") != std::string::npos && f.epoch > 1766405700) x.body = prices(1766358000 + 86400);
    else x.status = 404;
    return x;
  };
  CHECK(c.install(pack_dir(f, "integrations/elprisetjustnu"), false, err));
  CHECK(c.install(pack_dir(f, "integrations/open_meteo"), false, err));
  CHECK(c.install(pack_dir(f, "addons/cheapest_hours"), false, err));
  CHECK(c.packages().at("open_meteo").state == PackageState::NeedsSetup);
  CHECK(c.set_settings("elprisetjustnu", {{"area", Value::string("SE3")}}, err));
  CHECK(c.set_settings("open_meteo", {{"latitude", Value::number(59.33)}, {"longitude", Value::number(18.07)}}, err));
  CHECK(c.set_settings("cheapest_hours", {{"price", Value::string("elprisetjustnu.price")}}, err));
  run(f, c, 100);
  Entity *p = c.entities().find("elprisetjustnu.price");
  CHECK(p && p->value.available() && p->series.size() == 96 && p->series[0].start == 1766358000);
  CHECK(p && std::abs(p->value.num - 1.52) < 1e-4);                 // 13:00 local is period 52
  CHECK(val(c, "open_meteo.temperature").num == -3.4 && c.entities().find("open_meteo.temperature_forecast")->series.size() == 48);
  CHECK(val(c, "cheapest_hours.start").num == 1766358000 + 7200);   // cheap from 02:00 to 05:00
  CHECK(val(c, "cheapest_hours.active").num == 0);
  run(f, c, 1500);                                                  // tomorrow is published after a while
  CHECK(c.entities().find("elprisetjustnu.price")->series.size() == 192);
  CHECK(asked < 12);
  int64_t before = f.epoch;
  f.epoch = 1766358000 + 86400 + 3 * 3600;                          // next night, 03:00
  run(f, c, 90);
  CHECK(val(c, "cheapest_hours.active").num == 1 && std::abs(val(c, "elprisetjustnu.price").num - 0.1) < 1e-4);
  f.epoch = before;
  f.net = [](const HttpRequest &) { HttpResponse x; x.error = "timeout"; return x; };
  run(f, c, 9000);
  CHECK(!val(c, "open_meteo.temperature").available());             // old weather is not shown for ever
  for (auto &kv : c.packages()) {
    auto &u = kv.second.script->usage();
    printf("  %-16s memory %3zu KB, peak %3zu of %zu KB, longest run %.1f ms on this computer\n", kv.first.c_str(), u.memory / 1024, u.memory_peak / 1024, u.memory_limit / 1024, u.longest_us / 1000.0);
    CHECK(u.errors == 0 && u.memory_peak < u.memory_limit * 3 / 4);
  }
  for (const char *id : {"elprisetjustnu", "open_meteo", "cheapest_hours"}) CHECK(c.uninstall(id, err));
  CHECK(f.used == 0 && f.blocks == 0 && c.entities().all().empty() && d.files("pkg") == 0 && d.files("set") == 0);
}

// "mqtt": {"topic": payload}: a small MQTT broker that keeps these. What the package publishes goes to `told`, topic and payload.
static void broker(Fake &f, int id, JsonObjectConst kept, const std::string &data, std::vector<std::pair<int, std::string>> &told) {
  auto size = [](size_t n) { std::string s; do { s += (char) ((n & 127) | (n > 127 ? 128 : 0)); n >>= 7; } while (n); return s; };
  auto text = [](const std::string &s) { return std::string(1, (char) (s.size() >> 8)) + (char) s.size() + s; };
  std::string out;
  for (size_t at = 0; at + 1 < data.size();) {
    const int kind = (uint8_t) data[at] >> 4;
    size_t n = 0, p = at + 1;
    for (int shift = 0;; shift += 7) { const uint8_t c = data.at(p++); n |= (size_t) (c & 127) << shift; if (c < 128) break; }
    const std::string b = data.substr(p, n);
    at = p + n;
    told.pop_back();
    if (kind == 1) out += std::string("\x20\2\0\0", 4);
    if (kind == 12) out += std::string("\xd0\0", 2);
    if (kind == 3) { const size_t l = (uint8_t) b[0] << 8 | (uint8_t) b[1]; told.push_back({-1, b.substr(2, l) + " " + b.substr(2 + l)}); }
    if (kind != 8) { told.push_back({kind, ""}); continue; }
    told.push_back({kind, ""});
    for (size_t i = 2; i + 1 < b.size();) {
      const size_t l = (uint8_t) b[i] << 8 | (uint8_t) b[i + 1];
      const std::string want = b.substr(i + 2, l);
      i += 3 + l;
      for (JsonPairConst k : kept) {
        const std::string topic = k.key().c_str();
        size_t x = 0, y = 0;                                        // + is one level, whatever its name
        while (x < want.size() && y < topic.size()) {
          if (want[x] == '+') { x++; while (y < topic.size() && topic[y] != '/') y++; } else if (want[x] == topic[y]) { x++; y++; } else break;
        }
        if (x < want.size() || y < topic.size()) continue;
        std::string payload;
        if (k.value().is<const char *>()) payload = k.value().as<const char *>(); else serializeJson(k.value(), payload);
        out += '\x31' + size(2 + topic.size() + payload.size()) + text(topic) + payload;
      }
    }
  }
  for (size_t i = 0; i < out.size() && f.links.count(id); i += 700) { auto h = f.links[id].tell; h(id, LinkEvent::Data, 0, out.substr(i, 700)); }     // in pieces
}

// "knx": {"1/0/1": "1"}: a KNX interface and what its groups answer, one digit: a short value, otherwise bytes in hex.
struct KnxInterface {
  std::map<int, std::string> groups;
  std::map<int, std::string> sent;
  int count = 0;
  static std::string bytes(const std::string &h) { std::string o; for (size_t i = 0; i + 1 < h.size(); i += 2) o += (char) strtol(h.substr(i, 2).c_str(), nullptr, 16); return o; }
  static int group(const char *s) { int a = 0, b = 0, c = 0; sscanf(s, "%d/%d/%d", &a, &b, &c); return a << 11 | b << 8 | c; }
  void ask(Fake &f, int id, const std::string &p) {
    auto say = [&](int service, const std::string &body) {
      if (!f.links.count(id)) return;
      auto h = f.links[id].tell;
      h(id, LinkEvent::Data, 0, std::string("\6\x10", 2) + (char) (service >> 8) + (char) service + '\0' + (char) (body.size() + 6) + body);
    };
    auto tell = [&](int g, const std::string &value, int command) {
      std::string v = value.size() == 1 ? std::string{1, 0, (char) (command | (value[0] - '0'))} : std::string{(char) (value.size() / 2 + 1), 0, (char) command} + bytes(value);
      say(0x0420, std::string{4, 7, (char) count++, 0} + std::string("\x29\0\xbc\xe0\x11\1", 6) + (char) (g >> 8) + (char) g + v);
    };
    const int service = (uint8_t) p.at(2) << 8 | (uint8_t) p.at(3);
    if ((size_t) (uint8_t) p.at(5) != p.size()) return;
    if (service == 0x0205) { count = 0; say(0x0206, std::string("\7\0\x08\1\xc0\xa8\1\x1e\x0e\x57\4\4\x11\xff", 14)); }
    if (service == 0x0207) say(0x0208, std::string("\7\0", 2));
    if (service != 0x0420) return;
    say(0x0421, std::string{4, 7, p.at(8), 0});
    const std::string c = p.substr(10);
    const int g = (uint8_t) c.at(6) << 8 | (uint8_t) c.at(7), kind = (uint8_t) c.at(10) & 0xC0;
    if (kind == 0 && groups.count(g)) tell(g, groups[g], 0x40);
    if (kind != 0x80) return;
    std::string v;
    if (c[8] == 1) v = std::string(1, (char) ('0' + (c[10] & 63)));
    else for (size_t i = 11; i < c.size(); i++) { char x[3]; snprintf(x, 3, "%02x", (uint8_t) c[i]); v += x; }
    sent[g] = v;
  }
};

// "visitor": {"path": "/ab", "says": [["BootNotification", {...}]], "answers": {"Reset": {...}}, "after": {"Reset": [[...]]}}: a device
// that calls the hub and speaks OCPP. The number that the hub gives a transaction is put where the number is -1.
struct Visitor {
  int link = 0, n = 0, transaction = 4711;
  std::vector<std::string> refused;
  void say(Fake &f, JsonArrayConst list) {
    for (JsonArrayConst m : list) {
      JsonDocument q;
      q.add(2); q.add("v" + std::to_string(++n)); q.add(m[0]); q.add(m[1]);
      if (q[3]["transactionId"] == -1) q[3]["transactionId"] = transaction;
      std::string s; serializeJson(q, s);
      if (f.links.count(link)) { auto h = f.links[link].tell; h(link, LinkEvent::Data, 1, s); }
    }
  }
  void visit(Fake &f, JsonObjectConst v) {
    if (link && f.links.count(link)) return;
    for (auto &l : f.links) if (l.second.req.listen) {
      auto h = l.second.tell;
      link = ++f.next_link;
      f.links[link] = {{}, h};
      h(link, LinkEvent::Open, 0, std::string(v["path"] | "/") + "\n192.168.1.50\n");
      return say(f, v["says"]);
    }
  }
  void hear(Fake &f, JsonObjectConst v, const std::string &data, std::vector<std::pair<int, std::string>> &told) {
    JsonDocument m;
    if (deserializeJson(m, data)) { refused.push_back(data); return; }
    if (m[0] == 4) refused.push_back(data);
    if (m[0] == 3 && m[2]["transactionId"].is<int>()) transaction = m[2]["transactionId"];
    if (m[0] != 2) return;
    const std::string action = m[2] | "";
    std::string body; serializeJson(m[3], body);
    told.push_back({-1, action + " " + body});
    JsonDocument a;
    a.add(3); a.add(m[1]);
    if (v["answers"][action].isNull()) a.add<JsonObject>()["status"] = "Accepted"; else a.add(v["answers"][action]);
    std::string s; serializeJson(a, s);
    auto h = f.links[link].tell;
    h(link, LinkEvent::Data, 1, s);
    say(f, v["after"][action]);
  }
};

// Every folder in integrations/ and addons/ brings its own test.json, see docs/packages.md.
static void test_every_package() {
  int n = 0;
  for (const char *group : {"integrations", "addons"}) {
    DIR *dir = opendir((std::string(ROOT "/") + group).c_str());
    std::vector<std::string> ids;
    while (dirent *e = readdir(dir)) if (e->d_name[0] != '.') ids.push_back(e->d_name);
    closedir(dir);
    const std::string only = getenv("ONLY") ? std::string(",") + getenv("ONLY") + "," : "";      // ONLY=hue,shelly for just these
    for (auto &id : ids) {
      if (!only.empty() && only.find("," + id + ",") == std::string::npos) continue;
      const std::string base = std::string(ROOT "/") + group + "/" + id;
      // RECORDED=folder: instead of its own test, what real devices of this brand have answered: id.model.json, made by tools/recorded.py.
      std::vector<std::string> files = {base + "/test.json"};
      const char *recorded = getenv("RECORDED");
      if (recorded) {
        files.clear();
        DIR *all = opendir(recorded);
        while (dirent *e = readdir(all)) if (std::string(e->d_name).compare(0, id.size() + 1, id + ".") == 0) files.push_back(std::string(recorded) + "/" + e->d_name);
        closedir(all);
        std::sort(files.begin(), files.end());
      }
      for (const std::string &test_file : files) {
      const std::string model = recorded ? " " + test_file.substr(strlen(recorded) + 2 + id.size(), test_file.size() - strlen(recorded) - 7 - id.size()) : "";
      auto wrong = [&](const std::string &what) { failures++; printf("  FAILED %s%s: %s\n", id.c_str(), model.c_str(), what.c_str()); };
      n++; checks++;
      JsonDocument t;
      if (deserializeJson(t, slurp(test_file), DeserializationOption::NestingLimit(30))) { wrong("test.json is missing or damaged"); continue; }
      Fake f; Dir d; std::string err;
      std::set<std::string> where;
      if (getenv("DOORS")) f.where = &where;
      f.epoch = t["now"] | (int64_t) 1798027200;
      setenv("TZ", t["time_zone"] | "UTC0", 1); tzset();
      f.same = t["random"] | -1;
      auto from_hex = [](const std::string &h) { std::string o; for (size_t i = 0; i + 1 < h.size(); i += 2) o += (char) strtol(h.substr(i, 2).c_str(), nullptr, 16); return o; };
      std::vector<HttpRequest> sent;
      std::map<int, int> written;
      bool changing = false;
      int trouble = 0, asked = 0;
      f.net = [&](const HttpRequest &r) {
        HttpResponse x;
        if (r.url.compare(0, strlen(Catalog::PLACE), Catalog::PLACE) == 0) { x.status = 404; return x; }   // the hub itself, looking for updates
        sent.push_back(r);
        if (trouble) {
          const char *const what[] = {"", "", "<html>Busy</html>", "{}", "[]", "", "null"};
          const int status[] = {0, 500, 200, 200, 200, 401, 200};
          x.status = status[trouble - 1];
          x.body = what[trouble - 1];
          if (!x.status) x.error = "timeout";
          return x;
        }
        for (JsonObject a : t["answers"].as<JsonArray>()) {
          std::string url = a["url"] | "";
          if (r.url.compare(0, url.size(), url) != 0 || r.method != std::string(a["method"] | "GET")) continue;
          if (const char *asks = a["asks"]) if (r.body.find(asks) == std::string::npos) continue;              // a text that is in the question
          x.status = a["status"] | 200;
          if (a["hex"].is<const char *>()) x.body = from_hex(a["hex"].as<const char *>());      // an answer in bytes
          else if (a["body"].is<const char *>()) x.body = a["body"].as<const char *>(); else serializeJson(a["body"], x.body);
          for (JsonPair h : a["headers"].as<JsonObject>()) if (r.keep.count(h.key().c_str())) x.headers[h.key().c_str()] = h.value().as<const char *>();
          return x;
        }
        wrong("unexpected request: " + r.method + " " + r.url);
        x.error = "no answer in test.json";
        return x;
      };
      // "esphome": {"9": [[10, "0a03..."]]}: what an ESPHome device answers to message 9, a type and the bytes in hex.
      std::vector<std::pair<int, std::string>> told;
      KnxInterface knx;
      for (JsonPair g : t["knx"].as<JsonObject>()) knx.groups[KnxInterface::group(g.key().c_str())] = g.value().as<const char *>();
      Visitor visitor;
      f.link_error.clear();
      f.greeting = t["stream"] | "";
      f.peer = [&](int id, int type, const std::string &data) {
        asked++;
        told.push_back({type, data});
        if (trouble > 1) return;                                    // says nothing
        if (!t["knx"].isNull()) return knx.ask(f, id, data);
        if (id == visitor.link) return visitor.hear(f, t["visitor"], data, told);
        if (!t["mqtt"].isNull()) return broker(f, id, t["mqtt"], data, told);
        // "talk": {"LIST": "OK\n"}: what is answered to a text that begins like this; with "hex": true both are bytes in hex.
        const bool hex = t["hex"] | false;
        for (JsonPair a : t["talk"].as<JsonObject>()) {
          const std::string want = hex ? from_hex(a.key().c_str()) : a.key().c_str(), say = hex ? from_hex(a.value().as<const char *>()) : a.value().as<const char *>();
          if (data.compare(0, want.size(), want) != 0 || !f.links.count(id)) continue;
          auto h = f.links[id].tell;
          if (!say.empty()) h(id, LinkEvent::Data, type, say);
          // "closes": true: the device ends the connection after each answer.
          if ((t["closes"] | false) && f.links.erase(id)) h(id, LinkEvent::Closed, 0, "closed");
          break;
        }
        for (JsonArray a : t["esphome"][std::to_string(type)].as<JsonArray>())
          if (f.links.count(id)) { auto h = f.links[id].tell; h(id, LinkEvent::Data, a[0].as<int>(), from_hex(a[1].as<const char *>())); }
      };
      // "registers": {"40001": [1, 2]} are the device's holding registers, "input_registers" the others.
      f.bus = [&](const ModbusRequest &r) {
        ModbusResponse x;
        if (trouble) {
          asked++;
          x.exception = trouble == 1 ? 0 : trouble == 2 ? 4 : 6;
          x.error = trouble == 1 ? "timeout" : "the device refused it";
          return x;
        }
        if (r.function > 4) {
          if (!changing) wrong("wrote to the device");
          for (size_t i = 0; i < r.values.size(); i++) written[r.start + (int) i] = r.values[i];
          return x;
        }
        std::map<int, int> regs;
        for (JsonPair p : t[r.function == 1 ? "coils" : r.function == 2 ? "discrete_inputs" : r.function == 4 ? "input_registers" : "registers"].as<JsonObject>()) {
          int at = atoi(p.key().c_str());
          for (int v : p.value().as<JsonArray>()) regs[at++] = v;
        }
        if (!t["unit"].isNull() && r.unit != t["unit"].as<int>()) { wrong("another unit"); x.error = "no answer"; return x; }
        bool any = false;
        for (int i = r.start; i < r.start + r.count; i++) {
          int v = regs.count(i) ? regs[i] : 0;
          any |= regs.count(i) > 0;
          if (r.function <= 2) {
            int n = i - r.start;
            if (n % 8 == 0) x.data += '\0';
            if (v) x.data.back() |= 1 << (n % 8);
            continue;
          }
          x.data += (char) (v >> 8);
          x.data += (char) v;
        }
        if (!any) { x.data.clear(); x.exception = 2; x.error = "the device refused it (2)"; }
        return x;
      };
      Core c(f, d.p); c.start(err);
      std::map<std::string, std::string> fakes;                       // with "type": from a package that really runs and can be changed
      for (JsonPair o : t["others"].as<JsonObject>()) if (o.value()["type"].is<const char *>()) {
        const std::string oid = o.key().c_str(), key = oid.substr(oid.find('.') + 1);
        std::string v; serializeJson(o.value()["value"], v);
        fakes[oid.substr(0, oid.find('.'))] += "kopplo.entity{key = '" + key + "', name = '" + key + "', type = '" + o.value()["type"].as<std::string>() + "', on_set = function(v) kopplo.update('" + key + "', v) end}\nkopplo.update('" + key + "', " + v + ")\n";
      }
      for (auto &x : fakes) if (!c.install(pack(f, body_of("{\"id\":\"" + x.first + "\",\"name\":\"Other\",\"version\":\"1.0.0\"}", x.second)), false, err)) wrong(err);
      auto become = [&](JsonObjectConst list) {                       // {"other.temperature": 21.5, "other.gone": null}
        for (JsonPairConst x : list) {
          Entity *e = c.entities().find(x.key().c_str());
          if (!e) { wrong("no other value " + std::string(x.key().c_str())); continue; }
          auto v = x.value();
          c.entities().update(*e, v.isNull() ? Value() : v.is<bool>() ? Value::boolean(v.as<bool>()) : v.is<double>() ? Value::number(v.as<double>()) : Value::string(v.as<const char *>()), f.epoch);
        }
      };
      auto same = [&](JsonObjectConst list, const std::string &before) {
        for (JsonPairConst x : list) {
          Value v = val(c, before + x.key().c_str());
          auto w = x.value();
          bool ok = w.isNull() ? !v.available() : w.is<bool>() ? v.type == ValueType::Bool && (v.num != 0) == w.as<bool>() : w.is<double>() ? v.type == ValueType::Number && std::abs(v.num - w.as<double>()) <= std::max(1e-4, std::abs(v.num) * 1e-6) : v.type == ValueType::Text && v.text == w.as<const char *>();
          checks++;
          if (!ok) wrong("later, the value of " + std::string(x.key().c_str()) + " is " + (v.type == ValueType::Text ? v.text : std::to_string(v.num)));
        }
      };
      for (JsonPair o : t["others"].as<JsonObject>()) {               // values that other packages would have
        if (o.value()["type"].is<const char *>()) continue;
        Entity e;
        e.id = o.key().c_str(); e.package = e.id.substr(0, e.id.find('.')); e.key = e.id.substr(e.package.size() + 1); e.name = e.key; e.type = "sensor";
        std::string oid = e.id;
        c.entities().add(std::move(e), err);
        Entity *x = c.entities().find(oid);
        for (JsonArray q : o.value()["periods"].as<JsonArray>()) x->series.push_back({q[0].as<int64_t>(), q[1].as<int64_t>(), q[2].as<float>()});
        if (o.value()["value"].is<double>()) c.entities().update(*x, Value::number(o.value()["value"].as<double>()), f.epoch);
      }
      if (!c.install(pack_dir(f, std::string(group) + "/" + id), false, err)) { wrong(err); continue; }
      std::map<std::string, Value> set;
      for (JsonPair s : t["settings"].as<JsonObject>())
        set[s.key().c_str()] = s.value().is<bool>() ? Value::boolean(s.value().as<bool>()) : s.value().is<double>() ? Value::number(json_number(s.value().as<double>())) : Value::string(s.value().as<const char *>());
      if (!c.set_settings(id, set, err)) { wrong(err); continue; }
      f.has_radio = !t["bluetooth"].isNull();
      run(f, c, 2);
      if (!t["visitor"].isNull()) visitor.visit(f, t["visitor"]);
      for (JsonObjectConst x : t["bluetooth"].as<JsonArrayConst>()) {      // what is in the air, see docs/packages.md
        std::string name = x["name"] | "", data = from_hex(x["data"] | ""), parts = std::string("\2\1\6", 3);
        const int number = x["service"] | (x["company"] | 0);
        parts += std::string{(char) (data.size() + 3), (char) (x["company"].isNull() ? 0x16 : 0xFF), (char) number, (char) (number >> 8)} + data;
        if (!name.empty()) parts += std::string{(char) (name.size() + 1), 9} + name;
        f.hear(x["address"] | "", x["rssi"] | -60, parts);
        run(f, c, 1);
      }
      for (JsonObjectConst x : t["calls"].as<JsonArrayConst>()) {
        std::string b;
        if (x["body"].is<const char *>()) b = x["body"].as<const char *>(); else if (!x["body"].isNull()) serializeJson(x["body"], b);
        Script *s = c.packages().at(id).script.get();
        if (!s || s->on_hook(s->hook(), x["method"] | "POST", x["query"] | "", b) != 200) wrong("the call was refused");
      }
      run(f, c, t["seconds"] | 40);
      const Installed &p = c.packages().at(id);
      if (p.state != PackageState::Running) { wrong(std::string(to_string(p.state)) + " " + p.error); continue; }
      const Usage &u = p.script->usage();
      if (u.errors) wrong(p.script->error());
      if (!p.script->status().empty()) wrong("status: " + p.script->status());
      if (u.memory_peak > u.memory_limit * 3 / 4) wrong("uses more than three quarters of memory_kb");
      for (JsonPair x : t["expect"].as<JsonObject>()) {
        Value v = val(c, id + "." + x.key().c_str());
        bool ok = x.value().isNull() ? !v.available() : x.value().is<bool>() ? v.type == ValueType::Bool && (v.num != 0) == x.value().as<bool>() :
                  x.value().is<double>() ? v.type == ValueType::Number && std::abs(v.num - x.value().as<double>()) <= std::max(1e-4, std::abs(v.num) * 1e-6) : v.type == ValueType::Text && v.text == x.value().as<const char *>();
        checks++;
        if (!ok) wrong(std::string("value of ") + x.key().c_str() + " is " + (v.type == ValueType::Text ? v.text : std::to_string(v.num)));
      }
      for (JsonPair x : t["rooms"].as<JsonObject>()) { checks++; if (c.room_of(id, x.key().c_str()) != x.value().as<const char *>()) wrong("room of " + std::string(x.key().c_str())); }
      for (JsonPair x : t["expect_periods"].as<JsonObject>()) {
        Entity *e = c.entities().find(id + "." + x.key().c_str());
        checks++;
        if (!e || e->series.size() != x.value().as<size_t>()) wrong(std::string("number of periods in ") + x.key().c_str());
      }
      // VALUES=file: what each package shows, for its page in the documentation (tools/docs.py).
      if (const char *file = getenv("VALUES")) {
        JsonDocument v;
        std::vector<const Entity *> list;
        for (auto &e : c.entities().all()) if (e.second.package == id) list.push_back(&e.second);
        std::sort(list.begin(), list.end(), [](const Entity *a, const Entity *b) { return a->order < b->order; });
        for (const Entity *e : list) {
          JsonObject x = v[id].add<JsonObject>();
          x["name"] = e->name; x["unit"] = e->unit; x["type"] = e->type; x["change"] = e->writable;
          if (!e->device_class.empty()) x["class"] = e->device_class;
          if (e->type == "number" && e->has_range) { x["min"] = e->min; x["max"] = e->max; }
          if (!e->series.empty()) x["periods"] = true;
          if (!e->device.empty()) x["device"] = e->device;
          for (auto &o : e->options) if (x["options"].size() < 12) x["options"].add(o);
        }
        std::string line; serializeJson(v, line);
        if (FILE *o = fopen(file, "a")) { fprintf(o, "%s\n", line.c_str()); fclose(o); }
      }
      if (recorded && !f.where) {                                                  // what it shows, for somebody or something to look at
        if (getenv("SHOW")) for (auto &e : c.entities().all()) if (e.second.package == id)
          printf("%s%s\t%s\t%s\t%s\t%s\n", id.c_str(), model.c_str(), e.second.id.substr(id.size() + 1).c_str(), e.second.value.type == ValueType::Text ? e.second.value.text.c_str() : e.second.value.type == ValueType::Bool ? (e.second.value.num != 0 ? "true" : "false") : e.second.value.available() ? std::to_string(e.second.value.num).c_str() : "-", e.second.unit.c_str(), e.second.name.c_str());
        for (auto &x : fakes) c.uninstall(x.first, err);
        c.uninstall(id, err);
        continue;
      }
      if (f.where) {                                                  // a change may use another door
        for (JsonObject x : t["changes"].as<JsonArray>()) if (x["set"].is<const char *>()) {
          JsonVariantConst to = x["to"];
          c.set_value(id + "." + (x["set"] | ""), to.is<bool>() ? Value::boolean(to) : to.is<double>() ? Value::number(to) : Value::string(to | ""), "test", err);
          run(f, c, 1);
        }
        for (auto &x : where) printf("DOOR\t%s\t%s\n", id.c_str(), x.c_str());
        for (auto &x : fakes) c.uninstall(x.first, err);
        c.uninstall(id, err);
        continue;
      }
      // What the owner changes, and what has to go to the device then.
      std::set<std::string> tried;
      changing = true;
      for (JsonObject x : t["changes"].as<JsonArray>()) {
        // For an add-on: other values change, some time passes, and what is shown or set then.
        if (x["others"].is<JsonObject>() || x["wait"].is<int>()) {
          become(x["others"]);
          run(f, c, x["wait"] | 5);
          same(x["expect"], id + ".");
          same(x["expect_others"], "");
          continue;
        }
        std::string key = x["set"] | "";
        JsonVariantConst to = x["to"];
        checks++;
        tried.insert(key);
        sent.clear(); written.clear(); told.clear(); knx.sent.clear();
        Value v = to.is<bool>() ? Value::boolean(to.as<bool>()) : to.is<double>() ? Value::number(to.as<double>()) : Value::string(to.as<const char *>());
        if (!c.set_value(id + "." + key, v, "test", err)) { wrong("setting " + key + ": " + err); continue; }
        run(f, c, x["seconds"] | 6);
        same(x["expect"], id + ".");
        same(x["expect_others"], "");
        if (JsonObjectConst want = x["sends"]) {
          bool found = false;
          std::string seen;
          for (const HttpRequest &r : sent) {
            std::string url = want["url"] | "";
            JsonDocument b;
            deserializeJson(b, r.body);
            if (r.method != "GET") seen += " " + r.method + " " + r.url + " " + r.body;
            bool ok = r.method == std::string(want["method"] | "POST") && r.url.compare(0, url.size(), url) == 0;
            if (want["body"].is<const char*>()) ok = ok && r.body == want["body"].as<const char*>();
            if (want["hex"].is<const char*>()) ok = ok && r.body == from_hex(want["hex"].as<const char*>());
            for (JsonPairConst kv : want["body"].as<JsonObjectConst>()) ok = ok && b[kv.key()] == kv.value();
            found |= ok;
          }
          if (!found) wrong("setting " + key + " did not send what it should, but:" + seen);
        }
        if (JsonArrayConst want = x["tells"]) {
          bool found = false;
          for (auto &m : told) found |= m.first == want[0].as<int>() && m.second == from_hex(want[1].as<const char *>());
          if (!found) wrong("setting " + key + " did not tell the device what it should");
        }
        if (const char *want = x["text"]) {                           // with "hex": true, bytes in hex
          bool found = false;
          std::string seen, w = t["hex"] | false ? from_hex(want) : want;
          for (auto &m : told) { found |= m.second.find(w) != std::string::npos; seen += " " + m.second; }
          if (!found) wrong("setting " + key + " did not say what it should, but:" + seen);
        }
        if (JsonObjectConst want = x["says"]) {                      // JSON over a connection of its own
          bool found = false;
          std::string seen;
          for (auto &m : told) {
            JsonDocument b;
            if (deserializeJson(b, m.second)) continue;
            bool ok = true;
            for (JsonPairConst kv : want) ok = ok && b[kv.key()] == kv.value();
            found |= ok;
            seen += " " + m.second;
          }
          if (!found) wrong("setting " + key + " did not say what it should, but:" + seen);
        }
        for (JsonPairConst kv : x["groups"].as<JsonObjectConst>()) {
          const std::string got = knx.sent[KnxInterface::group(kv.key().c_str())];
          if (got != kv.value().as<const char *>()) wrong("setting " + key + ": group " + kv.key().c_str() + " got " + got);
        }
        for (JsonPairConst kv : x["publishes"].as<JsonObjectConst>()) {
          bool found = false;
          std::string seen, want;
          if (kv.value().is<const char *>()) want = kv.value().as<const char *>(); else serializeJson(kv.value(), want);
          for (auto &m : told) if (m.first == -1) {
            JsonDocument b;
            const std::string start = std::string(kv.key().c_str()) + " ";
            found |= m.second == start + want;
            if (kv.value().is<JsonObjectConst>() && m.second.compare(0, start.size(), start) == 0 && !deserializeJson(b, m.second.substr(start.size()))) found |= b.as<JsonVariantConst>() == kv.value();
            seen += " " + m.second; }
          if (!found) wrong("setting " + key + " did not publish what it should, but:" + seen);
        }
        for (JsonPairConst kv : x["writes"].as<JsonObjectConst>()) {
          int at = atoi(kv.key().c_str());
          for (int n : kv.value().as<JsonArrayConst>()) { if (!written.count(at) || written[at] != (n & 0xFFFF)) wrong("setting " + key + ": register " + std::to_string(at) + " is " + (written.count(at) ? std::to_string(written[at]) : "not written")); at++; }
        }
        if (u.errors) wrong(p.script->error());
      }
      // Whatever goes wrong with the device or the service: no fault in the program, it is told, it is not called up
      // more often than usual, and everything comes back by itself. "fine": ["{}"] are answers that can be right.
      run(f, c, 200);
      std::set<std::string> usual;
      for (auto &e : c.entities().all()) if (e.second.package == id && e.second.value.available()) usual.insert(e.first);
      auto back = [&] {
        for (auto &x : usual) if (Entity *e = c.entities().find(x); !e || !e->value.available()) return x + " did not come back";
        return p.script && p.script->status().empty() ? std::string() : "still says " + (p.script ? p.script->status() : p.error);
      };
      const char *const troubles[] = {"no answer", "error 500", "a web page", "{}", "[]", "error 401", "null"};
      const bool alone = t["answers"].isNull() && t["registers"].isNull() && t["input_registers"].isNull() && t["esphome"].isNull() && t["mqtt"].isNull() && t["stream"].isNull() && t["talk"].isNull() && t["knx"].isNull() && t["visitor"].isNull();
      for (int kind = 1; !alone && kind <= (t["answers"].isNull() ? 3 : 7); kind++) {
        const std::string name = std::string(" after ") + troubles[kind - 1];
        bool fine = false;
        for (const char *x : t["fine"].as<JsonArrayConst>()) fine |= !strcmp(x, troubles[kind - 1]);
        checks++;
        sent.clear(); asked = 0;
        trouble = kind;
        f.greeting.clear();
        if (kind != 2) f.link_error = "no connection";              // 2: it is reached, but says nothing
        auto links = f.links;
        for (auto &l : links) { f.links.erase(l.first); l.second.tell(l.first, LinkEvent::Closed, 0, "the connection was lost"); }
        int seconds = 900;
        if (!t["now"].isNull()) {                                   // the answers are right at that time only
          f.epoch = t["now"].as<int64_t>();
          if (!c.set_enabled(id, false, err) || !c.set_enabled(id, true, err)) wrong(err);
        }
        run(f, c, seconds);
        for (; seconds < 3600 && p.script && p.script->status().empty(); seconds += 900) run(f, c, 900);     // some ask seldom
        trouble = 0;
        f.greeting = t["stream"] | "";
        f.link_error.clear();
        if (p.state != PackageState::Running) { wrong(std::string(to_string(p.state)) + " " + p.error + name); break; }
        if (p.script->usage().errors) { wrong(p.script->error() + name); break; }
        if (p.script->status().empty() && !fine && asked) wrong("does not tell that something is wrong" + name);
        if ((int) sent.size() + asked > seconds / 2) wrong(std::to_string(sent.size() + asked) + " requests in " + std::to_string(seconds) + " s" + name);
        for (int i = 0; i < 80 && !back().empty(); i++) { run(f, c, 30); if (!t["visitor"].isNull()) visitor.visit(f, t["visitor"]); }
        if (!back().empty()) wrong(back() + name);
      }
      for (auto &e : c.entities().all()) if (e.second.package == id && e.second.writable && !tried.count(e.second.key)) wrong("no change of " + e.second.key + " in test.json");
      for (auto &x : visitor.refused) wrong("not understood: " + x);
      for (JsonPair o : t["others"].as<JsonObject>()) { std::string x = o.key().c_str(); c.history.forget(x.substr(0, x.find('.'))); }
      for (auto &x : fakes) c.uninstall(x.first, err);
      if (!c.uninstall(id, err) || f.blocks || c.entities().count(id)) wrong("removing it left something behind");
      }
    }
  }
  CHECK(n >= (getenv("ONLY") ? 1 : 4));
}

static void test_hook() {
  Fake f; Dir d; std::string err, where;
  {
    Core c(f, d.p); c.start(err);
    Api a(c, d.p); a.start();
    CHECK(c.install(pack(f, body_of(R"({"id":"demo","name":"D","version":"1.0.0"})", "kopplo.entity{key='t'} kopplo.webhook(function(b, q, m) if b == 'bad' then error('x') end kopplo.update('t', m .. q .. b) end)")), false, err));
    JsonDocument p; deserializeJson(p, c.packages_json());
    where = p[0]["webhook"] | "";
    CHECK(where.compare(0, 15, "/api/hook/demo/") == 0 && where.size() == 47);
    CHECK(c.packages_json("", false).find("webhook") == std::string::npos);                  // not for an AI
    auto call = [&](const std::string &m, const std::string &path, const std::string &body = "", const std::string &origin = "") { ApiRequest r; r.method = m; r.path = path; r.body = body; r.origin = origin; return a.handle(r).status; };
    CHECK(call("POST", where, "x") == 200 && val(c, "demo.t").text == "POSTx");
    CHECK(call("GET", where + "?a=1") == 200 && val(c, "demo.t").text == "GETa=1");
    CHECK(call("POST", where + "0") == 404 && call("POST", where.substr(0, 46)) == 404 && call("POST", "/api/hook/demo/") == 404 && call("POST", "/api/hook/demo") == 404 && call("POST", "/api/hook/") == 404);
    CHECK(call("DELETE", where) == 404 && call("GET", where, "", "http://evil.example") == 404);
    CHECK(call("POST", where, "bad") == 200 && c.packages().at("demo").script->usage().errors == 1);
    int n = 0; while (n < 300 && call("GET", where) == 200) n++;
    CHECK(n > 200 && n < 240);
  }
  Core c(f, d.p); c.start(err); run(f, c, 1);
  CHECK_HAS(c.packages_json(), where);                                                       // the same after a restart
}

static void test_ble() {
  Fake f; Dir d; std::string err;
  Core c(f, d.p); c.start(err);
  const char *code = "kopplo.entity{key='t'} kopplo.entity{key='n'} local n = 0 kopplo.bluetooth({services={0xFCD2}, companies={0x0499}}, function(a) n = n + 1 kopplo.update('n', n) kopplo.update('t', a and (a.name or '') .. a.address .. a.rssi .. a.data .. (a.service or -a.company) or 'deaf') end)";
  CHECK(!c.install(simple(f, code), false, err)); CHECK_HAS(err, "permission");
  CHECK(c.install(simple(f, code, R"("permissions":{"bluetooth":true})"), false, err));
  run(f, c, 2);
  CHECK(val(c, "demo.t").text == "deaf" && c.ble.state() == Ble::State::Silent);               // a hub without
  f.has_radio = true; f.radio_answers = false;
  CHECK(c.set_enabled("demo", false, err)); run(f, c, 1);
  CHECK(c.set_enabled("demo", true, err)); run(f, c, 2);
  CHECK(c.ble.state() == Ble::State::Starting);
  run(f, c, 9);
  CHECK(c.ble.state() == Ble::State::Silent && val(c, "demo.t").text == "deaf");               // a chip that does not answer
  f.radio_answers = true; f.commands.clear();
  run(f, c, 62);
  CHECK(c.ble.state() == Ble::State::Listening && f.commands == (std::vector<int>{0x0C03, 0x0C01, 0x2001, 0x200B, 0x200C}));
  auto n = [&] { return (int) val(c, "demo.n").num; };
  const int before = n();
  const std::string ad = std::string("\2\1\6\4\x09" "abc\6\x16\xd2\xfcxyz", 15);
  f.hear("a4c138112233", -60, ad); run(f, c, 1);
  CHECK(val(c, "demo.t").text == "abca4c138112233-60xyz64722" && n() == before + 1);
  f.hear("a4c138112233", -61, ad); run(f, c, 1);
  CHECK(n() == before + 1);                                                                    // the same again: not told
  run(f, c, 31); f.hear("a4c138112233", -61, ad); run(f, c, 1);
  CHECK(n() == before + 2);
  f.hear("a4c138112234", -99, std::string("\5\xff\x99\4hi", 6)); run(f, c, 1);
  CHECK(val(c, "demo.t").text == "a4c138112234-99hi-1177");
  f.hear("a4c138112234", -99, std::string("\5\xff\x4c\0hi", 6)); run(f, c, 1);
  CHECK(n() == before + 3);                                                                    // a phone: not wanted
  for (int i = 0; i < 400; i++) { char a[13]; snprintf(a, 13, "a4c138%06x", i); f.hear(a, -70, std::string("\5\xff\x99\4hi", 6)); }
  run(f, c, 1);
  CHECK(n() <= before + 3 + 26);                                                               // a crowd
  for (int i = 0; i < 20000; i++) {                                                            // noise
    std::string x(rand() % 60, 0);
    for (char &b : x) b = (char) rand();
    if (x.size() > 3 && i % 2) { x[0] = 4; x[1] = 62; x[2] = (char) (x.size() - 3); x[3] = 2; }
    std::vector<uint8_t> exact(x.begin(), x.end());
    f.radio(exact.data(), exact.size());
  }
  run(f, c, 2);
  f.commands.clear(); run(f, c, 1300);
  CHECK(c.ble.state() == Ble::State::Listening && f.commands.size() == 10);                    // ten quiet minutes: begins again
  CHECK(c.set_enabled("demo", false, err)); run(f, c, 2);
  CHECK(c.ble.state() == Ble::State::Off && !f.radio);
  // No answer, and another package has the same address: told.
  const char *address = R"("settings":[{"key":"address","label":"A","type":"text"}])";
  CHECK(c.install(simple(f, "kopplo.status('No answer')", address, "1.0.0", "one"), false, err) && c.install(simple(f, "", address, "1.0.0", "two"), false, err));
  CHECK(c.set_settings("one", {{"address", Value::string("192.168.1.9")}}, err) && c.packages_json().find("same_address") == std::string::npos);
  CHECK(c.set_settings("two", {{"address", Value::string("192.168.1.9")}}, err));
  CHECK_HAS(c.packages_json("one"), "same_address"); CHECK(c.packages_json("two").find("same_address") == std::string::npos);
  // The device's own room, until the owner gives another.
  CHECK(c.install(simple(f, "kopplo.entity{key='x', device={id='d1', name='D', room='Plan 1'}}", "", "1.0.0", "floor"), false, err));
  CHECK_HAS(c.packages_json("floor"), "\"room\":\"Plan 1\"");
  // What was found can be ticked.
  CHECK(c.install(simple(f, "kopplo.offer('list', {{'a1', 'One'}, {'b2', 'Two'}})", R"("settings":[{"key":"list","label":"L","type":"text","suggest":"offer"}])", "1.0.0", "offers"), false, err));
  CHECK_HAS(c.packages_json("offers"), R"("offers":[{"id":"a1","label":"One"},{"id":"b2","label":"Two"}])");
  CHECK(!c.install(simple(f, "kopplo.offer('nothing', {})", "", "1.0.0", "wrong"), false, err)); CHECK_HAS(err, "no text setting");
  CHECK(!c.install(simple(f, "kopplo.offer('list', {{'a,1', 'One'}})", R"("settings":[{"key":"list","label":"L","type":"text"}])", "1.0.0", "wrong"), false, err)); CHECK_HAS(err, "without commas");
}

static void test_languages() {
  Fake f; Dir d; std::string err;
  auto with = [&](const char *words) {
    JsonDocument b, w;
    deserializeJson(b, body_of(R"({"id":"demo","name":"Weather","version":"1.0.0","settings":[{"key":"a","label":"Limit","default":"x"}]})", "kopplo.entity{key='t', name='Temperature'} kopplo.status('No answer from %s', 'x.y')"));
    deserializeJson(w, words);
    b["translations"] = w;
    std::string s; serializeJson(b, s); return pack(f, s);
  };
  {
    Core c(f, d.p); c.start(err);
    CHECK(c.install(with(R"({"sv":{"Weather":"Väder","Limit":"Gräns","No answer from %s":"%s svarar inte"},"de":{"Weather":"Wetter"}})"), false, err));
    CHECK_HAS(c.packages_json(), "\"name\":\"Weather\"");
    c.set_language("sv");
    CHECK(c.set_enabled("demo", false, err) && c.set_enabled("demo", true, err));
    CHECK_HAS(c.packages_json(), "Väder"); CHECK_HAS(c.packages_json(), "Gräns"); CHECK_HAS(c.packages_json(), "x.y svarar inte");
    CHECK_HAS(c.entities_json(), "Temperature");                    // no translation: English
    c.set_language("de");
    CHECK_HAS(c.packages_json(), "Wetter"); CHECK_HAS(c.packages_json(), "Limit");
    CHECK(c.entities().find("demo.t"));                             // ids never change with the language
  }
  for (const char *ok : {"en", "sv", "pt-BR"}) CHECK(valid_language(ok));
  for (const char *bad : {"", "e", "EN", "eng", "pt_BR", "../x", "pt-br"}) CHECK(!valid_language(bad));
}

static void test_repeat() {
  Fake f; Dir d; std::string err; Core c(f, d.p); c.start(err);
  std::string pkg = pack_dir(f, "integrations/open_meteo");
  for (int i = 0; i < 200; i++) {
    CHECK(c.install(pkg, false, err) && c.set_settings("open_meteo", {{"latitude", Value::number(1)}, {"longitude", Value::number(1)}}, err));
    run(f, c, 3);
    CHECK(c.uninstall("open_meteo", err) && f.used == 0 && f.blocks == 0);
  }
}

static void test_api() {
  Fake f; Dir d; std::string err; Core c(f, d.p); c.start(err);
  Api a(c, d.p); a.start();
  std::string token;
  auto call = [&](const char *m, const std::string &path, const std::string &body = "", bool setup = false) { ApiRequest r; r.method = m; r.path = path; r.body = body; r.token = token; r.setup_network = setup; return a.handle(r); };
  CHECK(call("GET", "/api/hub").status == 200); CHECK_HAS(call("GET", "/api/hub").body, "\"setup\":true");
  int joined = 0, reset = 0;
  a.list_wifi = [] { return std::string(R"({"networks":[]})"); };
  a.join_wifi = [&](const std::string &s, const std::string &, std::string &) { joined++; return s == "Home"; };
  a.network_info = [] { return std::string("\"wifi\":\"idle\""); };
  a.start_over = [&] { reset++; };
  auto from = [&](const std::string &host, const std::string &origin, const std::string &path) { ApiRequest r; r.method = "POST"; r.path = path; r.body = R"({"password":"long enough"})"; r.host = host; r.origin = origin; return a.handle(r).status; };
  CHECK(call("GET", "/api/wifi").status == 401 && call("POST", "/api/wifi", R"({"ssid":"Home"})").status == 401);   // the Wi-Fi: only over the setup network
  CHECK(call("GET", "/api/wifi", "", true).status == 200 && call("POST", "/api/wifi", R"({"ssid":"Home"})", true).status == 200 && joined == 1);
  CHECK_HAS(call("GET", "/api/hub").body, "\"wifi\":\"idle\"");
  CHECK(from("evil.example", "http://evil.example", "/api/setup") == 403);                    // a website that points its name at the hub
  CHECK(from("192.168.1.9", "http://evil.example", "/api/setup") == 403);
  CHECK(from("kopplo.local.evil.example", "", "/api/setup") == 403);
  CHECK(a.needs_setup());
  CHECK(call("POST", "/api/setup", R"({"password":"short"})", true).status == 400);
  CHECK(call("GET", "/api/packages").status == 401);
  CHECK(from("kopplo.local", "http://kopplo.local", "/api/setup") == 200);
  CHECK(call("GET", "/api/wifi", "", true).status == 401);                                   // from now on log in, also there
  CHECK(call("GET", "/api/hub").body.find("wifi") == std::string::npos);
  CHECK(call("POST", "/api/setup", R"({"password":"another one"})", true).status == 403);     // only once
  CHECK(slurp(d.p + "/auth.json").find("long enough") == std::string::npos);
  CHECK(call("POST", "/api/login", R"({"password":"wrong"})").status == 401);
  ApiResponse r = call("POST", "/api/login", R"({"password":"long enough"})");
  CHECK(r.status == 200 && r.new_token.size() == 64);
  token = r.new_token;
  CHECK(call("GET", "/api/packages").body == "[]");
  CHECK(call("PUT", "/api/hub", R"({"time_zone":"x'; y"})").status == 400);
  CHECK(call("PUT", "/api/hub", R"({"time_zone":"CET-1CEST,M3.5.0,M10.5.0/3"})").status == 200);
  CHECK_HAS(call("GET", "/api/hub").body, "CET-1CEST");
  CHECK(call("PUT", "/api/hub", R"({"country":"FR","language":"fr"})").status == 200);
  CHECK_HAS(call("GET", "/api/hub").body, "\"ready\":false");
  // The hub's own screen: only where there is one, and never a setting that leaves it dark.
  CHECK(call("GET", "/api/hub").body.find("brightness") == std::string::npos);
  ScreenSettings used;
  a.use_screen = [&used](const ScreenSettings &s) { used = s; };
  CHECK(call("PUT", "/api/hub", R"({"screen":{"brightness":40,"clock_after":0}})").status == 200);
  CHECK(used.brightness == 40 && used.clock_after == 0 && used.off_after == 900);
  for (const char *bad : {R"({"screen":{"brightness":0}})", R"({"screen":{"off_after":2}})", R"({"screen":{"rotation":45}})"}) CHECK(call("PUT", "/api/hub", bad).status == 400);
  CHECK_HAS(call("GET", "/api/hub").body, "\"brightness\":40,\"clock_after\":0,\"off_after\":900");
  CHECK(call("PUT", "/api/hub", R"({"name":"Our \"house\"","place":"Lyon","latitude":45.76404,"longitude":4.83566,"ready":true})").status == 200);
  for (const char *x : {R"("name":"Our \"house\"")", "\"latitude\":45.76,", "\"longitude\":4.84,", "\"ready\":true"}) CHECK_HAS(call("GET", "/api/hub").body, x);
  CHECK(call("PUT", "/api/hub", R"({"latitude":95,"longitude":4})").status == 400 && call("PUT", "/api/hub", R"({"latitude":5})").status == 400);
  { Api b(c, d.p); b.start(); ApiRequest q; q.method = "GET"; q.path = "/api/hub"; q.token = token; CHECK_HAS(b.handle(q).body, "\"longitude\":4.84,"); }
  CHECK(call("PUT", "/api/hub", R"({"country":"fr"})").status == 400 && call("PUT", "/api/hub", R"({"language":"../x"})").status == 400);
  CHECK_HAS(call("GET", "/api/hub").body, "\"language\":\"fr\""); CHECK_HAS(call("GET", "/api/hub").body, "CET-1CEST");
  std::string own = pack(f, body_of(slurp(ROOT "/integrations/open_meteo/manifest.json"), slurp(ROOT "/integrations/open_meteo/main.lua")), false);
  CHECK(call("POST", "/api/packages/inspect", own).status == 200 && c.packages().empty());
  CHECK_HAS(call("POST", "/api/packages/inspect", own).body, "\"signed\":false");
  CHECK(call("POST", "/api/packages", own).status == 400);
  CHECK(call("POST", "/api/packages?own=1", own).status == 200 && c.packages().size() == 1);
  CHECK(call("PUT", "/api/packages/open_meteo/settings", R"({"latitude":59.3,"longitude":18})").status == 200);
  CHECK(c.packages().at("open_meteo").state == PackageState::Running);
  CHECK(call("PUT", "/api/packages/open_meteo/settings", R"({"latitude":590})").status == 400);
  CHECK_HAS(call("GET", "/api/entities").body, "open_meteo.temperature");
  CHECK(call("GET", "/api/entities/open_meteo.temperature_forecast/series").status == 200);
  CHECK(call("POST", "/api/packages/open_meteo/disable").status == 200 && c.packages().at("open_meteo").state == PackageState::Off);
  CHECK(call("POST", "/api/packages/open_meteo/enable").status == 200);
  CHECK(call("DELETE", "/api/packages/open_meteo").status == 200 && c.packages().empty());
  CHECK(call("GET", "/api/nothing").status == 404 && call("DELETE", "/api/packages/../x").status == 404);
  { Api b(c, d.p); b.start(); ApiRequest q; q.method = "GET"; q.path = "/api/packages"; q.token = token; CHECK(b.handle(q).status == 200); q.token[0] ^= 1; CHECK(b.handle(q).status == 401); }  // still logged in after a restart
  CHECK(call("POST", "/api/logout").status == 200 && call("GET", "/api/packages").status == 401);
  token.clear();
  for (int i = 0; i < 5; i++) call("POST", "/api/login", R"({"password":"wrong"})");
  CHECK(call("POST", "/api/login", R"({"password":"long enough"})").status == 429);           // guessing is slowed down
  f.skew += 61000;
  token = call("POST", "/api/login", R"({"password":"long enough"})").new_token;
  CHECK(call("POST", "/api/password", R"({"password":"wrong","new_password":"longer than that"})").status == 400);
  r = call("POST", "/api/password", R"({"password":"long enough","new_password":"longer than that"})");
  CHECK(r.status == 200 && call("GET", "/api/packages").status == 401);                      // the others are logged out
  token = r.new_token;
  f.shipped = own;                                                                            // comes with the firmware: trusted as it is
  CHECK(call("POST", "/api/packages", own).status == 200 && c.packages().at("open_meteo").is_signed);
  CHECK(call("POST", "/api/start_over", R"({"password":"wrong"})").status == 400 && reset == 0);
  CHECK(call("POST", "/api/start_over", R"({"password":"longer than that"})").status == 200 && reset == 1);
  CHECK(a.needs_setup() && c.packages().empty() && c.language() == "en" && call("GET", "/api/packages").status == 401);
  CHECK(slurp(d.p + "/auth.json").empty() && slurp(d.p + "/hub.json").empty() && slurp(d.p + "/set/open_meteo.json").empty());
}

// The hub's own screen asks the same questions as the page, without a login.
static void test_screen_api() {
  Fake f; Dir d; std::string err; Core c(f, d.p); c.start(err);
  Api a(c, d.p); a.start();
  bool on_screen = true;
  auto call = [&](const char *m, const std::string &path, const std::string &body = "") { ApiRequest r; r.method = m; r.path = path; r.body = body; r.on_screen = on_screen; return a.handle(r); };
  a.list_wifi = [] { return std::string("{}"); };
  CHECK(call("GET", "/api/wifi").status == 200);                                             // a new hub: the Wi-Fi can be chosen on it
  CHECK(call("POST", "/api/setup", R"({"password":"long enough"})").status == 200);
  CHECK(call("GET", "/api/packages").status == 200 && call("GET", "/api/wifi").status == 200);
  CHECK(call("POST", "/api/check", R"({"password":"wrong"})").status == 401 && call("POST", "/api/check", R"({"password":"long enough"})").status == 200);
  for (int i = 0; i < 5; i++) call("POST", "/api/check", R"({"password":"wrong"})");
  CHECK(call("POST", "/api/check", R"({"password":"long enough"})").status == 429);
  on_screen = false;
  CHECK(call("GET", "/api/packages").status == 401 && call("POST", "/api/check", R"({"password":"long enough"})").status == 401);
  on_screen = true;
  // What the hub knows is suggested, until there is a value.
  std::string own = simple(f, "kopplo.entity{key='t', name='T', class='temperature'}", R"("settings":[{"key":"lat","label":"lat","type":"number","suggest":"latitude"},{"key":"zone","label":"zone","type":"select","options":["DE-LU","SE3","FR"],"suggest":"country"},{"key":"area","label":"area","type":"select","options":["SE1","SE2"],"suggest":"country"},{"key":"from","label":"from","type":"entity","required":true,"class":"temperature"},{"key":"to","label":"to","type":"text"}])");
  CHECK(call("POST", "/api/packages", simple(f, "kopplo.entity{key='t', name='T', class='temperature'}", "", "1.0.0", "heat")).status == 200);
  CHECK(call("POST", "/api/packages", own).status == 200);
  CHECK(call("GET", "/api/packages/demo").body.find("\"suggested\":45") == std::string::npos);
  call("PUT", "/api/hub", R"({"country":"LU","latitude":45.76,"longitude":4.8})");
  std::string s = call("GET", "/api/packages/demo").body;
  CHECK(s[0] == '{');
  CHECK_HAS(s, "\"suggested\":45.76"); CHECK_HAS(s, "\"suggested\":\"DE-LU\""); CHECK_HAS(s, "\"suggested\":\"heat.t\"");
  call("PUT", "/api/hub", R"({"country":"SE"})");
  s = call("GET", "/api/packages/demo").body;
  CHECK_HAS(s, "\"suggested\":\"SE3\""); CHECK(s.find("\"suggested\":\"SE1") == std::string::npos);
  call("PUT", "/api/packages/demo/settings", R"({"lat":12})");
  CHECK(call("GET", "/api/packages/demo").body.find("\"suggested\":45.76") == std::string::npos);
}

static void test_catalog() {
  Fake f; Dir d; std::string err; Core c(f, d.p); c.start(err);
  auto all = [](const std::string &one, const std::string &two) { return R"({"format":1,"packages":[{"id":"one","type":"integration","name":"One","description":"First","category":"other","countries":["SE"],"version":")" + one + R"(","translations":{"sv":{"First":"Ettan"}}, "content":"KPKG1 0 -\n{\"a\":[1]}","file":"one.kpkg"},{"id":"two","type":"addon","name":"Two","version":")" + two + R"(","content":"2","file":"two.kpkg"},{"id":"../x","version":"1.0.0","file":"x"},{"id":"bad","version":"9.0.0","file":"../bad"}]})"; };
  std::vector<std::string> asked;
  HttpResponse net;
  f.net = [&](const HttpRequest &r) { asked.push_back(r.url); return net; };
  std::string got, wrong;
  auto take = [&](const std::string &file, const std::string &e) { got = file; wrong = e; };
  c.catalog.built_in = [&](const std::string &) { return all("1.0.0", "1.2.0"); };
  CHECK(c.catalog.all().size() == 3 && asked.size() == 1 && c.catalog.all().size() == 3 && asked.size() == 1);
  c.loop();
  CHECK(c.catalog.all().at("one").description == "First" && c.catalog.all().at("one").countries == std::vector<std::string>{"SE"});
  CHECK(c.catalog.newer("one", "1.0.0").empty() && c.catalog.newer("one", "0.9.0") == "1.0.0" && c.catalog.newer("own", "0.1.0").empty());
  c.catalog.file("one", take); CHECK(got == "KPKG1 0 -\n{\"a\":[1]}" && wrong.empty());
  c.catalog.file("two", take); CHECK(got == "2" && asked.size() == 1);
  c.catalog.file("nothing", take); CHECK(got.empty() && wrong == "Not found");
  c.set_language("sv");
  CHECK(c.catalog.all().at("one").description == "Ettan");
  f.skew += 3700000;                                   // an hour later there is something new
  net.status = 200; net.body = all("1.10.0", "1.1.9");
  uint32_t shape = c.shape();
  c.catalog.all(); c.loop();
  CHECK(c.shape() != shape && c.catalog.newer("one", "1.9.0") == "1.10.0" && c.catalog.newer("two", "1.2.0").empty());
  net.body = "new file"; asked.clear();
  c.catalog.file("one", take); c.loop();
  CHECK(got == "new file" && asked.size() == 1 && asked[0] == std::string(Catalog::PLACE) + "one.kpkg");
  net.status = 404;
  c.catalog.file("one", take); c.loop();
  CHECK(got.empty() && !wrong.empty());
  c.catalog.forget();
  CHECK(c.catalog.newer("one", "1.9.0") == "1.10.0" && !c.catalog.all().count("bad.."));
}

static void test_finder() {
  Fake f; Dir d; std::string err; Core c(f, d.p); Api api(c, d.p); api.start(); c.start(err);
  CHECK(Finder::valid("_hue._tcp") && Finder::valid("_http._tcp:shelly") && !Finder::valid("hue._tcp") && !Finder::valid("_hue") && !Finder::valid("_h.x._tcp") && !Finder::valid("_http._tcp:") && !Finder::valid("_._tcp"));
  c.catalog.built_in = [](const std::string &) { return std::string(R"({"packages":[{"id":"demo","type":"integration","name":"Demo","version":"1.0.0","discover":["_demo._tcp","_http._tcp:DEMO","bad"]},{"id":"one","type":"integration","name":"One","version":"1.0.0","discover":["_one._udp"]},{"id":"none","type":"integration","name":"None","version":"1.0.0"}]})"); };
  std::vector<std::string> asked; int looks = 0;
  c.finder.look = [&](const std::vector<std::string> &s) { asked = s; looks++; };
  auto call = [&](const char *m, const std::string &body = "") { ApiRequest r; r.method = m; r.path = "/api/found"; r.body = body; r.on_screen = true; return api.handle(r); };
  { ApiRequest r; r.method = "GET"; r.path = "/api/found"; CHECK(api.handle(r).status == 401); }
  CHECK(call("GET").body == R"({"found":[],"looking":true})" && asked == (std::vector<std::string>{"_demo._tcp", "_http._tcp", "_one._udp"}));
  c.finder.heard({{"_demo._tcp", "A", "192.168.1.5"}, {"_http._tcp", "demo-2", "192.168.1.6"}, {"_http._tcp", "demo-same", "192.168.1.5"}, {"_http._tcp", "printer", "192.168.1.7"}, {"_one._udp", "1", "192.168.1.55"}});
  CHECK(call("GET").body == R"({"found":[{"id":"demo","name":"Demo","installed":false,"devices":[{"name":"A","address":"192.168.1.5"},{"name":"demo-2","address":"192.168.1.6"}]},{"id":"one","name":"One","installed":false,"devices":[{"name":"1","address":"192.168.1.55"}]}],"looking":false})");
  CHECK(looks == 1);
  f.skew += 61000; call("GET"); CHECK(looks == 2);
  // The addresses are filled in, and what comes later can be added.
  CHECK(c.install(simple(f, "kopplo.entity{key='t', name='T'}", R"("settings":[{"key":"at","label":"at","type":"text","required":true,"suggest":"addresses"}])"), true, err));
  { ApiRequest r; r.method = "GET"; r.path = "/api/packages/demo"; r.on_screen = true; CHECK_HAS(api.handle(r).body, "\"suggested\":\"192.168.1.5, 192.168.1.6\""); }
  CHECK(c.set_settings("demo", {{"at", Value::string("192.168.1.55, 192.168.1.6")}}, err));
  CHECK_HAS(call("GET").body, R"({"id":"demo","name":"Demo","installed":true,"devices":[{"name":"A","address":"192.168.1.5"}]})");
  CHECK(call("POST", R"({"id":"demo"})").status == 200 && c.packages().at("demo").settings.at("at").text == "192.168.1.55, 192.168.1.6, 192.168.1.5");
  CHECK(call("GET").body.find("\"demo\"") == std::string::npos && call("POST", R"({"id":"demo"})").status == 400 && call("POST", R"({"id":"one"})").status == 400);
  // Ignored for good.
  CHECK(call("POST", R"({"id":"one","ignore":true})").status == 200 && call("POST", R"({"id":"x","ignore":true})").status == 404);
  CHECK_HAS(call("GET").body, R"("found":[])");
  Core c2(f, d.p); Api api2(c2, d.p); api2.start();
  CHECK(c2.finder.ignored.count("one") == 1);
}

// The same package once again for a second device, as sonos-2, with its own settings, values, memory and updates.
static void test_again() {
  Fake f; Dir d; std::string err; Core c(f, d.p); Api api(c, d.p);
  c.catalog.built_in = [](const std::string &) { return std::string(R"({"packages":[{"id":"demo","type":"integration","name":"Demo","version":"1.2.0","discover":["_demo._tcp"]}]})"); };
  api.start(); c.start(err);
  auto call = [&](const char *m, const std::string &path, const std::string &body = "") { ApiRequest r; r.method = m; r.path = path; r.body = body; r.on_screen = true; return api.handle(r); };
  const std::string code = "kopplo.entity{key='at', name='At'} kopplo.update('at', kopplo.setting('at')) if not kopplo.kept('k') then kopplo.keep('k', kopplo.setting('at')) end kopplo.entity{key='k', name='K'} kopplo.update('k', kopplo.kept('k'))";
  const std::string at = R"("settings":[{"key":"at","label":"at","type":"text","required":true,"suggest":"address"}])";
  CHECK(c.install(simple(f, code, at), true, err) && c.set_settings("demo", {{"at", Value::string("192.168.1.5")}}, err));
  CHECK(call("POST", "/api/packages/demo/again").body == R"({"id":"demo-2"})" && call("POST", "/api/packages/none/again").status == 404);
  CHECK(c.packages().at("demo-2").state == PackageState::NeedsSetup && c.packages().at("demo-2").manifest.name == "Demo 2");
  CHECK(call("PUT", "/api/packages/demo-2/settings", R"({"at":"192.168.1.6"})").status == 200);
  run(f, c, 2);
  CHECK(val(c, "demo.k").text == "192.168.1.5" && val(c, "demo-2.k").text == "192.168.1.6" && val(c, "demo-2.at").text == "192.168.1.6");
  // An update of one leaves the other; a file for another package does not fit.
  CHECK(c.install(simple(f, code, at, "1.1.0"), true, err, "demo-2") && c.packages().at("demo-2").manifest.version == "1.1.0" && c.packages().at("demo").manifest.version == "1.0.0");
  CHECK(!c.install(simple(f, code, at, "1.1.0", "other"), true, err, "demo-3") && call("POST", "/api/packages?own=1&as=demo-3", simple(f, code, at)).status == 200 && c.packages().count("demo-3"));
  CHECK(call("DELETE", "/api/packages/demo-3").status == 200);
  // A new device of the same kind is offered, and gets a package of its own.
  c.finder.look = [](const std::vector<std::string> &) {};
  call("GET", "/api/found");
  c.finder.heard({{"_demo._tcp", "A", "192.168.1.5"}, {"_demo._tcp", "B", "192.168.1.6"}, {"_demo._tcp", "C", "192.168.1.7"}});
  CHECK_HAS(call("GET", "/api/found").body, R"("devices":[{"name":"C","address":"192.168.1.7"}])");
  CHECK(call("POST", "/api/found", R"({"id":"demo"})").status == 200 && c.packages().at("demo-3").settings.at("at").text == "192.168.1.7");
  CHECK_HAS(call("GET", "/api/found").body, R"("found":[])");
  CHECK(c.updates.list().size() == 3 && c.updates.list()[1].id == "demo-2");
  // All are there after a restart, each with its own.
  Core c2(f, d.p); c2.start(err); run(f, c2, 2);
  CHECK(c2.packages().size() == 3 && val(c2, "demo-2.k").text == "192.168.1.6" && c2.packages().at("demo-3").manifest.name == "Demo 3");
  CHECK(c2.uninstall("demo", err) && val(c2, "demo-2.k").text == "192.168.1.6" && base_of("a-b-2") == "a-b" && base_of("sonos_2") == "sonos_2" && base_of("x-1") == "x-1");
}

// What an integration may do since version 7 of the interface.
static void test_seven() {
  Fake f; Dir d; std::string err; Core c(f, d.p); c.start(err);
  std::vector<std::string> asked;
  f.net = [&](const HttpRequest &r) { if (r.url.find("github") == std::string::npos) asked.push_back(r.url); HttpResponse x; x.status = 200; x.body = "{}"; return x; };
  const std::string own = R"("permissions":{"own":["url"]},"settings":[{"key":"url","label":"u","type":"text","required":true}])";
  CHECK(c.install(simple(f, "kopplo.entity{key='a', name='A'} kopplo.update('a', kopplo.hash('md5', 'abc', nil, 'hex') .. kopplo.base64(kopplo.base64('hi'), true) .. tostring(kopplo.base64('%%', true)))\n"
    "kopplo.http({url = kopplo.setting('url') .. '/x'}, function() end) kopplo.after(1, function() kopplo.http({url = 'https://other.example.org/'}, function() end) end)", own), true, err));
  CHECK(c.set_settings("demo", {{"url", Value::string("https://mine.example.org:8443/a")}}, err));
  run(f, c, 3);
  CHECK(val(c, "demo.a").text == "900150983cd24fb0d6963f7d28e17f72hinil" || c.packages().at("demo").state == PackageState::Error);
  CHECK(asked == std::vector<std::string>{"https://mine.example.org:8443/a/x"} && c.packages().at("demo").script->usage().errors > 0);
  CHECK(!c.install(simple(f, "", R"("permissions":{"own":["nothing"]})", "1.0.0", "bad"), true, err));
  // A service on the internet may be asked 60 times a minute, a device at home 180 times.
  for (const char *host : {"192.168.1.5", "mine.example.org"}) {
    asked.clear();
    CHECK(c.install(simple(f, "local function ask() kopplo.http({url = kopplo.setting('url')}, ask) end ask()", std::string(R"("settings":[{"key":"url","label":"u","type":"text","required":true}],"permissions":{"own":["url"],"lan":true})"), "1.0.0", "many"), true, err));
    CHECK(c.set_settings("many", {{"url", Value::string(std::string("http") + (host[0] == 'm' ? "s" : "") + "://" + host + "/")}}, err));
    for (int i = 0; i < 280; i++) { f.skew += 200; for (int j = 0; j < 3; j++) c.loop(); }
    CHECK(host[0] == 'm' ? asked.size() == 60 : asked.size() == 180);
    CHECK(c.uninstall("many", err));
  }
}

// Devices of a package, and the owner's own names, rooms and what is not shown.
static void test_looks() {
  Fake f; Dir d; std::string err; Core c(f, d.p); Api api(c, d.p); api.start(); c.start(err);
  auto call = [&](const char *m, const std::string &path, const std::string &body = "") { ApiRequest r; r.method = m; r.path = path; r.body = body; r.on_screen = true; return api.handle(r); };
  const std::string code = "local k = {id='k1', name='Kitchen', model='Plus 1'} kopplo.entity{key='power', name='power', device=k} kopplo.entity{key='on', name='switch', device=k} kopplo.entity{key='sum', name='all'}";
  CHECK(c.install(simple(f, code), true, err));
  CHECK_HAS(call("GET", "/api/packages/demo").body, R"("devices":[{"id":"k1","name":"Kitchen","model":"Plus 1"}])");
  std::string all = c.entities_json();
  CHECK_HAS(all, R"("name":"Kitchen, Power")"); CHECK_HAS(all, R"("device":"k1","short":"Power")"); CHECK_HAS(all, R"("name":"all")");
  uint32_t shape = c.shape();
  CHECK(call("PUT", "/api/looks/demo", R"({"/k1":{"name":"Köket","room":"Downstairs"},"power":{"name":"Effekt"},"on":{"hidden":true},"/":{"room":"Roof"}})").status == 200 && c.shape() != shape);
  all = c.entities_json();
  CHECK_HAS(all, R"("name":"Köket, Effekt")"); CHECK_HAS(all, R"("hidden":true)");
  CHECK_HAS(call("GET", "/api/packages/demo").body, R"({"id":"k1","name":"Köket","model":"Plus 1","room":"Downstairs"})"); CHECK_HAS(call("GET", "/api/packages/demo").body, R"("room":"Roof")");
  CHECK(call("PUT", "/api/looks/demo", R"({"../x":{"name":"a"}})").status == 400 && call("PUT", "/api/looks/demo", "[]").status == 400 && call("PUT", "/api/looks/none", "{}").status == 404);
  CHECK(call("PUT", "/api/looks/demo", R"({"power":{"name":""}})").status == 200);
  CHECK(call("GET", "/api/looks/demo").body == R"({"/":{"room":"Roof"},"/k1":{"name":"Köket","room":"Downstairs"},"on":{"hidden":true}})");
  // It outlives an update and a restart, and goes with the package.
  CHECK(c.install(simple(f, code, "", "1.1.0"), true, err));
  { Core c2(f, d.p); c2.start(err); CHECK(c2.device_name("demo", "k1") == "Köket" && c2.look("demo", "on").hidden); }
  CHECK(c.uninstall("demo", err) && c.entities().devices().empty() && !std::ifstream(d.p + "/set/demo.look").good());
  CHECK(c.install(simple(f, code), true, err) && c.device_name("demo", "k1") == "Kitchen");
}

// One at a time for each device, several side by side, and what somebody waits for first.
static void test_lanes() {
  Lanes<int> l(4);
  std::string a, b; int x = 0, y = 0;
  CHECK(l.put("huawei", false, 1) && l.put("huawei", false, 2) && l.put("shelly", false, 3) && l.put("huawei", true, 4));
  CHECK(!l.put("huawei", false, 5) && l.put("huawei", true, 6) && l.waiting() == 5);
  CHECK(l.take(a, x, 10) && x == 4 && l.take(b, y, 10) && y == 3 && b == "shelly");      // the wish first; meanwhile another device
  CHECK(!l.take(b, y, 10));                            // the rest belongs to a device that is busy
  l.done(a); CHECK(l.take(a, x, 10) && x == 6); l.done(a); CHECK(l.take(a, x, 10) && x == 1);
  CHECK(!l.close(10)); l.done("shelly"); l.done(a); CHECK(l.close(10) && !l.take(a, x, 10) && !l.put("new", true, 9));
  CHECK(lane_of("http://192.168.1.20:8080/a?b") == "192.168.1.20:8080" && lane_of("https://api.example.com?x") == "api.example.com");

  // A dead device does not hold up a living one, and a living one is asked one thing at a time.
  int silent = socket(AF_INET, SOCK_STREAM, 0), good = socket(AF_INET, SOCK_STREAM, 0);
  sockaddr_in at[2] = {}; socklen_t n = sizeof(at[0]);
  for (int i = 0; i < 2; i++) { int fd = i ? good : silent; at[i].sin_family = AF_INET; at[i].sin_addr.s_addr = htonl(INADDR_LOOPBACK); CHECK(bind(fd, (sockaddr *) &at[i], n) == 0 && listen(fd, 4) == 0 && getsockname(fd, (sockaddr *) &at[i], &n) == 0); }
  std::thread device([&] {
    int fd = accept(good, nullptr, nullptr); uint8_t q[12];
    while (recv(fd, q, 12, MSG_WAITALL) == 12) {
      std::this_thread::sleep_for(std::chrono::milliseconds(20));
      uint8_t more; CHECK(recv(fd, &more, 1, MSG_DONTWAIT) < 0);      // nothing else asked meanwhile
      uint8_t r[11] = {q[0], q[1], 0, 0, 0, 5, q[6], q[7], 2, q[8], q[9]}; send(fd, r, 11, MSG_NOSIGNAL);
    }
    close(fd);
  });
  ModbusPool pool([] { return (uint32_t) (Fake::real() / 1000); }, [](uint32_t ms) { std::this_thread::sleep_for(std::chrono::milliseconds(ms)); });
  std::atomic<bool> end{false}; std::atomic<int> answers{0}, faults{0}; std::atomic<uint64_t> last{0};
  std::vector<std::thread> workers;
  for (int i = 0; i < 2; i++) workers.emplace_back([&] { while (!end) pool.work(true, 20); });
  const uint64_t t0 = Fake::real();
  for (int i = 0; i < 5; i++) for (int k = 0; k < 2; k++) {
    if (!k && i > 1) continue;
    ModbusRequest r; r.host = "127.0.0.1"; r.port = ntohs(at[k].sin_port); r.start = (uint16_t) (i + 40); r.timeout_ms = 600;
    pool.ask(r, [&, i](ModbusResponse a) { if (!a.error.empty()) { faults++; return; } CHECK(a.data[1] == (char) (i + 40)); answers++; last = Fake::real() - t0; });
  }
  while (answers < 5 || faults < 2) std::this_thread::sleep_for(std::chrono::milliseconds(5));
  CHECK(last < 500000 && Fake::real() - t0 > 1000000); // the living one was done long before the dead one had failed twice
  pool.hang_up(500); CHECK(pool.open() == 0);
  end = true; for (auto &w : workers) w.join();
  device.join(); close(silent); close(good);
}

// What went wrong is still there after a restart, and each package's answers are counted.
static void test_journal() {
  Fake f; Dir d; std::string err;
  const char *code = "kopplo.entity{key='on', name='Boost', type='switch', on_set=function(v) kopplo.http({url='http://192.168.1.9/set', method='POST'}, function(r) kopplo.http({url='http://192.168.1.9/read'}, function() end) end) end} kopplo.every(5, function() kopplo.http({url='http://192.168.1.9/'}, function(r) kopplo.status(r.status == 200 and '' or 'No answer') end) end)";
  {
    Core c(f, d.p); Api api(c, d.p); api.start(); c.start(err);
    CHECK(c.install(simple(f, code, R"("permissions":{"lan":true})"), true, err));
    std::vector<std::pair<std::string, bool>> asked; bool well = true;
    f.net = [&](const HttpRequest &r) { if (r.url.compare(0, 18, "http://192.168.1.9") == 0) asked.emplace_back(r.url.substr(18), r.urgent); HttpResponse a; if (well) a.status = 200; else a.error = "no connection"; return a; };
    auto wait = [&](uint32_t ms) { f.skew += ms; c.loop(); c.loop(); c.loop(); };
    wait(5000); wait(5000); well = false; wait(5000); wait(5000); wait(5000);
    CHECK(asked.size() == 5); CHECK(!asked[0].second);
    CHECK_HAS(c.faults_json(), R"("ok":2,"failed":3)"); CHECK_HAS(c.faults_json(), R"("why":"no connection")");
    asked.clear(); CHECK(c.set_value("demo.on", Value::boolean(true), "web page", err)); wait(1); wait(1);
    CHECK(asked.size() == 2 && asked[0].second && asked[1].second);
    CHECK_HAS(c.faults_json(), "\\\"Boost\\\" could not be changed: no connection");
    well = true; wait(5000); CHECK_HAS(c.faults_json(), "works again");
    { ApiRequest r; r.method = "GET"; r.path = "/api/faults"; CHECK(api.handle(r).status == 401); r.on_screen = true; CHECK_HAS(api.handle(r).body, "could not be changed"); }
    c.before_restart();
  }
  Core c(f, d.p); c.start(err);
  CHECK_HAS(c.faults_json(), "could not be changed"); CHECK_HAS(c.faults_json(), "works again");
  Journal j(f, d.p + "/j.json");
  for (int i = 0; i < 500; i++) j.add('W', "a", i % 2 ? "same" : "same too");
  CHECK(j.lines().size() == 2 && j.lines().back().times == 250);
  CHECK(j.work() > 0 && !std::ifstream(d.p + "/j.json").good()); f.skew += Journal::SAVE_SOON; j.work(); CHECK(std::ifstream(d.p + "/j.json").good());
  j.add('E', "a", "later"); f.skew += Journal::SAVE_SOON; CHECK(j.work() > 500000);      // the flash is spared
  for (int i = 0; i < 500; i++) j.add('W', "a", std::to_string(i));
  CHECK(j.lines().size() == Journal::MAX_LINES);
  j.clear(); CHECK(j.lines().empty() && !std::ifstream(d.p + "/j.json").good());
}

// Old ways to sign and lock, with the examples of their own standards.
static void test_crypto() {
  Fake f; Dir d; std::string err; Core c(f, d.p); c.start(err);
  CHECK(c.install(simple(f, R"L(
    local function hex(s) return s and (s:gsub('.', function(x) return string.format('%02x', x:byte()) end)) or 'nil' end
    local function raw(h) return (h:gsub('..', function(x) return string.char(tonumber(x, 16)) end)) end
    local out = {hex(kopplo.hash('md5', 'abc')), hex(kopplo.hash('sha1', 'abc')), hex(kopplo.hash('sha256', 'what do ya want for nothing?', 'Jefe'))}
    local key, text = raw '2b7e151628aed2a6abf7158809cf4f3c', raw '6bc1bee22e409f96e93d7e117393172a'
    out[4] = hex(kopplo.aes({mode = 'ecb', key = key}, text))
    out[5] = hex(kopplo.aes({mode = 'cbc', key = key, iv = raw '000102030405060708090a0b0c0d0e0f'}, text))
    out[6] = hex(kopplo.aes({mode = 'ctr', key = key, iv = raw 'f0f1f2f3f4f5f6f7f8f9fafbfcfdfeff'}, text))
    local g = {mode = 'gcm', key = ('\0'):rep(16), iv = ('\0'):rep(12)}
    local sealed = kopplo.aes(g, ('\0'):rep(16))
    out[7] = hex(sealed)
    g.open = true
    out[8] = hex(kopplo.aes(g, sealed)) .. hex(kopplo.aes(g, sealed:sub(1, -2) .. 'x'))
    local p = {key = key, iv = key, pad = true}
    local locked = kopplo.aes(p, 'hello')
    p.open = true
    out[9] = #locked .. kopplo.aes(p, locked) .. hex(kopplo.aes(p, 'short')) .. #kopplo.random(8)
    for i, v in ipairs(out) do kopplo.entity{key = 'v' .. i, name = 'v'} kopplo.update('v' .. i, v) end)L"), true, err));
  const char *want[] = {"900150983cd24fb0d6963f7d28e17f72", "a9993e364706816aba3e25717850c26c9cd0d89d", "5bdcc146bf60754e6a042426089575c75a003f089d2739839dec58b964ec3843",
                        "3ad77bb40d7a3660a89ecaf32466ef97", "7649abac8119b246cee98e9b12e9197d", "874d6191b620e3261bef6864990db6ce",
                        "0388dace60b6a392f328c2b971b2fe78ab6e47d42cec13bdf53a67b21257bddf", "00000000000000000000000000000000nil", "16hellonil8"};
  for (int i = 0; i < 9; i++) CHECK(val(c, "demo.v" + std::to_string(i + 1)).text == want[i]);
  CHECK(!c.install(simple(f, "kopplo.http({url='https://example.com/', own_certificate=true}, function() end)", R"("permissions":{"hosts":["example.com"]})", "2.0.0"), true, err));
  CHECK_HAS(err, "only for devices at home");
}

// The cards of the home page: the owner's order, and those that stay away.
static void test_home() {
  Fake f; Dir d; std::string err; Core c(f, d.p); Api api(c, d.p); api.start(); c.start(err);
  auto call = [&](const char *m, const std::string &path, const std::string &body = "") { ApiRequest r; r.method = m; r.path = path; r.body = body; r.on_screen = true; return api.handle(r); };
  CHECK(c.install(simple(f, "for i = 1, 3 do kopplo.entity{key='p' .. i, name='power', device={id='k' .. i, name='Lamp ' .. i}} end"), true, err));
  CHECK(call("PUT", "/api/home", R"({"order":["demo/k3","demo/k1"],"hidden":["demo/k2"]})").status == 200);
  CHECK(c.home_place("demo/k3") == 0 && c.home_place("demo/k1") == 1 && c.home_place("demo/new") == 2);      // what is new comes last
  CHECK_HAS(call("GET", "/api/hub").body, R"("order":["demo/k3","demo/k1"])");
  for (const char *bad : {"[]", "{", R"({"order":[1],"hidden":[]})", R"({"order":"a","hidden":[]})"}) CHECK(call("PUT", "/api/home", bad).status == 400);
  CHECK(c.home_place("demo/k3") == 0);                 // and a wrong one changes nothing
  { ApiRequest r; r.method = "PUT"; r.path = "/api/home"; r.body = R"({"order":[],"hidden":[]})"; CHECK(api.handle(r).status == 401); }
  { Core c2(f, d.p); c2.start(err); CHECK(c2.home_place("demo/k1") == 1 && c2.home_cards().hidden.count("demo/k2")); }
  CHECK(c.uninstall("demo", err) && c.home_cards().order.empty() && c.home_cards().hidden.empty() && !std::ifstream(d.p + "/home.json").good());
}

// Newer versions: one, all, skipped, by themselves at night, and never with more rights unasked.
static void test_updates() {
  Fake f; Dir d; std::string err; Core c(f, d.p); Api api(c, d.p); api.start(); c.start(err);
  auto call = [&](const char *m, const std::string &body = "") { ApiRequest r; r.method = m; r.path = "/api/updates"; r.body = body; r.on_screen = true; return api.handle(r); };
  { ApiRequest r; r.method = "GET"; r.path = "/api/updates"; CHECK(api.handle(r).status == 401); }
  const std::string code = "kopplo.entity{key='a'}";
  std::string one = simple(f, code, "", "1.1.0", "one"), two = simple(f, code, R"("permissions":{"lan":true,"control":["x.*"]})", "2.0.0", "two"), all;
  auto entry = [](const std::string &id, const std::string &v, const std::string &more, const std::string &file) { JsonDocument e; e["content"] = file; std::string s; serializeJson(e, s); return R"({"id":")" + id + R"(","type":"integration","name":")" + id + R"(","version":")" + v + "\"," + more + s.substr(1); };
  all = "{\"packages\":[" + entry("one", "1.1.0", "", one) + "," + entry("two", "2.0.0", R"("permissions":{"lan":true,"control":["x.*"]},)", two) + "," + entry("three", "9.0.0", R"("api":99,)", "x") + "]}";
  c.catalog.built_in = [&](const std::string &) { return all; };
  for (const char *id : {"one", "two", "three"}) CHECK(c.install(simple(f, code, "", "1.0.0", id), true, err));
  CHECK_HAS(call("GET").body, R"({"id":"one","name":"Demo","have":"1.0.0","version":"1.1.0"},{"id":"two","name":"Demo","have":"1.0.0","version":"2.0.0","more":["lan","control:x.*"]}],"busy":false,"auto":false})");
  CHECK(c.updates.count() == 2);
  // Skipped until there is a newer one.
  CHECK(call("POST", R"({"skip":"one","on":true})").status == 200 && c.updates.count() == 1 && call("POST", R"({"skip":"none","on":true})").status == 400);
  { Core c2(f, d.p); c2.catalog.built_in = c.catalog.built_in; c2.start(err); c2.updates.list(); CHECK(c2.updates.count() == 1); }
  CHECK(call("POST", R"({"skip":"one","on":false})").status == 200 && c.updates.count() == 2);
  // More rights than before: only when the owner has agreed.
  CHECK(call("POST", R"({"install":["one","two"]})").status == 200);
  for (int i = 0; i < 5; i++) c.loop();
  CHECK(c.packages().at("one").manifest.version == "1.1.0" && c.packages().at("two").manifest.version == "1.0.0");
  CHECK_HAS(call("GET").body, R"("error":"It wants to be allowed more than before")");
  CHECK(call("POST", R"({"install":["two"],"agreed":true})").status == 200);
  for (int i = 0; i < 5; i++) c.loop();
  CHECK(c.packages().at("two").manifest.version == "2.0.0" && c.updates.count() == 0 && call("POST", R"({"install":["nothing"]})").status == 400);
  CHECK(call("POST", R"({"auto":true})").status == 200 && c.updates.is_auto() && call("POST", "{}").status == 400);
  { Core c2(f, d.p); c2.start(err); CHECK(c2.updates.is_auto()); }
  Permissions a, b; a.hosts = {"x.se"}; a.read = {"*"}; a.control = {"p.q"}; b.read = {"p.*"}; b.control = {"p.q", "r.*"};
  CHECK(more_than(b, a) == std::vector<std::string>{"control:r.*"} && more_than(a, b) == (std::vector<std::string>{"host:x.se", "read:*"}));
}

// The hub's own software among the updates.
static void test_firmware() {
  Fake f; Dir d; std::string err; Core c(f, d.p); Api api(c, d.p); api.start(); c.start(err);
  auto call = [&](const char *m, const std::string &body = "") { ApiRequest r; r.method = m; r.path = "/api/updates"; r.body = body; r.on_screen = true; return api.handle(r); };
  auto about = [&](const std::string &version, const std::string &more = "", const char *board = "tab") {
    std::string body = std::string(R"({"board":")") + board + R"(","version":")" + version + R"(","size":1000,"sha256":")" + std::string(64, 'a') + R"(","file":"new.bin")" + more + "}";
    return "KFW1 1 " + f.sign(body) + "\n" + body;
  };
  std::string there = about("1.3.0"), asked;
  int looked = 0, restarted = 0, status = 200;
  f.net = [&](const HttpRequest &q) { HttpResponse r; if (q.url.find("/firmware/") == std::string::npos) return r; looked++; asked = q.url; r.status = status; r.body = there; return r; };
  c.firmware.board = "tab"; c.firmware.version = "1.2.0"; c.firmware.room = 2000;
  FirmwareFile got; std::shared_ptr<std::atomic<int>> percent; std::function<void(std::string)> done;
  c.firmware.write = [&](const FirmwareFile &x, std::shared_ptr<std::atomic<int>> p, std::function<void(std::string)> fn) { got = x; percent = p; done = fn; };
  c.firmware.restart = [&] { restarted++; };
  auto later = [&](uint32_t s) { f.skew += s * 1000; for (int i = 0; i < 4; i++) c.loop(); };
  c.loop(); later(61);
  CHECK(looked == 1 && asked == std::string(Firmware::PLACE) + "tab.txt" && c.firmware.found() == "1.3.0" && c.updates.count() == 1);
  CHECK_HAS(call("GET").body, R"({"id":"kopplo_os","name":"Kopplo OS","have":"1.2.0","version":"1.3.0"})");
  later(3600); CHECK(looked == 1);
  CHECK(call("POST", R"({"skip":"kopplo_os","on":true})").status == 200 && c.updates.count() == 0);
  { Core c2(f, d.p); c2.start(err); } CHECK(call("POST", R"({"skip":"kopplo_os","on":false})").status == 200 && c.updates.count() == 1);
  // Never by itself at night.
  CHECK(call("POST", R"({"auto":true})").status == 200);
  for (int i = 0; i < 25; i++) { f.epoch += 3600; later(3600); }
  CHECK(!done);
  // Packages first, then the hub.
  CHECK(c.install(simple(f, "", "", "1.0.0", "one"), true, err));
  const std::string one = simple(f, "", "", "1.1.0", "one");
  JsonDocument e; e["packages"][0]["id"] = "one"; e["packages"][0]["version"] = "1.1.0"; e["packages"][0]["content"] = one;
  std::string all; serializeJson(e, all); c.catalog.built_in = [&](const std::string &) { return all; };
  c.catalog.forget();
  CHECK(call("POST", R"({"install":["kopplo_os","one"]})").status == 200);
  for (int i = 0; i < 4; i++) c.loop();
  CHECK(c.packages().at("one").manifest.version == "1.1.0" && done && got.url == std::string(Firmware::PLACE) + "new.bin" && got.size == 1000 && got.sha256 == std::string(32, '\xaa'));
  percent->store(42);
  CHECK_HAS(call("GET").body, R"("busy":true,"percent":42)");
  CHECK(call("POST", R"({"install":["kopplo_os"]})").status == 400);
  done("Could not download it"); c.loop(); c.loop();
  CHECK_HAS(call("GET").body, R"("error":"Could not download it"})"); CHECK(restarted == 0 && !c.updates.busy());
  CHECK(call("POST", R"({"install":["kopplo_os"]})").status == 200); done(""); c.loop();
  CHECK(restarted == 1 && c.updates.busy());
  // What is not installed.
  struct { std::string text; const char *why; } const bad[] = {{"<html>", "not a description"}, {"KFW1 0 -\n{}", "signature"}, {about("1.4.0").replace(200, 1, "x"), "signature"}, {about("1.4.0", "", "other"), "not for this hub"}, {about("x"), "not for this hub"}};
  FirmwareFile x;
  for (auto &b : bad) { err.clear(); CHECK(!Firmware::parse(c, b.text, "tab", x, err)); CHECK_HAS(err, b.why); }
  { std::string body = R"({"board":"tab","version":"1.4.0","size":10,"sha256":")" + std::string(64, 'a') + R"(","file":"../x"})"; CHECK(!Firmware::parse(c, "KFW1 1 " + f.sign(body) + "\n" + body, "tab", x, err)); }
  auto fresh = [&](const std::string &text, const std::string &back) {
    Core n(f, d.p); n.firmware.board = "tab"; n.firmware.version = "1.2.0"; n.firmware.room = 2000; n.firmware.write = c.firmware.write; n.firmware.went_back = back;
    there = text; n.firmware.look(); n.loop(); return n.firmware.found() + " " + n.firmware.error();
  };
  CHECK(fresh(about("1.1.9"), "") == " " && fresh(about("1.2.0"), "") == " " && fresh(about("1.2.10"), "") == "1.2.10 ");
  CHECK(fresh(about("1.3.0", R"(,"size":3000)"), "") == " ");
  CHECK(fresh(about("1.3.0"), "1.3.0") == "1.3.0 It did not start well, so the hub went back");
  status = 404; CHECK(fresh("", "") == " ");
  CHECK(!c.install(simple(f, "", "", "1.0.0", "kopplo_os"), true, err));
}

// Asks real sockets on 127.0.0.x: one answers as a device, one as something else, the others not at all.
static void test_sweep() {
  int server[2]; uint16_t port = 0; std::atomic<bool> stop{false};
  for (int i = 0; i < 2; i++) {
    server[i] = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in a = {}; a.sin_family = AF_INET; a.sin_port = htons(port); a.sin_addr.s_addr = htonl(0x7F000000 | (i ? 200 : 31)); socklen_t n = sizeof(a);
    CHECK(bind(server[i], (sockaddr *) &a, n) == 0 && listen(server[i], 8) == 0 && getsockname(server[i], (sockaddr *) &a, &n) == 0);
    port = ntohs(a.sin_port);
  }
  std::vector<std::thread> on;
  for (int i = 0; i < 2; i++) on.emplace_back([&, i] {
    while (!stop) {
      int fd = accept(server[i], nullptr, nullptr); if (fd < 0) break;
      char b[256]; ssize_t n = recv(fd, b, sizeof(b), 0);
      std::string s = n > 0 && std::string(b, n).compare(0, 12, "GET /shelly ") == 0 && !i ? "HTTP/1.1 200 OK\r\nX: y\r\n\r\n{\"type\":\"SHPLG-S\",\"mac\":\"AB\"}" : "HTTP/1.1 200 OK\r\n\r\n<html>";
      if (n > 0) send(fd, s.data(), s.size(), MSG_NOSIGNAL);
      close(fd);
    }
  });
  auto all = sweep(0x7F000001, {"GET /other key", "GET /shelly mac"}, port, 300);
  CHECK(all.size() == 1 && all[0].address == "127.0.0.31" && all[0].name == "SHPLG-S" && all[0].service == "GET /shelly mac");
  CHECK(sweep(0, {"GET /shelly mac"}).empty() && sweep(0x7F000001, {}).empty());
  stop = true;
  for (int s : server) { shutdown(s, SHUT_RDWR); close(s); }
  for (auto &t : on) t.join();
  // In the finder: found devices are remembered while other answers come in.
  Fake f; Dir d; std::string err; Core c(f, d.p); c.start(err);
  c.catalog.built_in = [](const std::string &) { return std::string(R"({"packages":[{"id":"demo","type":"integration","name":"Demo","version":"1.0.0","discover":["_demo._tcp","GET /shelly mac"]}]})"); };
  std::vector<std::string> asked, looked;
  c.finder.look = [&](const std::vector<std::string> &s) { looked = s; };
  CHECK(!c.finder.search(err));
  c.finder.ask_all = [&](const std::vector<std::string> &s) { asked = s; };
  CHECK(c.finder.search(err) && c.finder.searching() && asked == std::vector<std::string>{"GET /shelly mac"});
  c.finder.heard({{"GET /shelly mac", "Fan", "192.168.1.9"}}, true);
  c.finder.heard({{"_demo._tcp", "D", "192.168.1.8"}});
  CHECK(!c.finder.searching() && c.finder.searched() == 1 && c.finder.matches().size() == 1 && c.finder.matches()[0].devices.size() == 2 && looked == std::vector<std::string>{"_demo._tcp"});
  f.skew += 1900000; c.finder.heard({});
  CHECK(c.finder.matches().empty() && c.finder.searched() == -1);
  CHECK(Finder::valid("GET /shelly mac") && !Finder::valid("GET shelly mac") && !Finder::valid("GET /x") && !Finder::valid("GET /x a b") && !Finder::valid("GET /x\r\n a"));
}

// Two that control the same thing, and an AI that improves an automation.
static void test_clash() {
  Fake f; Dir d; std::string err; Core c(f, d.p); Api api(c, d.p); api.start(); c.start(err);
  CHECK(c.install(simple(f, "kopplo.entity{key='lamp', type='switch', on_set=function(v) kopplo.update('lamp', v) end} kopplo.update('lamp', false)"), true, err));
  auto save = [&](const char *json, const std::string &by = "") { JsonDocument j; deserializeJson(j, json); std::string id; CHECK(c.automations.save(id, j.as<JsonObjectConst>(), by, err)); return id; };
  std::string a = save(R"({"name":"On","when":[{"type":"time","at":60}],"then":[{"type":"set","entity":"demo.lamp","value":true}]})");
  CHECK(c.automations.json().find("also") == std::string::npos);
  std::string b = save(R"({"name":"Off","when":[{"type":"time","at":90}],"then":[{"type":"set","entity":"demo.lamp","value":false}]})");
  CHECK_HAS(c.automations.json(), R"("also":["Off"])"); CHECK_HAS(c.automations.json(), R"("also":["On"])");
  CHECK(!c.clash("On"));
  auto run = [&](const std::string &id) { CHECK(c.automations.run(id, err)); for (int i = 0; i < 4; i++) c.loop(); };
  run(a); f.skew += 90000; run(b); CHECK(!c.clash("On"));                 // evening and morning
  f.skew += 1000; CHECK(c.set_value("demo.lamp", Value::boolean(true), "web page", err)); run(b); CHECK(!c.clash("Off"));   // the owner's hand
  f.skew += 1000; run(a);
  CHECK(c.clash("On") && c.clash("Off") && c.clash("On")->entity == "demo.lamp"); CHECK_HAS(c.automations.json(), R"("clash":{"with":"Off","entity":"demo.lamp"})"); CHECK_HAS(c.log_json(), "to different things");
  // A better one from an AI, beside the old one until the owner turns it on.
  auto tool = [&](const std::string &id, const char *name) { McpRequest r; r.method = "tools/call"; r.version = "2025-11-25"; r.client = "Claude"; r.body = R"({"jsonrpc":"2.0","id":1,"method":"tools/call","params":{"name":"propose_automation","arguments":{"id":")" + id + R"(","name":")" + name + R"(","when":[{"type":"time","at":70}],"then":[{"type":"set","entity":"demo.lamp","value":true}]}}})"; return api.mcp.handle(r).body; };
  CHECK_HAS(tool(a, "Better"), "Saved");
  CHECK(c.automations.all().size() == 3 && c.automations.all().at(a).name == "On" && c.automations.all().at(a).on);
  std::string better; for (auto &x : c.automations.all()) if (x.second.name == "Better") better = x.first;
  CHECK(!better.empty() && c.automations.all().at(better).replaces == a && !c.automations.all().at(better).on);
  CHECK_HAS(tool(better, "Best"), "Saved");
  CHECK(c.automations.all().size() == 3 && c.automations.all().at(better).name == "Best" && c.automations.all().at(better).replaces == a);
  CHECK(c.automations.turn(better, true, err) && c.automations.all().size() == 2 && !c.automations.all().count(a) && c.automations.all().at(better).replaces.empty());
}

// A small Modbus device on a real socket, to test the client against.
static void test_modbus() {
  int server = socket(AF_INET, SOCK_STREAM, 0);
  sockaddr_in a = {};
  a.sin_family = AF_INET;
  a.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
  socklen_t n = sizeof(a);
  CHECK(bind(server, (sockaddr *) &a, n) == 0 && listen(server, 4) == 0 && getsockname(server, (sockaddr *) &a, &n) == 0);
  std::atomic<int> accepted{0}, writes{0};
  std::thread device([&] {
    for (;;) {
      int fd = accept(server, nullptr, nullptr);
      if (fd < 0) return;
      accepted++;
      uint8_t q[300];
      for (;;) {
        ssize_t k = recv(fd, q, 6, MSG_WAITALL);
        if (k != 6 || recv(fd, q + 6, q[5], MSG_WAITALL) != q[5]) break;
        int start = q[8] << 8 | q[9], count = q[10] << 8 | q[11];
        std::vector<uint8_t> r = {q[0], q[1], 0, 0, 0, 0, q[6], q[7]};
        if (start == 1) break;                                                                // hangs up
        if (start == 2) continue;                                                             // says nothing
        if (start == 3) { r[7] |= 0x80; r.push_back(2); }                                     // refuses
        else if (q[7] == 6 || q[7] == 16) { writes++; r.insert(r.end(), q + 8, q + 12); }
        else { r.push_back(count * 2); for (int i = 0; i < count; i++) { r.push_back((start + i) >> 8); r.push_back(start + i); } }
        r[5] = r.size() - 6;
        if (start == 4) { auto old = r; old[1]--; send(fd, old.data(), old.size(), MSG_NOSIGNAL); }   // first an answer to an older question
        for (size_t i = 0; i < r.size(); i += 5) send(fd, r.data() + i, std::min<size_t>(5, r.size() - i), MSG_NOSIGNAL);
      }
      close(fd);
    }
  });
  uint32_t skew = 0;
  {
    ModbusTcp c([&] { return (uint32_t) (Fake::real() / 1000) + skew; }, [](uint32_t) {});
    auto ask = [&](int start, int count, int function = 3, std::vector<uint16_t> values = {}) {
      ModbusRequest r; r.host = "127.0.0.1"; r.port = ntohs(a.sin_port); r.start = start; r.count = count; r.function = function; r.values = values; r.timeout_ms = 300;
      return c.transact(r);
    };
    ModbusResponse r = ask(1000, 3);
    CHECK(r.error.empty() && r.data == std::string("\x03\xe8\x03\xe9\x03\xea", 6));
    CHECK(ask(100, 125).data.size() == 250 && accepted == 1);                                 // the same connection
    CHECK(ask(4, 2).data == std::string("\0\4\0\5", 4));
    r = ask(3, 1); CHECK(r.exception == 2 && !r.error.empty() && accepted == 1);
    CHECK(ask(50, 1, 6, {7}).error.empty() && ask(50, 2, 16, {7, 8}).error.empty() && writes == 2);
    CHECK(!ask(1, 1).error.empty());                                                          // tried on a new connection, too
    CHECK(accepted == 2 && ask(9, 1).error.empty() && accepted == 3);
    CHECK(ask(1, 1, 6, {1}).error == "the connection was lost" && accepted == 3);             // a write is never repeated
    CHECK(ask(2, 1).error == "no answer" && ask(9, 1).error.empty());
    skew += ModbusTcp::IDLE_MS + 1; c.close_idle(); CHECK(c.open() == 0);
    // the same through an RS485 adapter; the checksums are the ones in the Modbus specification's own examples and tools
    int rtu = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in b = a; b.sin_port = 0;
    CHECK(bind(rtu, (sockaddr *) &b, n) == 0 && listen(rtu, 4) == 0 && getsockname(rtu, (sockaddr *) &b, &n) == 0);
    std::string got;
    std::thread wire([&] {
      const std::vector<std::string> answers = {std::string("\x01\x03\x04\x00\x06\x00\x05\xda\x31", 9), std::string("\x01\x83\x02\xc0\xf1", 5),
                                                std::string("\x01\x03\x04\x00\x06\x00\x05\xda\x32", 9), std::string("\x01\x06\x00\x01\x00\x03\x98\x0b", 8)};
      size_t i = 0;
      while (i < answers.size()) {
        int fd = accept(rtu, nullptr, nullptr);
        char q[8];
        while (i < answers.size() && recv(fd, q, 8, MSG_WAITALL) == 8) {
          got += std::string(q, 8);
          send(fd, answers[i].data(), 4, MSG_NOSIGNAL);
          send(fd, answers[i].data() + 4, answers[i].size() - 4, MSG_NOSIGNAL);
          i++;
        }
        close(fd);
      }
    });
    auto serial = [&](int start, int count, int function = 3, std::vector<uint16_t> values = {}) {
      ModbusRequest r; r.host = "127.0.0.1"; r.port = ntohs(b.sin_port); r.start = start; r.count = count; r.function = function; r.values = values; r.timeout_ms = 500; r.rtu = true;
      return c.transact(r);
    };
    CHECK(serial(0, 2).data == std::string("\0\6\0\5", 4) && got == std::string("\x01\x03\x00\x00\x00\x02\xc4\x0b", 8));
    CHECK(serial(0, 2).exception == 2);
    CHECK(serial(0, 2).error == "damaged answer");
    CHECK(serial(1, 1, 6, {3}).error.empty());
    wire.join(); close(rtu);
    shutdown(server, SHUT_RDWR); close(server);
    CHECK(ask(9, 1).error == "no connection" && ask(9, 1).error == "no connection");
  }
  device.join();
}

// The ESPHome connection against bytes made by another implementation (Python's noiseprotocol) with fixed keys.
static void test_links() {
  auto hex = [](const char *h) { std::string o; for (; *h; h += 2) o += (char) strtol(std::string(h, 2).c_str(), nullptr, 16); return o; };
  struct Fixed : Fake { void random(void *p, size_t n) override { memset(p, 0x11, n); } } f;
  std::string key;
  for (int i = 0; i < 32; i++) key += (char) i;
  int server = socket(AF_INET, SOCK_STREAM, 0);
  sockaddr_in a = {};
  a.sin_family = AF_INET;
  a.sin_addr.s_addr = htonl(INADDR_LOOPBACK);
  socklen_t n = sizeof(a);
  CHECK(bind(server, (sockaddr *) &a, n) == 0 && listen(server, 4) == 0 && getsockname(server, (sockaddr *) &a, &n) == 0);
  uint32_t skew = 0;
  Links links(f, [&] { return (uint32_t) (Fake::real() / 1000) + skew; });
  std::vector<std::string> seen;
  auto open = [&](bool esphome, const std::string &k) {
    seen.clear();
    return links.open({"127.0.0.1", ntohs(a.sin_port), esphome, k}, [&](int, LinkEvent e, int type, std::string data) {
      seen.push_back((e == LinkEvent::Open ? "open" : e == LinkEvent::Data ? "data " + std::to_string(type) + " " : "closed ") + data);
    });
  };
  auto work = [&](int times = 4) { for (int i = 0; i < times; i++) links.work(20); };
  auto call = [&] { links.work(20); int fd = accept(server, nullptr, nullptr); work(2); return fd; };
  auto got = [&](int fd, size_t size) { std::string s(size, 0); return recv(fd, &s[0], size, MSG_WAITALL) == (ssize_t) size ? s : std::string("too short"); };
  auto say = [&](int fd, const std::string &s) { for (size_t i = 0; i < s.size(); i += 7) { send(fd, s.data() + i, std::min<size_t>(7, s.size() - i), MSG_NOSIGNAL); work(1); } work(1); };
  // encrypted
  int id = open(true, key), fd = call();
  CHECK(got(fd, 55) == hex("010000" "010031" "00" "7b4e909bbe7ffe44c465a220037d608ee35897d31ef972f07f74892cb0f73f13d1bc1a38b6793685dc7e2ffdf8ea0933"));
  CHECK(!links.send(id, 1, "yo"));                                                            // not yet
  say(fd, hex("010006" "016865617400") + hex("010031" "00" "0faa684ed28867b97f4a6a2dee5df8ce974e76b7018e3f22a1c4cf2678570f207336b95933b321b1ae86673f689f5c9f"));
  CHECK(seen.size() == 1 && seen[0] == "open" && links.send(id, 1, "yo"));
  CHECK(got(fd, 25) == hex("010016" "082c88d63438ab59874882b7362c0e28e0005362d04a"));
  say(fd, hex("010016" "d9483bf6ef7c73edc117d34b7a7abb32926ad6f4718e") + hex("010014" "471627a10e823187c0393f9a0c58ad5b1f1ea30c"));
  CHECK(seen.size() == 2 && seen[1] == "data 2 hi");
  CHECK(got(fd, 23) == hex("010014" "43113a2b528b4d95999b3025531c7e3fb9ffc600"));             // the ping is answered here
  say(fd, hex("010014" "471627a10e823187c0393f9a0c58ad5b1f1ea30c"));
  CHECK(seen.back() == "closed damaged message" && !links.send(id, 1, "yo"));                 // the same message once more
  close(fd); work(1); CHECK(links.idle());
  open(true, key); fd = call(); say(fd, hex("010001" "01") + hex("010016" "01") + "Handshake MAC failure"); CHECK(seen.size() == 1 && seen[0] == "closed wrong encryption key"); close(fd);
  open(true, key); fd = call(); say(fd, std::string("\0\0\5", 3)); CHECK(seen.back() == "closed the device does not use encryption"); close(fd);
  // not encrypted
  id = open(true, ""); fd = call();
  CHECK(seen.back() == "open" && links.send(id, 1, std::string(200, 'x')) && got(fd, 204) == std::string("\0\xc8\1\1", 4) + std::string(200, 'x'));
  say(fd, std::string("\0\2\x19hi\0\0\7", 8)); CHECK(seen.size() == 2 && seen[1] == "data 25 hi" && got(fd, 3) == std::string("\0\0\x8", 3));
  skew += Links::QUIET_MS + 1; work(); CHECK(got(fd, 3) == std::string("\0\0\7", 3));          // silent for long: is it there?
  skew += Links::DEAD_MS; work(); CHECK(seen.back() == "closed no answer"); close(fd);
  open(true, ""); fd = call(); say(fd, std::string("\1\0\1\1", 4)); CHECK(seen.back() == "closed the device needs its encryption key"); close(fd);
  open(true, ""); fd = call(); say(fd, std::string("\0\xff\xff\xff\xff\1", 6)); CHECK(seen.back() == "closed unexpected answer"); close(fd);
  // bytes as they come
  id = open(false, ""); fd = call(); say(fd, "abc"); CHECK(seen.size() == 2 && seen[1] == "data 0 abc" && links.send(id, 0, "hello") && got(fd, 5) == "hello");
  links.close(id); work(1); CHECK(links.idle() && seen.size() == 2); close(fd);
  id = open(false, ""); fd = call(); close(fd); work(); CHECK(seen.back() == "closed the connection was lost" && links.idle());
  {                                                                                            // both ends of a WebSocket
    std::vector<std::string> server_saw;
    int visitor = 0;
    LinkRequest w;
    w.listen = w.websocket = true; w.protocol = "ocpp1.6";
    w.port = 0;
    int probe = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in free_port = a; free_port.sin_port = 0; socklen_t len = sizeof(free_port);
    CHECK(bind(probe, (sockaddr *) &free_port, len) == 0 && getsockname(probe, (sockaddr *) &free_port, &len) == 0);
    ::close(probe);
    w.port = ntohs(free_port.sin_port);
    const int door = links.open(w, [&](int link, LinkEvent e, int type, std::string data) {
      visitor = link;
      server_saw.push_back((e == LinkEvent::Open ? "open " : e == LinkEvent::Data ? "data " + std::to_string(type) + " " : "closed ") + data);
    });
    work(1);
    LinkRequest c;
    c.host = "127.0.0.1"; c.port = w.port; c.websocket = true; c.path = "/ocpp/CP1"; c.protocol = "ocpp1.6";
    seen.clear();
    auto told = [&](int, LinkEvent e, int type, std::string data) { seen.push_back((e == LinkEvent::Open ? "open" : e == LinkEvent::Data ? "data " + std::to_string(type) + " " : "closed ") + data); };
    int me = links.open(c, told);
    work(8);
    CHECK(server_saw.size() == 1 && server_saw[0] == "open /ocpp/CP1\n127.0.0.1\n" && seen.size() == 1 && seen[0] == "open");
    const std::string large(20000, 'q');
    CHECK(links.send(me, 1, "hi") && links.send(me, 2, large)); work(40);
    CHECK(server_saw.size() == 3 && server_saw[1] == "data 1 hi" && server_saw[2] == "data 2 " + large);
    CHECK(links.send(visitor, 1, "") && links.send(visitor, 1, "yes")); work();
    CHECK(seen.size() == 3 && seen[1] == "data 1 " && seen[2] == "data 1 yes");
    skew += Links::QUIET_MS + 1; work(8); skew += Links::QUIET_MS + 1; work(8); skew += Links::QUIET_MS; work(8);      // pings on both sides keep it open
    CHECK(seen.size() == 3 && links.send(me, 1, "still here")); work(); CHECK(server_saw.back() == "data 1 still here");
    links.close(me); work(6); CHECK(server_saw.back() == "closed the connection was lost" && server_saw.size() == 5);
    // by hand: the example in RFC 6455, a message in pieces with a ping between, and what is refused
    auto knock = [&](const std::string &more) {
      int s = socket(AF_INET, SOCK_STREAM, 0); sockaddr_in to = a; to.sin_port = htons(w.port);
      CHECK(connect(s, (sockaddr *) &to, sizeof(to)) == 0); work(2);
      say(s, "GET /ocpp/CP2 HTTP/1.1\r\nHost: x\r\nUpgrade: websocket\r\nSEC-WebSocket-Key:dGhlIHNhbXBsZSBub25jZQ==\r\n" + more + "\r\n");
      char b[512]; const ssize_t n = recv(s, b, sizeof(b), MSG_DONTWAIT);
      return std::make_pair(s, std::string(b, n > 0 ? n : 0));
    };
    auto good = knock("Sec-WebSocket-Protocol: ocpp2.0.1, ocpp1.6\r\nAuthorization: Basic eDp5\r\n");
    CHECK_HAS(good.second, "Sec-WebSocket-Accept: s3pPLMBiTxaQ9kYGzzhZRbK+xOo=\r\n"); CHECK_HAS(good.second, "Sec-WebSocket-Protocol: ocpp1.6\r\n");
    CHECK(server_saw.back() == "open /ocpp/CP2\n127.0.0.1\nBasic eDp5");
    say(good.first, hex("0183" "00000000" "616263") + hex("8982" "01010101" "7071") + hex("8083" "00000000" "646566"));
    CHECK(server_saw.back() == "data 1 abcdef" && got(good.first, 4) == hex("8a02" "7170"));
    say(good.first, hex("8102" "6869")); CHECK(server_saw.back() == "closed unexpected answer");                // a device must mask
    ::close(good.first);
    const size_t before = server_saw.size();
    for (const char *bad : {"Sec-WebSocket-Protocol: ocpp2.0.1\r\n", "Sec-WebSocket-Protocol: ocpp1.6\r\nOrigin: http://evil.example\r\n"}) {
      auto x = knock(bad); CHECK_HAS(x.second, "400"); ::close(x.first);
    }
    CHECK(server_saw.size() == before);
    std::vector<int> many;
    for (int i = 0; i < 6; i++) { int s = socket(AF_INET, SOCK_STREAM, 0); sockaddr_in to = a; to.sin_port = htons(w.port); (void) !connect(s, (sockaddr *) &to, sizeof(to)); many.push_back(s); work(2); }
    skew += 9000; work(3);                                                                     // who says nothing has to go
    for (int s : many) ::close(s);
    auto again = knock("Sec-WebSocket-Protocol: ocpp1.6\r\n"); CHECK_HAS(again.second, "101");
    links.close(door); work(2); CHECK(links.idle()); ::close(again.first);
    // UDP
    int u = socket(AF_INET, SOCK_DGRAM, 0); sockaddr_in ua = a; ua.sin_port = 0; len = sizeof(ua);
    CHECK(bind(u, (sockaddr *) &ua, len) == 0 && getsockname(u, (sockaddr *) &ua, &len) == 0);
    LinkRequest d; d.host = "127.0.0.1"; d.port = ntohs(ua.sin_port); d.udp = true;
    seen.clear(); me = links.open(d, told); work(2);
    CHECK(seen.size() == 1 && links.send(me, 0, "ask"));
    char b[16]; sockaddr_in from; socklen_t fl = sizeof(from);
    CHECK(recvfrom(u, b, sizeof(b), 0, (sockaddr *) &from, &fl) == 3);
    sendto(u, "one", 3, 0, (sockaddr *) &from, fl); sendto(u, "two", 3, 0, (sockaddr *) &from, fl); work();
    CHECK(seen.size() == 3 && seen[1] == "data 0 one" && seen[2] == "data 0 two");
    links.close(me); work(1); ::close(u); CHECK(links.idle());
  }
  {                                                                                            // a flood of bytes: the rest waits, nothing is lost
    id = open(false, ""); fd = call();
    size_t sent = 0, got_now = 0;
    const std::string much(4096, 'z');
    auto count = [&] { size_t n = 0; for (auto &x : seen) if (x.compare(0, 7, "data 0 ") == 0) n += x.size() - 7; return n; };
    auto pour = [&] { for (int i = 0; i < 300; i++) { while (sent < 300000) { ssize_t n = ::send(fd, much.data(), std::min(much.size(), 300000 - sent), MSG_DONTWAIT | MSG_NOSIGNAL); if (n <= 0) break; sent += n; } links.work(0); } };
    pour(); got_now = count();
    CHECK(got_now >= Links::STREAM && got_now < Links::STREAM + 3000);
    for (int i = 0; i < 6; i++) { skew += 1100; pour(); }
    CHECK(count() == 300000 && seen.back().compare(0, 6, "closed") != 0);
    links.close(id); work(1); close(fd);
  }
  shutdown(server, SHUT_RDWR); close(server);
  open(false, ""); work(); CHECK(seen.back() == "closed no connection");
}

static void test_mcp() {
  Fake f; Dir d; std::string err;
  Core c(f, d.p);
  Api api(c, d.p);
  api.mcp.guide = "the guide";
  api.start(); c.start(err);
  std::string cookie, key;
  auto web = [&](const char *m, const std::string &path, const std::string &body = "") { ApiRequest r; r.method = m; r.path = path; r.body = body; r.token = cookie; r.host = "192.168.1.5"; return api.handle(r); };
  cookie = web("POST", "/api/setup", R"({"password":"correct horse"})").new_token;
  auto make = [&](const char *change) {
    JsonDocument j; deserializeJson(j, web("POST", "/api/ai", std::string(R"({"name":"My AI","change":)") + change + "}").body);
    return std::string(j["key"] | "");
  };
  key = make("false");
  CHECK(key.size() == 71 && slurp(d.p + "/auth.json").find(key) == std::string::npos);
  auto ask = [&](const std::string &body, const std::string &version = "", const std::string &method = "", const std::string &name = "") {
    ApiRequest r; r.method = "POST"; r.path = "/mcp"; r.body = body; r.host = "192.168.1.5"; r.authorization = "Bearer " + key; r.mcp_version = version; r.mcp_method = method; r.mcp_name = name;
    return api.handle(r);
  };
  auto tool = [&](const std::string &name, const std::string &args) { return ask(R"({"jsonrpc":"2.0","id":7,"method":"tools/call","params":{"name":")" + name + R"(","arguments":)" + args + "}}").body; };
  // the earlier protocol
  ApiResponse r = ask(R"({"jsonrpc":"2.0","id":1,"method":"initialize","params":{"protocolVersion":"2025-06-18","capabilities":{},"clientInfo":{"name":"x","version":"1"}}})");
  CHECK(r.status == 200); CHECK_HAS(r.body, "\"protocolVersion\":\"2025-06-18\""); CHECK_HAS(r.body, "\"id\":1");
  r = ask(R"({"jsonrpc":"2.0","method":"notifications/initialized"})"); CHECK(r.status == 202 && r.body.empty());
  r = ask(R"({"jsonrpc":"2.0","id":2,"method":"tools/list"})", "2025-06-18"); CHECK_HAS(r.body, "propose_package"); CHECK(r.body.find("set_value") == std::string::npos && r.body.find("ttlMs") == std::string::npos);
  JsonDocument listed; CHECK(!deserializeJson(listed, r.body)); CHECK(listed["result"]["tools"][1]["inputSchema"]["properties"]["search"]["type"] == "string");
  // the new one
  const std::string meta = R"("_meta":{"io.modelcontextprotocol/protocolVersion":"2026-07-28","io.modelcontextprotocol/clientCapabilities":{}})";
  r = ask(R"({"jsonrpc":"2.0","id":"a","method":"server/discover","params":{)" + meta + "}}", "2026-07-28", "server/discover");
  CHECK(r.status == 200); CHECK_HAS(r.body, "\"supportedVersions\":[\"2026-07-28\""); CHECK_HAS(r.body, "\"resultType\":\"complete\""); CHECK_HAS(r.body, "ttlMs");
  r = ask(R"({"jsonrpc":"2.0","id":3,"method":"tools/call","params":{"name":"get_home",)" + meta + "}}", "2026-07-28", "tools/call", "get_home"); CHECK(r.status == 200); CHECK_HAS(r.body, "time_zone");
  r = ask(R"({"jsonrpc":"2.0","id":3,"method":"tools/call","params":{"name":"get_home",)" + meta + "}}", "2026-07-28", "tools/call", "other"); CHECK(r.status == 400); CHECK_HAS(r.body, "-32020");
  r = ask(R"({"jsonrpc":"2.0","id":3,"method":"tools/list","params":{"_meta":{"io.modelcontextprotocol/protocolVersion":"2030-01-01"}}})", "2030-01-01", "tools/list"); CHECK(r.status == 400); CHECK_HAS(r.body, "-32022");
  r = ask(R"({"jsonrpc":"2.0","id":3,"method":"nothing","params":{)" + meta + "}}", "2026-07-28", "nothing"); CHECK(r.status == 404); CHECK_HAS(r.body, "-32601");
  CHECK(ask("{").status == 400);
  // who gets in, and how far
  std::string good = key;
  key = "kopplo_x"; CHECK(ask(R"({"jsonrpc":"2.0","id":2,"method":"tools/list"})").status == 401); key = ""; CHECK(ask("{}").status == 401); key = good;
  { ApiRequest q; q.method = "GET"; q.path = "/api/packages"; q.authorization = "Bearer " + key; q.token = key; CHECK(api.handle(q).status == 401); q.path = "/mcp"; CHECK(api.handle(q).status == 405); }
  { ApiRequest q; q.method = "POST"; q.path = "/mcp"; q.authorization = "Bearer " + key; q.host = "192.168.1.5"; q.origin = "http://evil.example"; CHECK(api.handle(q).status == 403); }
  // a proposal does nothing until the owner installs it
  CHECK_HAS(tool("package_guide", "{}"), "the guide");
  CHECK_HAS(tool("propose_package", R"({"manifest":{"id":"lamp","name":"Lamp","version":"1.0.0"},"code":"local x = = 1"})"), "main.lua:1:");
  CHECK_HAS(tool("propose_package", R"-({"manifest":{"id":"lamp","version":"1.0.0"},"code":"x()"})-"), "needs a name");
  const std::string lamp = R"lua({"manifest":{"id":"lamp","name":"Lamp","version":"1.0.0","settings":[{"key":"code","label":"Code","type":"secret"},{"key":"level","label":"Level","type":"number","default":1}]},"code":"kopplo.entity{key='on', name='On', type='switch', on_set=function(v) kopplo.update('on', v) end} kopplo.update('on', false) kopplo.log('hello')"})lua";
  CHECK_HAS(tool("propose_package", lamp), "Handed in"); CHECK(c.packages().empty() && api.mcp.proposals().size() == 1);
  { Mcp again(c, d.p); again.start(); CHECK(again.proposals().count("lamp") == 1); }
  CHECK_HAS(web("GET", "/api/hub").body, "\"proposals\":1");
  std::string file = api.mcp.proposals().count("lamp") ? api.mcp.proposals().at("lamp") : "";
  CHECK(web("POST", "/api/packages", file).status == 400 && web("POST", "/api/packages?own=1", file).status == 200 && web("DELETE", "/api/proposals/lamp").status == 200 && api.mcp.proposals().empty());
  run(f, c, 2);
  CHECK_HAS(tool("propose_package", lamp), "version must be higher");
  CHECK_HAS(tool("list_values", R"({"search":"ON"})"), "lamp.on"); CHECK_HAS(tool("get_log", R"({"package":"lamp"})"), "hello"); CHECK_HAS(tool("read_package", R"({"package":"lamp"})"), "on_set");
  CHECK_HAS(tool("set_value", R"({"id":"lamp.on","value":true})"), "-32602");
  std::string first = key;
  key = make("true");
  CHECK_HAS(tool("set_value", R"({"id":"lamp.on","value":true})"), "Sent"); run(f, c, 2); CHECK(val(c, "lamp.on").num == 1);
  CHECK_HAS(tool("set_settings", R"({"package":"lamp","settings":{"code":"1234"}})"), "types passwords"); CHECK_HAS(tool("set_settings", R"({"package":"lamp","settings":{"level":3}})"), "Saved");
  CHECK_HAS(web("GET", "/api/log").body, "set by My AI"); CHECK_HAS(web("GET", "/api/packages/lamp/file").body, "KPKG1");
  // taken back, and still there after a restart
  JsonDocument all; deserializeJson(all, web("GET", "/api/ai").body); CHECK(all["access"].size() == 2);
  CHECK(web("DELETE", std::string("/api/ai/") + (all["access"][1]["id"] | "")).status == 200 && ask("{}").status == 401);
  key = first;
  { Api later(c, d.p); later.start(); ApiRequest q; q.method = "POST"; q.path = "/mcp"; q.authorization = "Bearer " + key; q.body = R"({"jsonrpc":"2.0","id":2,"method":"ping"})"; CHECK(later.handle(q).status == 200); }
}

static void test_automations() {
  Fake f; Dir d; std::string err;
  setenv("TZ", "CET-1CEST,M3.5.0,M10.5.0/3", 1); tzset();
  f.epoch = 1798012740 - 60;                            // Wednesday 23 December 2026, 08:58 in Stockholm
  auto c = std::make_unique<Core>(f, d.p);
  CHECK(c->start(err));
  CHECK(c->install(simple(f, "kopplo.entity{key='t', name='T', unit='C'} kopplo.entity{key='sw', name='Fan', type='switch', on_set=function(v) n = (n or 0) + 1 kopplo.update('sw', v) kopplo.update('n', n) end} kopplo.entity{key='n', name='N'} kopplo.entity{key='in', name='In', type='number', min=-50, max=50, on_set=function(v) kopplo.update('t', v) end} kopplo.update('t', 10)"), false, err));
  std::string pkg = c->packages().begin()->first;
  auto e = [&](const char *k) { return pkg + "." + k; };
  auto warm = [&](double t) { c->set_value(e("in"), Value::number(t), "test", err); run(f, *c, 2); };
  auto fan = [&] { return val(*c, e("sw")); };
  auto make = [&](std::string id, std::string j) {
    for (size_t p; (p = j.find("$")) != std::string::npos;) j.replace(p, 1, pkg + ".");
    JsonDocument doc; deserializeJson(doc, j);
    err.clear();
    return c->automations.save(id, doc.as<JsonObjectConst>(), "", err) ? id : "";
  };
  const std::string on = R"({"type":"set","entity":"$sw","value":true})", off = R"({"type":"set","entity":"$sw","value":false})";
  const std::string hot = R"({"type":"value","entity":"$t","op":"above","value":25})";
  // mistakes are explained
  CHECK(make("", R"({"name":"x","when":[],"then":[)" + on + "]}").empty() && err == "Choose when it should happen");
  CHECK(make("", R"({"name":"x","when":[)" + hot + R"(],"then":[]})").empty() && make("", R"({"name":"","when":[)" + hot + R"(],"then":[)" + on + "]}").empty());
  CHECK(make("", R"({"name":"x","when":[{"type":"time","at":1500}],"then":[)" + on + "]}").empty() && make("nope", R"({"name":"x","when":[)" + hot + R"(],"then":[)" + on + "]}").empty());
  CHECK(make("", R"({"name":"x","when":[{"type":"time","at":100}],"then":[)" + on + R"(],"after":[)" + off + "]}").empty());
  // a value passes a limit: once, and afterwards the other way
  std::string a = make("", R"({"name":"Hot","when":[)" + hot + R"(],"then":[)" + on + R"(],"after":[)" + off + "]}");
  CHECK(!a.empty()); run(f, *c, 2); CHECK(!fan().available());
  warm(26); CHECK(fan().num == 1 && c->automations.all().at(a).active); warm(27); CHECK(val(*c, e("n")).num == 1);
  warm(20); CHECK(fan().num == 0 && fan().available() && !c->automations.all().at(a).active);
  // the power goes while it is on, and it is cool again when the hub is back
  warm(30); CHECK(fan().num == 1);
  c.reset(); c = std::make_unique<Core>(f, d.p); c->start(err); run(f, *c, 2);
  CHECK(fan().num == 0 && c->automations.all().size() == 1 && !c->automations.all().at(a).active);
  // turned off, or removed, in the middle: it cleans up
  warm(30); CHECK(fan().num == 1);
  CHECK(make(a, R"({"name":"Hot","on":false,"when":[)" + hot + R"(],"then":[)" + on + R"(],"after":[)" + off + "]}") == a); run(f, *c, 2); CHECK(fan().num == 0);
  warm(10); warm(30); CHECK(fan().num == 0); CHECK(c->automations.remove(a, err)); warm(10);
  // for a while, with a condition and a pause
  a = make("", R"({"name":"Long","when":[{"type":"value","entity":"$t","op":"above","value":25,"for":60}],"if":[{"type":"time","at":480,"to":600,"days":4},{"type":"value","entity":"$sw","op":"is","value":false}],"then":[)" + on + R"(,{"type":"wait","seconds":30},)" + off + "]}");
  CHECK(!a.empty()); warm(26); run(f, *c, 40); CHECK(fan().num == 0); warm(20); warm(26); run(f, *c, 50); CHECK(fan().num == 0); run(f, *c, 15); CHECK(fan().num == 1); run(f, *c, 32); CHECK(fan().num == 0);
  CHECK(c->automations.remove(a, err)); warm(10);
  // the clock: 09:05 on Wednesdays but not on Thursdays
  setenv("TZ", "CET-1CEST,M3.5.0,M10.5.0/3", 1); tzset();
  a = make("", R"({"name":"Clock","when":[{"type":"time","at":)" + std::to_string(9 * 60 + 8) + R"(,"days":4}],"then":[)" + on + "]}");
  std::string b = make("", R"({"name":"Other day","when":[{"type":"time","at":)" + std::to_string(9 * 60 + 8) + R"(,"days":8}],"then":[)" + off + "]}");
  { time_t t = f.now(); tm l; localtime_r(&t, &l); int left = (9 * 60 + 8 - l.tm_hour * 60 - l.tm_min) * 60; CHECK(left > 0 && left < 900); run(f, *c, left - 65); CHECK(fan().num == 0); run(f, *c, 130); CHECK(fan().num == 1 && c->automations.all().at(b).last_run == 0); }
  c->automations.remove(a, err); c->automations.remove(b, err);
  // two that chase each other are stopped
  a = make("", R"({"name":"A","when":[{"type":"value","entity":"$sw","op":"is","value":true}],"then":[)" + off + "]}");
  b = make("", R"({"name":"B","when":[{"type":"value","entity":"$sw","op":"is","value":false}],"then":[)" + on + "]}");
  run(f, *c, 1); c->set_value(e("sw"), Value::boolean(false), "test", err); run(f, *c, 60);
  CHECK(!c->automations.all().at(a).on || !c->automations.all().at(b).on);
  CHECK_HAS(c->automations.json(), "again and again");
  // by hand
  CHECK(c->automations.run(a, err) && !c->automations.run("nope", err));
  // sunrise in Lund on this day is about 08:35, sunset about 15:35
  c->automations.place(true, 55.7, 13.19);
  a = make("", R"({"name":"Light","when":[{"type":"value","entity":"$t","op":"above","value":25}],"if":[{"type":"sun","op":"up","offset":0}],"then":[)" + on + "]}");
  warm(10); warm(30); CHECK(c->automations.all().at(a).result == "Done");
  { time_t t = f.now(); tm l; localtime_r(&t, &l); f.epoch -= (l.tm_hour * 60 + l.tm_min - 8 * 60 - 20) * 60; } warm(10); warm(30); CHECK(c->automations.all().at(a).result == "The conditions were not met");
  // what a package keeps for itself is there after a restart and gone with the package
  { std::string body = body_of(R"({"id":"keeper","name":"Keeper","version":"1.0.0"})", "kopplo.entity{key='k', name='K'} kopplo.update('k', kopplo.kept('key') or 'none') kopplo.keep('key', 'abc')");
    CHECK(c->install(pack(f, body), false, err)); run(f, *c, 2); CHECK(val(*c, "keeper.k").text == "none");
    c.reset(); c = std::make_unique<Core>(f, d.p); c->start(err); run(f, *c, 2); CHECK(val(*c, "keeper.k").text == "abc");
    CHECK(c->uninstall("keeper", err)); CHECK(c->install(pack(f, body), false, err)); run(f, *c, 2); CHECK(val(*c, "keeper.k").text == "none"); CHECK(c->uninstall("keeper", err)); }
  { std::string live = c->live_json(0); CHECK_HAS(live, ".t\""); JsonDocument j; deserializeJson(j, live); live = c->live_json(j["rev"]); CHECK_HAS(live, "\"values\":[]"); warm(11); CHECK_HAS(c->live_json(j["rev"]), ".t\",11"); }
}

// What a review found, 2026-12-24.
static void test_review() {
  Fake f; Dir d; std::string err; Core c(f, d.p); Api api(c, d.p); api.start(); c.start(err);
  // Too many questions, or no room for a connection: an answer that says so, not an error in the middle of the package's work, after which it would ask nothing any more.
  f.net = [](const HttpRequest &) { HttpResponse r; r.status = 200; r.body = "{\"n\":1}"; return r; };
  CHECK(c.install(pack(f, body_of(R"({"id":"demo","name":"Demo","version":"1.0.0","permissions":{"hosts":["a.example.com"]}})", with_parts("--@use web\nkopplo.entity{key='n'}\nlocal n, extra = 0, 0\n"
    "poll{who='It', every=5, url='https://a.example.com/', use=function() n = n + 1 kopplo.update('n', n) end}\n"
    "kopplo.every(1, function() for _ = 1, 8 do if extra < 200 then extra = extra + 1 kopplo.http({url='https://a.example.com/x'}, function() end) end end end)"))), false, err));
  run(f, c, 90);
  { const double before = val(c, "demo.n").num; run(f, c, 30); CHECK(val(c, "demo.n").num >= before + 4); }
  CHECK(c.uninstall("demo", err));
  CHECK(c.install(simple(f, "kopplo.entity{key='a'} for i = 1, 6 do kopplo.modbus({host='192.168.1.5'}, function(r) kopplo.update('a', r.error) end) end", R"("permissions":{"lan":true})"), false, err));
  run(f, c, 3); CHECK(val(c, "demo.a").text == "too many requests at once" && c.packages().at("demo").script->usage().errors == 0); CHECK(c.uninstall("demo", err));
  f.link_full = true;
  CHECK(c.install(simple(f, "kopplo.entity{key='a'} kopplo.connect({host='192.168.1.5', port=1}, function(e, why) kopplo.update('a', e .. ' ' .. why) end)", R"("permissions":{"lan":true})"), false, err));
  run(f, c, 3); CHECK(val(c, "demo.a").text == "closed too many connections"); CHECK(c.uninstall("demo", err)); f.link_full = false;
  // One who guesses passwords does not lock out the others.
  auto web = [&](const std::string &who, const char *path, const std::string &body, const std::string &token = "") { ApiRequest r; r.method = "POST"; r.path = path; r.body = body; r.host = "192.168.1.5"; r.address = who; r.token = token; return api.handle(r); };
  const std::string cookie = web("10.0.0.2", "/api/setup", R"({"password":"correct horse"})").new_token;
  for (int i = 0; i < 5; i++) CHECK(web("10.0.0.9", "/api/login", R"({"password":"wrong"})").status == 401);
  CHECK(web("10.0.0.9", "/api/login", R"({"password":"correct horse"})").status == 429 && web("10.0.0.2", "/api/login", R"({"password":"correct horse"})").status == 200);
  f.skew += 61000; CHECK(web("10.0.0.9", "/api/login", R"({"password":"wrong"})").status == 401 && web("10.0.0.9", "/api/login", R"({"password":"correct horse"})").status == 429);
  // An AI may not send a password that is there to another address.
  const std::string own = R"("permissions":{"own":["server"]},"settings":[{"key":"server","label":"Server","type":"text"},{"key":"code","label":"Code","type":"secret"}])";
  CHECK(c.install(simple(f, "", own), false, err));
  JsonDocument j; deserializeJson(j, web("10.0.0.2", "/api/ai", R"({"name":"My AI","change":true})", cookie).body);
  auto aim = [&](const char *to) { ApiRequest r; r.method = "POST"; r.path = "/mcp"; r.host = "192.168.1.5"; r.authorization = std::string("Bearer ") + (j["key"] | ""); r.body = std::string(R"({"jsonrpc":"2.0","id":7,"method":"tools/call","params":{"name":"set_settings","arguments":{"package":"demo","settings":{"server":")") + to + "\"}}}}"; return api.handle(r).body; };
  CHECK_HAS(aim("https://a.example.com"), "Saved");
  CHECK(c.set_settings("demo", {{"code", Value::string("1234")}}, err));
  CHECK_HAS(aim("https://evil.example"), "the owner"); CHECK(c.packages().at("demo").settings.at("server").text == "https://a.example.com");
  // The list on the internet may not put unsigned code in the place of signed code, and what the owner went back from does not come again by itself.
  std::string file = simple(f, "kopplo.entity{key='a'}", own, "1.1.0"), body = file.substr(file.find('\n') + 1);
  c.catalog.built_in = [&](const std::string &) { JsonDocument e; e["content"] = file; std::string s; serializeJson(e, s); return R"({"packages":[{"id":"demo","type":"integration","name":"Demo","version":"1.1.0",)" + s.substr(1) + "]}"; };
  c.set_language("sv");
  auto update = [&] { CHECK(c.updates.install({"demo"}, true, err)); for (int i = 0; i < 5; i++) c.loop(); return c.packages().at("demo").manifest.version; };
  file = pack(f, body, false); CHECK(update() == "1.0.0"); CHECK_HAS(c.updates.json(), "not signed");
  file = pack(f, body); CHECK(update() == "1.1.0" && c.updates.count() == 0);
  { ApiRequest r; r.method = "POST"; r.path = "/api/packages/demo/rollback"; r.on_screen = true; CHECK(api.handle(r).status == 200); }
  CHECK(c.packages().at("demo").manifest.version == "1.0.0" && c.updates.list().size() == 1 && c.updates.list()[0].skipped && c.updates.count() == 0);
  // "For a minute" does not count on while the sensor is gone.
  CHECK(c.install(simple(f, "kopplo.entity{key='t', type='number', min=-5, max=50, on_set=function(v) if v < 0 then v = nil end kopplo.update('t', v) end} kopplo.entity{key='on', type='switch', on_set=function(v) kopplo.update('on', v) end}", "", "1.0.0", "room"), false, err));
  JsonDocument rule; deserializeJson(rule, R"({"name":"Hot","when":[{"type":"value","entity":"room.t","op":"above","value":25,"for":60}],"then":[{"type":"set","entity":"room.on","value":true}]})");
  std::string id; CHECK(c.automations.save(id, rule.as<JsonObjectConst>(), "", err));
  auto set = [&](double v) { CHECK(c.set_value("room.t", Value::number(v), "test", err)); };
  set(10); run(f, c, 2); set(30); run(f, c, 30); set(-1); run(f, c, 60); CHECK(!val(c, "room.on").available());
  set(30); run(f, c, 40); CHECK(!val(c, "room.on").available()); run(f, c, 30); CHECK(val(c, "room.on").num == 1);
  // A device that was gone when an automation with an "afterwards" set it is told once more when it is back, unless the owner has set it since.
  CHECK(c.install(simple(f, "local dead, n = false, 0 kopplo.entity{key='gone', type='switch', on_set=function(v) dead = v kopplo.update('gone', v) if v then kopplo.update('car', nil) else kopplo.update('car', false) end end} "
    "kopplo.entity{key='n'} kopplo.entity{key='cheap', type='switch', on_set=function(v) kopplo.update('cheap', v) end} kopplo.entity{key='car', type='switch', on_set=function(v) n = n + 1 kopplo.update('n', n) if not dead then kopplo.update('car', v) end end} kopplo.update('car', false)", "", "1.0.0", "garage"), false, err));
  rule.clear(); deserializeJson(rule, R"({"name":"Charge","when":[{"type":"value","entity":"garage.cheap","op":"is","value":true}],"then":[{"type":"set","entity":"garage.car","value":true}],"after":[{"type":"set","entity":"garage.car","value":false}]})");
  id.clear(); CHECK(c.automations.save(id, rule.as<JsonObjectConst>(), "", err));
  auto put = [&](const char *what, bool v) { CHECK(c.set_value(std::string("garage.") + what, Value::boolean(v), "test", err)); run(f, c, 5); };
  put("cheap", false); put("gone", true); put("cheap", true); CHECK(val(c, "garage.n").num == 1 && !val(c, "garage.car").available());
  put("gone", false); CHECK(val(c, "garage.car").num == 1 && val(c, "garage.n").num == 2);
  put("gone", true); put("gone", false); CHECK(val(c, "garage.car").num == 0 && val(c, "garage.n").num == 2);      // it had heard it: what happens later is not ours
  put("cheap", false); put("gone", true); put("cheap", true); put("car", false); put("gone", false); CHECK(val(c, "garage.car").num == 0);
  // Starting over leaves nothing behind.
  api.start_over = [] {};
  write_file(d.p + "/home.json", "{}", err); if (system(("mkdir -p " + d.p + "/hist/a && echo x > " + d.p + "/hist/a/1.BIN").c_str())) {}
  CHECK(web("10.0.0.2", "/api/start_over", R"({"password":"correct horse"})", cookie).status == 200);
  FILE *left = popen(("find " + d.p + " -type f | grep -v -e hub.json -e auth.json | wc -l").c_str(), "r"); int n = -1; if (fscanf(left, "%d", &n)) {} pclose(left); CHECK(n == 0);
}

#include "home.h"

static void test_history() {
  setenv("TZ", "CET-1CEST,M3.5.0,M10.5.0/3", 1); tzset();
  Fake f; Dir d, sd; std::string err;
  std::string body = body_of(R"({"id":"meter","name":"Meter","version":"1.0.0"})",
    "kopplo.entity{key='t', name='T', unit='°C'} kopplo.entity{key='e', name='E', unit='kWh', class='energy'} kopplo.entity{key='on', name='On', type='binary_sensor'} kopplo.entity{key='w', name='W', type='text'} "
    "local n = 0 local function go() n = n + 1 kopplo.update('t', 20 + n % 2) kopplo.update('e', 1000 + n * 0.1) kopplo.update('on', n % 4 == 0) kopplo.update('w', 'x') end go() kopplo.every(150, go)");
  HistoryCard::Result what = HistoryCard::Ok;
  int mounts = 0;
  auto make = [&] {
    auto c = std::make_unique<Core>(f, d.p);
    c->history.card.path = sd.p;
    c->history.card.mount = [&](std::string &e) { mounts++; if (what != HistoryCard::Ok) e = "why"; return what; };
    c->history.card.unmount = [] {};
    c->history.card.space = [](uint64_t &t, uint64_t &fr) { t = 16000; fr = 9000; };
    c->history.card.format = [&](std::string &) { what = HistoryCard::Ok; return true; };
    CHECK(c->start(err));
    return c;
  };
  // An hour takes 360 steps here, with both threads taking turns.
  auto pass = [&](Core &c, int seconds) { for (int s = 0; s < seconds; s += 10) { f.skew += 10000; f.epoch += 10; for (int i = 0; i < 3; i++) c.loop(); c.history.work(); } c.loop(); };
  f.epoch = 1766404800;                                 // Monday 13:00
  auto c = make();
  CHECK(c->install(pack(f, body), false, err));
  pass(*c, 3 * 3600);
  History::Line l;
  auto good = [](const std::vector<float> &v) { int n = 0; for (float x : v) n += !std::isnan(x); return n; };
  CHECK(c->history.line("meter.t", "day", 0, l) && l.mean.size() == 288 && good(l.mean) >= 36 && good(l.mean) <= 37);
  CHECK(std::fabs(l.mean[280] - 20.5) < .1 && l.min[280] == 20 && l.max[280] == 21);
  CHECK(c->history.line("meter.e", "day", 0, l) && l.meter && l.mean.size() == 24 && std::fabs(l.mean[22] - 2.4) < .15);
  CHECK(c->history.line("meter.on", "day", 0, l) && l.yes_no && l.mean[280] >= 0 && l.mean[280] <= 1);
  CHECK(!c->history.line("meter.t", "decade", 0, l));
  std::string out;
  CHECK(c->history.json({"meter.t", "nope", "meter.w"}, "week", 0, out, err)); CHECK_HAS(out, "\"mean\":[null"); { JsonDocument j; CHECK(!deserializeJson(j, out) && j["series"].size() == 2); }
  CHECK_HAS(c->history.card_json(), "\"ready\""); CHECK_HAS(c->history.card_json(), "\"since\":\"20251222\"");
  CHECK(sd.files("KOPPLO/M") == 1 && sd.files("KOPPLO/H") == 1 && d.files("history/H") == 1 && d.files("history/M") == 0);
  // a restart in the middle of an hour, with half a record at the end of the file: it goes on where it was
  if (system(("printf 'KH\\001' >> " + sd.p + "/KOPPLO/M/20251222.BIN").c_str())) {}
  pass(*c, 1500); c.reset(); f.epoch += 600; c = make(); pass(*c, 3 * 3600);
  CHECK(c->history.line("meter.t", "day", 0, l) && good(l.mean) >= 36 + 5 + 35 && good(l.mean) <= 36 + 5 + 37);
  CHECK(c->history.line("meter.t", "week", 0, l) && l.mean.size() == 168 && good(l.mean) == 7);
  // the card comes out for an hour and back: nothing is missing on it
  { std::string was = sd.p; if (system(("mv " + was + "/KOPPLO " + was + "/away; touch " + was + "/KOPPLO").c_str())) {} what = HistoryCard::None;
    pass(*c, 3600); CHECK_HAS(c->history.card_json(), "\"none\"");
    if (system(("rm " + was + "/KOPPLO; mv " + was + "/away " + was + "/KOPPLO").c_str())) {} what = HistoryCard::Ok; pass(*c, 300); CHECK_HAS(c->history.card_json(), "\"ready\""); }
  // days, over midnight and the change to summer time, from the hub's own storage alone
  c.reset(); sd.~Dir(); new (&sd) Dir; what = HistoryCard::NoFormat; c = make(); pass(*c, 3 * 86400);
  CHECK_HAS(c->history.card_json(), "\"format\"");
  CHECK(c->history.line("meter.e", "week", 0, l) && l.mean.size() == 7 && std::fabs(l.mean[5] - 57.6) < 1.5);
  CHECK(l.at[6] - l.at[5] == 86400 && l.end == l.at[6] + 86400);
  c.reset(); c = make(); pass(*c, 60);
  CHECK(c->history.line("meter.e", "week", 0, l) && std::fabs(l.mean[5] - 57.6) < 1.5);
  CHECK(c->history.line("meter.t", "day", 0, l) && good(l.mean) > 270 && std::fabs(l.mean[100] - 20.5) < .1);       // from the hours
  CHECK(!c->history.ask_card("eat", err) && c->history.ask_card("format", err)); pass(*c, 60); CHECK_HAS(c->history.card_json(), "\"ready\"");
  // a card that restarts the hub is left alone until the owner says so
  c.reset(); if (system(("echo 1 > " + d.p + "/card_try").c_str())) {} int before = mounts; c = make(); pass(*c, 900); CHECK(mounts == before); CHECK_HAS(c->history.card_json(), "\"stopped\"");
  CHECK(c->history.ask_card("again", err)); pass(*c, 30); CHECK(mounts == before + 1); CHECK_HAS(c->history.card_json(), "\"ready\"");
  // summer time: the day has 23 hours
  f.epoch = 1774821600;                                 // 2026-03-30 00:00
  c.reset(); c = make(); pass(*c, 3600); CHECK(c->history.line("meter.t", "year", 0, l) && l.at.size() == 365 && l.at[364] - l.at[363] == 82800);
  // what is on the page: something sensible until the owner has chosen
  { auto now = c->history.chosen(); CHECK(now.size() == 1 && now[0].first == "meter.t"); CHECK(!c->history.choose({{"nope", 0}}, err)); CHECK(c->history.choose({{"meter.e", 3}, {"meter.t", 0}}, err));
    c.reset(); c = make(); pass(*c, 60); now = c->history.chosen(); CHECK(now.size() == 2 && now[0].first == "meter.e" && now[0].second == 3); }
  { ApiResponse x; Api api(*c, d.p); api.start(); std::string token = api.handle({"POST", "/api/setup", R"({"password":"longenough"})", "", "kopplo.local", ""}).new_token;
    auto ask = [&](const char *m, const char *p, const char *b) { ApiRequest q; q.method = m; q.path = p; q.body = b; q.token = token; q.host = "kopplo.local"; return api.handle(q); };
    x = ask("GET", "/api/history?day&back=0&ids=meter.t,meter.e", ""); CHECK(x.status == 200); CHECK_HAS(x.body, "\"used\":["); CHECK(ask("GET", "/api/history?hour&ids=meter.t", "").status == 400);
    CHECK(ask("PUT", "/api/history", R"({"chosen":[["meter.t",2]]})").status == 200); CHECK_HAS(ask("GET", "/api/hub", "").body, R"("history":[["meter.t",2]])");
    CHECK_HAS(ask("GET", "/api/card", "").body, "ready"); CHECK(ask("POST", "/api/card", R"({"do":"eat"})").status == 400);
    ApiRequest q; q.method = "POST"; q.path = "/api/card"; q.body = R"({"do":"format"})"; CHECK(api.handle(q).status == 401); }
  // the memory goes back
  c.reset(); CHECK(f.used == 0);
  unsetenv("TZ"); tzset();
}

int main(int argc, char **argv) {   // argument: run only the tests whose name contains it
  setvbuf(stdout, nullptr, _IOLBF, 0);                  // so that nothing is lost in a crash
  struct { const char *name; void (*fn)(); } tests[] = {
    {"install, update, roll back, uninstall", test_life}, {"signatures and manifests", test_signatures}, {"network addresses", test_addresses},
    {"limits", test_limits}, {"settings", test_settings}, {"control between packages", test_control}, {"late and large answers", test_network},
    {"safe mode", test_safe_mode}, {"power cut during an update", test_power_cut}, {"the real packages", test_real_packages}, {"web interface and login", test_api}, {"the hub's own screen", test_screen_api}, {"list of packages", test_catalog}, {"devices on the network", test_finder}, {"a package once again", test_again}, {"version seven", test_seven}, {"names and rooms", test_looks}, {"the home page", test_home}, {"queues", test_lanes}, {"hashes and ciphers", test_crypto}, {"faults", test_journal}, {"updates", test_updates}, {"the hub's own software", test_firmware}, {"search of the network", test_sweep}, {"conflicts", test_clash}, {"modbus", test_modbus}, {"connections that stay open", test_links}, {"devices that call the hub", test_hook}, {"bluetooth", test_ble}, {"AI access", test_mcp}, {"automations", test_automations}, {"history", test_history}, {"review", test_review}, {"a whole home for some days", test_whole_home}, {"every package, by its own test.json", test_every_package}, {"languages", test_languages}, {"200 installs and uninstalls", test_repeat}};
  for (auto &t : tests) { if (argc > 1 && !strstr(t.name, argv[1])) continue; printf("%s\n", t.name); fflush(stdout); t.fn(); }
  printf("%d checks, %d failed\n", checks, failures);
  return failures != 0;
}
