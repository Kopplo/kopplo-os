// New versions of the hub's own software, over the network. The hub has room for two: the new one is written beside the
// running one, checked, and started. If it does not get well, the hub goes back to the old one by itself.
// A version counts only with Kopplo's signature on its description, which holds the size and SHA-256 of the file.
#pragma once
#include <atomic>
#include <cstdint>
#include <functional>
#include <memory>
#include <string>

namespace kopplo {

class Core;

struct FirmwareFile {
  std::string url, version, sha256;                    // the digest as 32 bytes
  uint32_t size{0};
};

class Firmware {
 public:
  static constexpr const char *ID = "kopplo_os";       // its name among the updates
  static constexpr const char *PLACE = "https://raw.githubusercontent.com/Kopplo/kopplo-os/firmware/";
  explicit Firmware(Core &core) : core_(core) {}

  // From the machine. Without them there is nothing to update, as in the simulator.
  std::string board, version;                          // what is running
  std::string place{PLACE};
  uint32_t room{0};                                    // the largest file that fits
  std::string went_back;                               // the version that did not get well the last time, or empty
  // Downloads, checks and writes it, in a thread of its own; `done` with an empty text when it will start at the next restart.
  std::function<void(const FirmwareFile &, std::shared_ptr<std::atomic<int>> percent, std::function<void(std::string err)> done)> write;
  std::function<void()> restart;

  // On the core's thread.
  void look();                                         // asks the internet now and then
  bool newer() const { return !file_.version.empty(); }
  const std::string &found() const { return file_.version; }
  bool install(std::string &err);
  bool busy() const { return busy_; }
  int percent() const { return percent_ ? percent_->load() : 0; }
  const std::string &error() const { return error_; }
  static bool parse(Core &core, const std::string &text, const std::string &board, FirmwareFile &out, std::string &err);

 private:
  Core &core_;
  FirmwareFile file_;
  std::shared_ptr<std::atomic<int>> percent_;
  std::string error_;
  uint32_t asked_{0};
  bool asking_{false}, busy_{false};
};

}  // namespace kopplo
