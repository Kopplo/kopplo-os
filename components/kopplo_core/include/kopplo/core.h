// Kopplo OS core. Knows nothing about any device, service, country or screen: all of that is
// packages. One thread calls start() and then loop(); other threads use call().
#pragma once
#include <deque>
#include <functional>
#include <map>
#include <memory>
#include <mutex>
#include <set>
#include <string>
#include <vector>
#include "kopplo/automations.h"
#include "kopplo/ble.h"
#include "kopplo/catalog.h"
#include "kopplo/finder.h"
#include "kopplo/entity.h"
#include "kopplo/energy.h"
#include "kopplo/history.h"
#include "kopplo/journal.h"
#include "kopplo/package.h"
#include "kopplo/platform.h"
#include "kopplo/script.h"
#include "kopplo/firmware.h"
#include "kopplo/updates.h"

namespace kopplo {

enum class PackageState { Off, NeedsSetup, Running, Error };
const char *to_string(PackageState s);

// What the owner has chosen for a value ("key") or a device ("/id", "/" for the package itself).
// The home page as the owner arranged it. A card is "<package>/<device>", or "<package>@<room>" for the thermostats of one floor.
struct HomeCards { std::vector<std::string> order; std::set<std::string> hidden; };
struct Look { std::string name, room; bool hidden{false}; };

struct Installed {
  Manifest manifest;
  bool is_signed{false}, enabled{true};
  PackageState state{PackageState::Off};
  std::string error;                                   // plain words, for the owner
  std::map<std::string, Value> settings;
  std::map<std::string, Look> looks;
  Words words;                                         // translations into the hub's language
  std::unique_ptr<Script> script;
  uint32_t retry_at{0}, retry_delay{0};
  uint64_t cpu_before{0};
  float load{0};                                       // percent of one processor core, lately
};

bool read_file(const std::string &path, std::string &out, size_t max);
void remove_files(const std::string &dir);            // all of them, also in the folders inside
// Written beside the old file and then renamed: a power cut leaves the old or the new one.
bool write_file(const std::string &path, const std::string &data, std::string &err);

class Core {
 public:
  static constexpr int CRASHES_BEFORE_SAFE_MODE = 3;
  static constexpr uint32_t HEALTHY_AFTER_MS = 120000;
  static constexpr size_t MEMORY_RESERVE = 4 * 1024 * 1024;   // never given to packages
  static constexpr size_t MAX_PACKAGES = 40;

  Core(Platform &platform, std::string root) : automations(*this, root), history(*this, root), energy(*this, root), journal(platform, root + "/faults.json"), catalog(*this), finder(*this), ble(platform), firmware(*this), updates(*this, root), platform_(platform), root_(std::move(root)) {
    ble.on_advert = [this](Advert a) {
      auto heard = std::make_shared<Advert>(std::move(a));
      post([this, heard] {
        for (auto &kv : packages_) {
          Script *s = kv.second.script.get();
          if (s && !s->dead() && (heard->company ? s->companies() : s->services()).count(heard->id)) s->on_ble(heard.get());
        }
      });
    };
  }
  Automations automations;
  History history;
  Energy energy;
  Journal journal;
  Catalog catalog;
  Finder finder;
  Ble ble;
  Firmware firmware;
  Updates updates;
  ~Core();

  bool start(std::string &err);
  void before_restart();                               // one that somebody wanted: it does not count as a crash
  uint32_t loop();                                     // returns ms until there is something to do
  void post(std::function<void()> fn);                 // from any thread: run on the core's thread
  void on_wake(std::function<void()> fn) { wake_ = std::move(fn); }

  // --- packages (on the core's thread)
  bool inspect(const std::string &file, Package &out, std::string &err) { return parse_package(file, platform_, out, err, language_); }
  // allow_own: the owner has looked at an unsigned package and accepted it.
  // as: "sonos-2", when the file is for a package that was added again.
  bool install(const std::string &file, bool allow_own, std::string &err, const std::string &as = "");
  // Adds a package once more, for a second device or account. Gives the new id.
  bool add_again(const std::string &id, std::string &added, std::string &err);
  bool uninstall(const std::string &id, std::string &err);
  bool rollback(const std::string &id, std::string &err);
  bool set_enabled(const std::string &id, bool on, std::string &err);
  bool set_settings(const std::string &id, const std::map<std::string, Value> &changes, std::string &err);
  const std::map<std::string, Installed> &packages() const { return packages_; }
  void set_language(const std::string &code);          // before start(), or later: takes effect at once
  const std::string &language() const { return language_; }
  std::string translate(const std::string &package, const std::string &text) const;
  bool safe_mode() const { return safe_mode_; }

  // --- values
  EntityStore &entities() { return entities_; }
  // As the owner sees them: with the names and rooms of their own choice.
  std::string value_name(const Entity &e) const;       // "Power", under the heading of its device
  std::string full_name(const Entity &e) const;        // "Kitchen, Power", anywhere else
  std::string device_name(const std::string &package, const std::string &device) const;
  // Another package with the same address: easily the reason when this one gets no answer. Empty: none.
  std::string same_address(const Installed &p) const;
  std::string room_of(const std::string &package, const std::string &device) const;      // the owner's, otherwise what the device says
  const Look &look(const std::string &package, const std::string &key) const;
  std::string looks_json(const std::string &package) const;
  const HomeCards &home_cards() const { return home_cards_; }
  bool set_home_cards(const std::string &json, std::string &err);                          // {"order":[],"hidden":[]}
  size_t home_place(const std::string &card) const;                                        // where it stands; new ones last
  bool set_looks(const std::string &package, const std::string &json, std::string &err);   // changes only what is in it
  // Checks the value and passes it to the package that owns the entity.
  bool set_value(const std::string &id, const Value &v, const std::string &source, std::string &err);

  // Who else may set this value: other automations that are on, and packages allowed to control it (not those allowed everything).
  std::set<std::string> controllers(const std::string &id, const std::string &except) const;
  // Two of them set the same value to different things shortly after each other. "" when nothing of the kind happened to `who` lately.
  struct Clash { std::string a, b, entity; int64_t time; };
  const Clash *clash(const std::string &who) const;

  // JSON for the web page and the AI. Secrets are never included.
  std::string packages_json(const std::string &only = "", bool owner = true) const;
  // What the hub itself knows for a setting that is still empty; nothing when it does not.
  std::function<Value(const std::string &package, const SettingDef &)> suggest;
  std::string entities_json(const std::string &package = "") const;
  // What has changed since the caller last asked: values only. A new `shape` means that something else
  // changed (a package, an automation, a new value) and the lists should be read again.
  std::string live_json(uint32_t since) const;
  void touch() { shape_++; }
  void listen_again() { listen_ = true; }              // a package begins or ends to listen for Bluetooth
  uint32_t shape() const { return shape_; }
  std::string kept(const std::string &id, const std::string &key) const;
  bool keep(const std::string &id, const std::string &key, const std::string &value, std::string &err);
  std::string resources_json() const;
  // The latest messages, [[time, level, package, text], ...]. In memory only.
  std::string log_json(const std::string &package = "") const;
  // `keep`: also over a restart, as warnings and errors always are, see journal.h.
  void log(char level, const std::string &tag, const std::string &text, bool keep = false);
  // An answer to a package's request, or what went wrong. `key`: the value somebody wanted to change with it.
  void answered(const std::string &id, uint32_t generation, const std::string &key, const std::string &fault, uint32_t asked);
  std::string faults_json() const;                     // {"faults": [[first, last, level, package, text, times], ...], "packages": [...]}
  // Every request of a package, for half an hour after the owner asked for it. Never what was sent: it can hold passwords.
  bool detailed(const std::string &package) const;
  void detail(const std::string &package, const std::string &text);
  bool set_detailed(const std::string &package, bool on);
  std::string details_json() const;
  const std::string &details() const { return details_; }
  bool package_file(const std::string &id, std::string &out) const { return packages_.count(id) && read_file(path_("pkg", id + ".kpkg"), out, MAX_PACKAGE_BYTES); }

  Platform &platform() { return platform_; }
  Script *script(const std::string &id, uint32_t generation);

 private:
  std::string path_(const char *dir, const std::string &name) const { return root_ + "/" + dir + "/" + name; }
  void start_package_(const std::string &id);
  void stop_package_(Installed &p);
  void fail_(Installed &p, const std::string &err);
  bool load_package_(const std::string &id, std::string &err);
  bool swap_in_(const std::string &id, const std::string &file, std::string &err);
  bool save_state_(std::string &err);
  bool save_settings_(const Installed &p, std::string &err);
  void changed_(const Entity &e);
  void watch_(const Entity &e, const Value &v, const std::string &source);

  void measure_();
  uint32_t hear_();
  bool listen_{false}, hears_{false}, deaf_told_{false};
  uint32_t shape_{1};
  uint64_t measured_{0}, busy_us_{0};
  struct Last { std::string by; Value value; uint32_t at; };
  static constexpr uint32_t CLASH_MS = 60000;
  static constexpr int64_t CLASH_KEPT = 86400;
  std::map<std::string, Last> last_set_;               // by an automation or a package, never by hand
  std::vector<Clash> clashes_;
  struct LogLine { int64_t time; char level; std::string tag, text; };
  static constexpr size_t MAX_LOG = 150;
  std::deque<LogLine> log_;
  static constexpr size_t MAX_DETAILS = 32 * 1024;     // one piece, from the start
  static constexpr uint32_t DETAILS_MS = 1800000;
  std::map<std::string, uint32_t> detailed_;           // since when
  std::string details_;
  Platform &platform_;
  std::string root_;
  EntityStore entities_;
  std::map<std::string, Installed> packages_;
  std::map<std::string, bool> disabled_;
  uint32_t generation_{0}, started_{0};
  std::string language_{"en"};
  HomeCards home_cards_;
  bool save_home_(std::string &err);
  bool safe_mode_{false}, healthy_{false};
  std::mutex mu_;
  std::vector<std::function<void()>> queue_;
  std::function<void()> wake_;
};

}  // namespace kopplo
