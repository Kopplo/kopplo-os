// Wi-Fi: the home network, and the hub's own "Kopplo setup" network for choosing it.
// Events only set flags. Everything is decided in network_check(), on the core's thread.
#include <algorithm>
#include <atomic>
#include <cstring>
#include <vector>
#include <ArduinoJson.h>
#include "app.h"
#include "kopplo/sweep.h"
#include "esp_event.h"
#include "esp_log.h"
#include "esp_mac.h"
#include "esp_netif.h"
#include "esp_netif_sntp.h"
#include "esp_timer.h"
#include "esp_wifi.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "lwip/sockets.h"
#include "mdns.h"

static const char *TAG = "network";
static constexpr int64_t SECOND = 1000000;

struct Network { std::string ssid; int signal; bool secure; };

static esp_netif_t *sta;
// Set by the events
static std::atomic<bool> online, lost, scan_done;
static std::atomic<int> lost_reason;
static std::atomic<bool> ap_on;
static std::string setup_name;
// The core's thread only
static wifi_config_t current, previous;                // previous: goes back to it when a new one does not work
static bool have_wifi, have_previous, trying, scanning;   // trying: chosen on the page, never worked yet
static const char *state = "idle";                     // idle, connecting, connected, wrong_password, not_found, failed
static std::string wanted;                             // the name that `state` is about
static int tries;
static int64_t connect_at, online_since, scan_at, scan_started;
static std::vector<Network> around;

static void on_event(void *, esp_event_base_t base, int32_t id, void *data) {
  if (base == IP_EVENT) { online = true; return; }     // only IP_EVENT_STA_GOT_IP is registered
  switch (id) {
    case WIFI_EVENT_STA_DISCONNECTED:
      online = false;
      lost_reason = ((wifi_event_sta_disconnected_t *) data)->reason;
      lost = true;
      break;
    case WIFI_EVENT_SCAN_DONE: scan_done = true; break;
    default: break;
  }
}

// Answers every name with the hub's address, so that phones open the setup page by themselves.
static void dns_task(void *) {
  int s = socket(AF_INET, SOCK_DGRAM, 0);
  sockaddr_in here = {};
  here.sin_family = AF_INET;
  here.sin_port = htons(53);
  here.sin_addr.s_addr = inet_addr("192.168.4.1");     // never on the home network
  timeval wait = {1, 0};
  setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, &wait, sizeof(wait));
  bool ok = s >= 0 && bind(s, (sockaddr *) &here, sizeof(here)) == 0;
  if (!ok) ESP_LOGW(TAG, "no name server on the setup network");
  while (ok && ap_on) {
    uint8_t b[300];
    sockaddr_in from;
    socklen_t len = sizeof(from);
    int n = recvfrom(s, b, 256, 0, (sockaddr *) &from, &len);
    if (n < 17 || (b[2] & 0x80) || b[4] || b[5] != 1) continue;     // one question, not an answer
    int q = 12;
    while (q < n && b[q]) q += b[q] + 1;
    if (q + 5 > n) continue;
    bool a = b[q + 1] == 0 && b[q + 2] == 1;           // an IPv4 address; others get "none"
    n = q + 5;
    b[2] = 0x84 | (b[2] & 1);
    b[3] = 0;
    memset(b + 6, 0, 6);
    if (a) {
      b[7] = 1;
      const uint8_t answer[] = {0xC0, 12, 0, 1, 0, 1, 0, 0, 0, 5, 0, 4, 192, 168, 4, 1};
      memcpy(b + n, answer, sizeof(answer));
      n += sizeof(answer);
    }
    sendto(s, b, n, 0, (sockaddr *) &from, len);
  }
  if (s >= 0) close(s);
  vTaskDelete(nullptr);
}

static void open_setup_network() {
  uint8_t mac[6] = {};
  esp_wifi_get_mac(WIFI_IF_STA, mac);
  wifi_config_t ap = {};
  ap.ap.ssid_len = snprintf((char *) ap.ap.ssid, sizeof(ap.ap.ssid), "Kopplo setup %02X%02X", mac[4], mac[5]);
  ap.ap.max_connection = 4;
  ap.ap.channel = 1;
  ap.ap.authmode = WIFI_AUTH_OPEN;
  if (ESP_ERROR_CHECK_WITHOUT_ABORT(esp_wifi_set_mode(WIFI_MODE_APSTA)) != ESP_OK ||
      ESP_ERROR_CHECK_WITHOUT_ABORT(esp_wifi_set_config(WIFI_IF_AP, &ap)) != ESP_OK) return;
  setup_name = (char *) ap.ap.ssid;
  ap_on = true;
  xTaskCreate(dns_task, "setup_dns", 3072, nullptr, 3, nullptr);
  ESP_LOGI(TAG, "setup network \"%s\" is open: http://192.168.4.1", (char *) ap.ap.ssid);
}

static void scan() {
  if (scanning) return;
  wifi_scan_config_t c = {};
  c.scan_time.active.min = 60;
  c.scan_time.active.max = 120;                        // short, so guests on the setup network stay connected
  scan_done = false;
  scanning = esp_wifi_scan_start(&c, false) == ESP_OK;
  scan_started = esp_timer_get_time();
  if (!scanning) scan_at = scan_started + 2 * SECOND;  // busy connecting: again soon
}

static void read_scan() {
  scanning = false;
  uint16_t n = 40;
  std::vector<wifi_ap_record_t> found(n);
  if (esp_wifi_scan_get_ap_records(&n, found.data()) != ESP_OK) return;
  std::vector<Network> list;
  for (int i = 0; i < n; i++) {
    std::string ssid((const char *) found[i].ssid, strnlen((const char *) found[i].ssid, 32));
    if (ssid.empty() || ssid.rfind("Kopplo setup ", 0) == 0) continue;
    auto same = std::find_if(list.begin(), list.end(), [&](const Network &x) { return x.ssid == ssid; });
    if (same == list.end()) list.push_back({ssid, found[i].rssi, found[i].authmode != WIFI_AUTH_OPEN});
    else same->signal = std::max<int>(same->signal, found[i].rssi);
  }
  std::sort(list.begin(), list.end(), [](const Network &a, const Network &b) { return a.signal > b.signal; });
  if (!list.empty() || around.empty()) around = std::move(list);
}

static std::string name_of(const wifi_config_t &c) { return std::string((const char *) c.sta.ssid, strnlen((const char *) c.sta.ssid, 32)); }

void network_start(bool setup_network) {
  ESP_ERROR_CHECK(esp_netif_init());
  ESP_ERROR_CHECK(esp_event_loop_create_default());
  sta = esp_netif_create_default_wifi_sta();
  esp_netif_set_hostname(sta, "kopplo");
  esp_netif_create_default_wifi_ap();

  wifi_init_config_t ic = WIFI_INIT_CONFIG_DEFAULT();
  ESP_ERROR_CHECK(esp_wifi_init(&ic));                 // the driver keeps the chosen Wi-Fi in flash
  ESP_ERROR_CHECK(esp_event_handler_register(WIFI_EVENT, ESP_EVENT_ANY_ID, on_event, nullptr));
  ESP_ERROR_CHECK(esp_event_handler_register(IP_EVENT, IP_EVENT_STA_GOT_IP, on_event, nullptr));
  ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
  have_wifi = esp_wifi_get_config(WIFI_IF_STA, &current) == ESP_OK && current.sta.ssid[0];
  ESP_ERROR_CHECK(esp_wifi_start());
  esp_wifi_set_ps(WIFI_PS_NONE);                       // a hub on mains power: quick answers matter more
  int64_t now = esp_timer_get_time();
  if (have_wifi) { connect_at = now + SECOND / 2; wanted = name_of(current); state = "connecting"; }
  if (setup_network || !have_wifi) open_setup_network();
  if (!have_wifi) scan_at = now + SECOND / 2;

  if (mdns_init() == ESP_OK) {                         // http://kopplo.local
    mdns_hostname_set("kopplo");
    mdns_instance_name_set("Kopplo OS");
    mdns_service_add(nullptr, "_http", "_tcp", 80, nullptr, 0);
  }

  esp_sntp_config_t sc = ESP_NETIF_SNTP_DEFAULT_CONFIG("pool.ntp.org");
  esp_netif_sntp_init(&sc);
}

static void use(const wifi_config_t &c) {
  current = c;
  tries = 0;
  esp_wifi_disconnect();
  esp_err_t e = esp_wifi_set_config(WIFI_IF_STA, &current);
  if (e != ESP_OK) ESP_LOGE(TAG, "the Wi-Fi could not be saved: %s", esp_err_to_name(e));
}

bool network_join(const std::string &ssid, const std::string &password, std::string &err) {
  wifi_config_t c = {};
  if (ssid.empty() || ssid.size() > sizeof(c.sta.ssid) || password.size() >= sizeof(c.sta.password) || (!password.empty() && password.size() < 8)) {
    err = "Check the Wi-Fi name and password.";
    return false;
  }
  memcpy(c.sta.ssid, ssid.data(), ssid.size());
  memcpy(c.sta.password, password.data(), password.size());
  c.sta.pmf_cfg.capable = true;
  c.sta.sae_pwe_h2e = WPA3_SAE_PWE_BOTH;
  c.sta.scan_method = WIFI_ALL_CHANNEL_SCAN;           // the strongest of several with this name
  c.sta.sort_method = WIFI_CONNECT_AP_BY_SIGNAL;
  if (have_wifi && !trying) { previous = current; have_previous = true; }
  have_wifi = trying = true;
  wanted = ssid;
  state = "connecting";
  online = false;
  online_since = 0;
  // A second later: the page must get its answer first, over the Wi-Fi that is about to change.
  current = c;
  tries = -1;
  connect_at = esp_timer_get_time() + SECOND;
  return true;
}

static void joining_failed(int reason) {
  state = reason == WIFI_REASON_NO_AP_FOUND || (reason >= WIFI_REASON_NO_AP_FOUND_W_COMPATIBLE_SECURITY && reason <= WIFI_REASON_NO_AP_FOUND_IN_RSSI_THRESHOLD) ? "not_found"
        : reason == WIFI_REASON_4WAY_HANDSHAKE_TIMEOUT || reason == WIFI_REASON_HANDSHAKE_TIMEOUT || reason == WIFI_REASON_AUTH_FAIL || reason == WIFI_REASON_MIC_FAILURE ? "wrong_password" : "failed";
  ESP_LOGW(TAG, "the new Wi-Fi did not work: %s (%d)", state, reason);
  trying = false;
  have_wifi = have_previous;
  use(have_previous ? previous : wifi_config_t{});
  connect_at = have_wifi ? esp_timer_get_time() + 2 * SECOND : 0;
}

uint32_t network_check() {
  int64_t now = esp_timer_get_time();
  if (online) {
    if (!online_since) {
      online_since = now;
      ESP_LOGI(TAG, "connected");
      // Back on the previous one after a failure: `state` still tells the page what went wrong.
      if (name_of(current) == wanted) state = "connected";
      trying = have_previous = false;
      tries = 0;
    }
    if (tries >= 0) connect_at = 0;
    lost = false;
  } else if (lost.exchange(false) && have_wifi && tries >= 0 && !connect_at) {
    int reason = lost_reason;
    ESP_LOGW(TAG, "no Wi-Fi (%d)", reason);
    if (reason != WIFI_REASON_ASSOC_LEAVE) tries++;      // that one can be our own disconnect
    if (trying && tries >= 3) joining_failed(reason);
    else connect_at = now + (tries < 5 ? 2 : 30) * SECOND;
  }
  if (connect_at && now >= connect_at) {
    if (scanning && now - scan_started < 5 * SECOND) return 200;    // not both at once
    connect_at = 0;
    if (tries < 0) use(current);
    online_since = online ? online_since : 0;
    lost = false;
    esp_err_t e = esp_wifi_connect();
    if (e != ESP_OK) { ESP_LOGW(TAG, "connect: %s", esp_err_to_name(e)); connect_at = now + 5 * SECOND; }
  }

  if (scanning && scan_done.exchange(false)) read_scan();
  else if (scanning && now - scan_started > 15 * SECOND) scanning = false;
  if (scan_at && now >= scan_at && !trying) { scan_at = 0; scan(); }

  static int64_t offline_since;
  if (online) offline_since = 0; else if (!offline_since) offline_since = now;
  if (ap_on) {
    // Long enough for the page to show the hub's new address. When it closes, the phone goes back
    // to the home network by itself and the page continues there.
    if (online && now - online_since > 45 * SECOND) {
      ap_on = false;
      ESP_LOGI(TAG, "the setup network is closed");
      esp_wifi_set_mode(WIFI_MODE_STA);
    }
  } else if (!online && now - offline_since > 180 * SECOND) {
    // No Wi-Fi for three minutes: perhaps a new router. The owner can log in there and choose
    // another; the hub keeps trying the old one too.
    open_setup_network();
  }
  return ap_on || trying || scanning || connect_at ? 250 : 2000;
}

std::string network_list() {
  static int64_t last;
  int64_t now = esp_timer_get_time();
  if (!trying && !scanning && now - last > 10 * SECOND) { last = now; scan(); }
  JsonDocument d;
  d["scanning"] = scanning || scan_at != 0;
  JsonArray a = d["networks"].to<JsonArray>();
  for (auto &n : around) {
    JsonObject o = a.add<JsonObject>();
    o["ssid"] = n.ssid;
    o["signal"] = n.signal;
    o["secure"] = n.secure;
  }
  std::string s;
  serializeJson(d, s);
  return s;
}

// Asks everything at once and listens for three seconds, on a thread that ends then.
void network_look(kopplo::Core &core, const std::vector<std::string> &services) {
  struct Look { kopplo::Core &core; std::vector<std::string> services; };
  auto *job = new Look{core, services};
  auto work = [](void *p) {
    std::unique_ptr<Look> look((Look *) p);
    std::vector<kopplo::Neighbour> all;
    std::vector<std::pair<std::string, mdns_search_once_t *>> asked;
    if (online) for (const std::string &s : look->services) {
      size_t dot = s.find('.');
      auto *q = mdns_query_async_new(nullptr, s.substr(0, dot).c_str(), s.substr(dot + 1).c_str(), MDNS_TYPE_PTR, 3000, 20, nullptr);
      if (q) asked.push_back({s, q});
    }
    for (auto &a : asked) {
      mdns_result_t *found = nullptr;
      uint8_t n = 0;
      bool ended = mdns_query_async_get_results(a.second, 4000, &found, &n);
      for (mdns_result_t *r = found; r; r = r->next) {
        if (!r->instance_name) continue;
        esp_ip4_addr_t ip = {};
        for (mdns_ip_addr_t *x = r->addr; x && !ip.addr; x = x->next) if (x->addr.type == ESP_IPADDR_TYPE_V4) ip = x->addr.u_addr.ip4;
        if (!ip.addr && r->hostname) mdns_query_a(r->hostname, 1000, &ip);
        if (!ip.addr) continue;
        char b[20];
        snprintf(b, sizeof(b), IPSTR, IP2STR(&ip));
        all.push_back({a.first, r->instance_name, b});
      }
      mdns_query_results_free(found);
      if (ended) mdns_query_async_delete(a.second);
    }
    ESP_LOGI(TAG, "looked for %d kinds of devices on the network: %d answers", (int) asked.size(), (int) all.size());
    kopplo::Core &core = look->core;
    core.post([&core, all = std::move(all)]() mutable { core.finder.heard(std::move(all)); });
    look.reset();
    vTaskDelete(nullptr);
  };
  if (xTaskCreate(work, "look", 4096, job, 2, nullptr) != pdPASS) { delete job; core.post([&core] { core.finder.heard({}); }); }
}

// Every address on the home network, for devices that do not make themselves known. Up to a minute.
void network_search(kopplo::Core &core, const std::vector<std::string> &questions) {
  struct Search { kopplo::Core &core; std::vector<std::string> questions; };
  auto *job = new Search{core, questions};
  auto work = [](void *p) {
    std::unique_ptr<Search> search((Search *) p);
    kopplo::Core &core = search->core;
    esp_netif_ip_info_t ip = {};
    if (online) esp_netif_get_ip_info(sta, &ip);
    std::vector<kopplo::Neighbour> all = kopplo::sweep(ntohl(ip.ip.addr), search->questions);
    ESP_LOGI(TAG, "searched every address: %d devices, %u bytes of stack left", (int) all.size(), (unsigned) uxTaskGetStackHighWaterMark(nullptr));
    core.post([&core, all = std::move(all)]() mutable { core.finder.heard(std::move(all), true); });
    search.reset();
    vTaskDelete(nullptr);
  };
  if (xTaskCreate(work, "search", 6144, job, 2, nullptr) != pdPASS) { delete job; core.post([&core] { core.finder.heard({}, true); }); }
}

// The radio chip is asked now and then, not each time the page is drawn: when it is silent, a question holds up
// the core for five seconds.
static int silent = 0;
static int signal_now() {
  static int last = 0;
  static int64_t next = 0;
  if (esp_timer_get_time() < next) return last;
  const bool ok = esp_wifi_sta_get_rssi(&last) == ESP_OK;
  if (ok) silent = 0; else { last = 0; silent++; ESP_LOGW("network", "the radio chip does not answer (%d)", silent); }
  next = esp_timer_get_time() + (ok ? 10000000 : 60000000);
  return last;
}
bool network_stuck() {
  signal_now();                                        // also when nobody looks at a page
  return silent >= 4;
}

std::string network_info() {
  JsonDocument d;
  d["online"] = online.load();
  d["wifi"] = state;
  d["ssid"] = name_of(current);
  if (ap_on) d["setup_name"] = setup_name;
  d["wanted"] = wanted;                                // what "wifi" is about
  if (online) {
    esp_netif_ip_info_t ip = {};
    esp_netif_get_ip_info(sta, &ip);
    char b[20];
    snprintf(b, sizeof(b), IPSTR, IP2STR(&ip.ip));
    d["address"] = b;
    if (int signal = signal_now()) d["signal"] = signal;
  }
  std::string s;
  serializeJson(d, s);
  return s.substr(1, s.size() - 2);
}

bool network_online() { return online; }

void network_forget() {
  wifi_config_t none = {};
  have_wifi = trying = false;
  connect_at = 0;
  esp_wifi_set_config(WIFI_IF_STA, &none);
}
