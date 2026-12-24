// A package is an integration (talks to a device or service) or an add-on (uses other packages'
// values). It is one file, <id>.kpkg:
//
//   KPKG1 <key id> <signature, hex or "-">\n
//   {"manifest": {...}, "code": "...Lua...", "translations": {"sv": {"English text": "Svensk text"}}}
//
// The signature covers every byte after the first line. Because a package is a single file there
// is nothing to unpack, and installing, updating and rolling back are plain renames.
#pragma once
#include <cstdint>
#include <map>
#include <string>
#include <vector>
#include <ArduinoJson.h>
#include "kopplo/entity.h"
#include "kopplo/platform.h"

namespace kopplo {

static constexpr int CORE_API = 7;                     // raised when packages need something new
static constexpr size_t MAX_PACKAGE_BYTES = 128 * 1024;

struct SettingDef {
  std::string key, label, type{"text"};                // text, secret, number, bool, select, entity
  bool required{false}, has_range{false};
  double min{0}, max{0};
  std::vector<std::string> options;
  Value fallback;
  std::string suggest;                                 // what the page fills in: latitude, longitude or country
  std::string entity_class;                            // entity: only values of this kind are offered, or of this type, such as "switch"
  bool fits(const Entity &e) const { return entity_class.empty() || e.device_class == entity_class || e.type == entity_class; }
};

struct Permissions {
  std::vector<std::string> hosts;                      // exact names, e.g. "api.open-meteo.com"
  std::vector<std::string> own;                        // settings whose address the owner writes, e.g. the link to a calendar
  bool lan{false};                                     // may talk to addresses on the home network
  bool bluetooth{false};                               // may listen to Bluetooth sensors nearby
  std::vector<std::string> read, control;              // other packages' entities: "nibe.*", "*", "x.y"
};

struct Manifest {
  std::string id, type{"integration"}, name, version, description, license, source;
  int api{1};
  size_t memory_kb{128};
  Permissions permissions;
  std::vector<SettingDef> settings;
};

// Texts are written in English in the manifest and the code, and the English text is also the key
// for its translations. A missing translation therefore shows English, never a code word.
using Words = std::map<std::string, std::string>;

struct Package {
  Manifest manifest;
  std::string code;
  Words words;                                         // for the language that was asked for
  bool is_signed{false};                               // by Kopplo, or shipped inside the firmware
};

bool parse_package(const std::string &file, Platform &platform, Package &out, std::string &err, const std::string &language = "en");
bool valid_id(const std::string &id);
// The same package added again is "sonos-2" to "sonos-9": the same file, with its own settings and values.
std::string base_of(const std::string &id);
bool valid_language(const std::string &code);          // "sv", "pt-BR"
bool valid_key(const std::string &key);                // like an id, but one letter is enough
// ArduinoJson keeps short numbers as 32-bit floats: turn 3.4000001 back into 3.4
double json_number(double d);
// -1, 0, 1 for "1.10.0" against "1.9.3"
bool from_hex(const std::string &s, std::string &out);
int compare_versions(const std::string &a, const std::string &b);
// "*", "nibe.*" or an exact id
bool matches(const std::vector<std::string> &patterns, const std::string &id);
// The host in "https://host:port/...", or "".
std::string host_of(const std::string &url);

// What `now` allows and `before` did not: "host:x.com", "own:setting", "lan", "read:x.*", "control:x.y"
std::vector<std::string> more_than(const Permissions &now, const Permissions &before);
void read_permissions(JsonVariantConst p, Permissions &out);
// Is this package allowed to open this address?
bool url_allowed(const std::string &url, const Permissions &p, std::string &err);
bool check_setting(const SettingDef &d, const Value &v, std::string &err);

}  // namespace kopplo
