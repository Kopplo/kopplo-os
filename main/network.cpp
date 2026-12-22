#include <cstring>
#include "app.h"
#include "esp_event.h"
#include "esp_log.h"
#include "esp_mac.h"
#include "esp_netif.h"
#include "esp_netif_sntp.h"
#include "esp_timer.h"
#include "esp_wifi.h"
#include "freertos/FreeRTOS.h"
#include "mdns.h"

static const char *TAG = "network";
static esp_netif_t *sta;
static esp_timer_handle_t retry;
static bool ap_on, online, have_wifi;
static uint32_t tries;
static int64_t online_since;

static void on_event(void *, esp_event_base_t base, int32_t id, void *) {
  if (base == WIFI_EVENT && id == WIFI_EVENT_STA_START) {
    if (have_wifi) esp_wifi_connect();
  } else if (base == WIFI_EVENT && id == WIFI_EVENT_STA_DISCONNECTED) {
    online = false;
    if (!have_wifi) return;
    uint32_t wait = tries < 5 ? 2 : 30;
    tries++;
    esp_timer_stop(retry);
    esp_timer_start_once(retry, (uint64_t) wait * 1000000);
  } else if (base == IP_EVENT && id == IP_EVENT_STA_GOT_IP) {
    if (!online) online_since = esp_timer_get_time();
    online = true;
    tries = 0;
    ESP_LOGI(TAG, "connected");
  }
}

static void open_setup_network() {
  uint8_t mac[6] = {};
  esp_wifi_get_mac(WIFI_IF_STA, mac);
  wifi_config_t ap = {};
  ap.ap.ssid_len = snprintf((char *) ap.ap.ssid, sizeof(ap.ap.ssid), "Kopplo setup %02X%02X", mac[4], mac[5]);
  ap.ap.max_connection = 2;
  ap.ap.channel = 1;
  ap.ap.authmode = WIFI_AUTH_OPEN;
  if (ESP_ERROR_CHECK_WITHOUT_ABORT(esp_wifi_set_mode(WIFI_MODE_APSTA)) != ESP_OK ||
      ESP_ERROR_CHECK_WITHOUT_ABORT(esp_wifi_set_config(WIFI_IF_AP, &ap)) != ESP_OK) return;
  ap_on = true;
  ESP_LOGI(TAG, "setup network \"%s\" is open: http://192.168.4.1", (char *) ap.ap.ssid);
}

void network_start(bool setup_network) {
  ESP_ERROR_CHECK(esp_netif_init());
  ESP_ERROR_CHECK(esp_event_loop_create_default());
  sta = esp_netif_create_default_wifi_sta();
  esp_netif_set_hostname(sta, "kopplo");
  esp_netif_create_default_wifi_ap();
  esp_timer_create_args_t ta = {};
  ta.callback = [](void *) { esp_wifi_connect(); };
  ta.name = "wifi_retry";
  ESP_ERROR_CHECK(esp_timer_create(&ta, &retry));

  wifi_init_config_t ic = WIFI_INIT_CONFIG_DEFAULT();
  ESP_ERROR_CHECK(esp_wifi_init(&ic));                 // the driver keeps the chosen Wi-Fi in flash
  ESP_ERROR_CHECK(esp_event_handler_register(WIFI_EVENT, ESP_EVENT_ANY_ID, on_event, nullptr));
  ESP_ERROR_CHECK(esp_event_handler_register(IP_EVENT, IP_EVENT_STA_GOT_IP, on_event, nullptr));
  ESP_ERROR_CHECK(esp_wifi_set_mode(WIFI_MODE_STA));
  wifi_config_t saved = {};
  have_wifi = esp_wifi_get_config(WIFI_IF_STA, &saved) == ESP_OK && saved.sta.ssid[0];
  if (setup_network || !have_wifi) open_setup_network();
  ESP_ERROR_CHECK(esp_wifi_start());
  esp_wifi_set_ps(WIFI_PS_NONE);                       // a hub on mains power: quick answers matter more

  if (mdns_init() == ESP_OK) {                         // http://kopplo.local
    mdns_hostname_set("kopplo");
    mdns_instance_name_set("Kopplo OS");
    mdns_service_add(nullptr, "_http", "_tcp", 80, nullptr, 0);
  }

  esp_sntp_config_t sc = ESP_NETIF_SNTP_DEFAULT_CONFIG("pool.ntp.org");
  esp_netif_sntp_init(&sc);
}

bool network_join(const std::string &ssid, const std::string &password, std::string &err) {
  wifi_config_t c = {};
  if (ssid.empty() || ssid.size() > sizeof(c.sta.ssid) || password.size() >= sizeof(c.sta.password)) { err = "Check the Wi-Fi name and password."; return false; }
  memcpy(c.sta.ssid, ssid.data(), ssid.size());
  memcpy(c.sta.password, password.data(), password.size());
  c.sta.pmf_cfg.capable = true;
  c.sta.sae_pwe_h2e = WPA3_SAE_PWE_BOTH;
  have_wifi = false;                                   // no retry with the old one meanwhile
  esp_timer_stop(retry);
  esp_wifi_disconnect();
  esp_err_t e = esp_wifi_set_config(WIFI_IF_STA, &c);
  if (e != ESP_OK) { err = esp_err_to_name(e); return false; }
  have_wifi = true;
  tries = 0;
  esp_timer_start_once(retry, 500000);                 // after the answer to the page has been sent
  return true;
}

void network_check(bool setup_done) {
  int64_t now = esp_timer_get_time();
  if (ap_on) {
    // Open for another minute after joining, so the page can show the owner the hub's new address.
    if (!setup_done || !online || now - online_since < 60000000) return;
    ap_on = false;
    ESP_LOGI(TAG, "the setup network is closed");
    esp_wifi_set_mode(WIFI_MODE_STA);
  } else if (!online && online_since == 0 && now > 300000000) {
    // Never online since the start: a new router, or a wrong password. The owner can log in and
    // choose another Wi-Fi. A break in a Wi-Fi that did work opens nothing.
    open_setup_network();
  }
}

std::string network_info() {
  esp_netif_ip_info_t ip = {};
  if (online) esp_netif_get_ip_info(sta, &ip);
  char b[64];
  snprintf(b, sizeof(b), "\"online\":%s,\"address\":\"" IPSTR "\"", online ? "true" : "false", IP2STR(&ip.ip));
  return b;
}
