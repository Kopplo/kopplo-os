// Reaching the hub from outside the home, through the owner's own Tailscale network. Off until the
// owner turns it on. The work is done by microlink; it costs memory only while it is on.
#include <cstdio>
#include <unistd.h>
#include <ArduinoJson.h>
#include "app.h"
#include "esp_log.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "microlink.h"

using namespace kopplo;

static const char FILE_NAME[] = "/data/tailscale.json";
static bool wanted;
static std::string key;                                // only until the hub has joined; then it is deleted
static microlink_t *link_;
static uint32_t since;

static bool save(std::string &err) {
  JsonDocument d;
  d["on"] = wanted;
  if (!key.empty()) d["key"] = key;
  std::string s;
  serializeJson(d, s);
  return write_file(FILE_NAME, s, err);
}

static void start() {
  // They tell of every packet; that costs time and drowns the rest of the log.
  for (const char *tag : {"microlink", "ml_coord", "ml_derp", "ml_h2", "ml_net_io", "ml_netcheck", "ml_noise", "ml_peer_nvs", "ml_stun", "ml_tcp", "ml_udp", "ml_wg_mgr", "ml_zc", "nacl_box", "wg", "wireguard", "wireguardif"})
    esp_log_level_set(tag, ESP_LOG_WARN);
  microlink_config_t c = {};
  c.auth_key = key.c_str();
  c.device_name = "kopplo";
  c.enable_derp = c.enable_stun = c.enable_disco = true;
  c.max_peers = 16;
  c.derp_tls_verify = true;
  link_ = microlink_init(&c);
  if (link_ && microlink_start(link_) != ESP_OK) ESP_LOGE("tailscale", "could not start");
  since = esp_platform().millis();
}

void tailscale_start() {
  std::string s;
  JsonDocument d;
  if (read_file(FILE_NAME, s, 4096) && !deserializeJson(d, s)) { wanted = d["on"] | false; key = d["key"] | ""; }
}

// Called now and then on the core's thread.
void tailscale_check() {
  if (wanted && !link_ && network_online()) start();
  if (link_ && !key.empty() && microlink_is_connected(link_)) {
    std::string err;
    key.clear();                                       // its place in the network is remembered; the key is not needed again
    save(err);
  }
}

bool tailscale_set(bool on, const std::string &new_key, std::string &err) {
  if (on && (new_key.size() < 20 || new_key.size() > 200 || new_key.compare(0, 11, "tskey-auth-") != 0 || new_key.find_first_of(" \r\n\"") != std::string::npos)) {
    err = "That is not a Tailscale auth key. It begins with tskey-auth-";
    return false;
  }
  wanted = on;
  key = on ? new_key : "";
  if (!save(err)) return false;
  if (on) microlink_factory_reset();                   // a new key is a new start
  return true;                                         // the hub restarts: stopping it cleanly can take longer than that
}

void tailscale_forget() {
  unlink(FILE_NAME);
  microlink_factory_reset();
}

std::string tailscale_info() {
  JsonDocument d;
  JsonObject o = d["tailscale"].to<JsonObject>();
  o["on"] = wanted;
  if (wanted) {
    bool in = link_ && microlink_is_connected(link_);
    o["state"] = in ? "connected" : link_ && esp_platform().millis() - since > 120000 ? "failed" : "connecting";
    if (in) {
      char ip[20] = "";
      microlink_ip_to_str(microlink_get_vpn_ip(link_), ip);
      o["address"] = ip;
      int64_t until = microlink_get_key_expiry(link_);
      if (until > 0) o["expires"] = until;
    }
  }
  std::string s;
  serializeJson(d, s);
  return s.substr(1, s.size() - 2);
}
