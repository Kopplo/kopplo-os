#include "kopplo/firmware.h"
#include <ArduinoJson.h>
#include "kopplo/core.h"

namespace kopplo {

// "KFW1 <key> <signature in hex>\n" and then the JSON that is signed.
bool Firmware::parse(Core &core, const std::string &text, const std::string &board, FirmwareFile &out, std::string &err) {
  const size_t nl = text.find('\n');
  int key = 0, n = 0;
  if (nl == std::string::npos || nl > 300 || sscanf(text.c_str(), "KFW1 %3d %n", &key, &n) != 1 || n == 0 || (size_t) n > nl) { err = "not a description of Kopplo OS"; return false; }
  std::string signature, body = text.substr(nl + 1);
  if (!from_hex(text.substr(n, nl - n), signature) || !core.platform().verify(body, signature, key)) { err = "the signature is not valid"; return false; }
  JsonDocument d;
  if (deserializeJson(d, body)) { err = "the description is damaged"; return false; }
  const std::string file = d["file"] | "";
  out.version = d["version"] | "";
  out.size = d["size"] | 0u;
  if (board != (d["board"] | "") || compare_versions(out.version, "0.0.0") <= 0 || !out.size || !from_hex(d["sha256"] | "", out.sha256) || out.sha256.size() != 32 ||
      file.empty() || file.find_first_not_of("abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789._-") != std::string::npos) { err = "the description is not for this hub"; return false; }
  out.url = core.firmware.place + file;
  return true;
}

void Firmware::look() {
  const uint32_t now = core_.platform().millis() | 1;
  if (!write || board.empty() || asking_ || busy_ || (asked_ && now - asked_ < 6 * 3600000)) return;
  asked_ = now;
  asking_ = true;
  HttpRequest q;
  q.url = place + board + ".txt";
  q.max_body = 4096;
  core_.platform().http(std::move(q), [this](HttpResponse r) {
    core_.post([this, r = std::move(r)] {
      asking_ = false;
      if (busy_) return;
      if (r.status == 0) asked_ = core_.platform().millis() - 5 * 3600000 - 1800000;      // no internet: again in half an hour
      if (r.status != 200) return;
      FirmwareFile f;
      std::string err;
      if (!parse(core_, r.body, board, f, err)) { core_.log('W', ID, "new version ignored: " + err); return; }
      // Never an older one, also when somebody puts back an old description that is rightly signed.
      if (compare_versions(f.version, version) <= 0) f = FirmwareFile();
      else if (f.size > room) { core_.log('W', ID, "version " + f.version + " is too large for this hub"); f = FirmwareFile(); }
      if (f.version == file_.version) return;
      file_ = std::move(f);
      error_ = newer() && file_.version == went_back ? "It did not start well, so the hub went back" : "";
      core_.touch();
      core_.post([this] { core_.updates.list(); });    // and it is counted
    });
  });
}

bool Firmware::install(std::string &err) {
  if (busy_) { err = "Updates are being installed already"; return false; }
  if (!newer() || !write) { err = "Not found"; return false; }
  busy_ = true;
  error_.clear();
  percent_ = std::make_shared<std::atomic<int>>(0);
  core_.log('I', ID, "installing version " + file_.version);
  core_.touch();
  write(file_, percent_, [this](std::string e) {
    core_.post([this, e = std::move(e)] {
      core_.touch();
      if (e.empty()) {                                 // stays busy until it has restarted
        core_.log('I', ID, "version " + file_.version + " is in place, restarting");
        if (restart) restart();
        return;
      }
      busy_ = false;
      error_ = e;
      asked_ = 0;                                      // perhaps there is a still newer one by now
      core_.log('W', ID, "not updated: " + e);
    });
  });
  return true;
}

}  // namespace kopplo
