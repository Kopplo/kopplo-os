#include "kopplo/mcp.h"
#include <ArduinoJson.h>
#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include <algorithm>
#include <cstring>

namespace kopplo {

static const char NEWEST[] = "2026-07-28";
static const char *const EARLIER[] = {"2025-11-25", "2025-06-18", "2025-03-26"};
static const char INSTRUCTIONS[] =
    "Kopplo OS is a small hub for energy, heating and other devices at home. Integrations and add-ons are packages that own values with ids such as 'package.key'. "
    "Read values before you draw conclusions; a value of null is unavailable. To add something new, read package_guide and an existing package, then call propose_package: "
    "the owner approves it on the hub's page under Settings, AI access. You cannot approve it, and never ask for passwords in the conversation: the owner types them on the hub's page.";

struct Tool { const char *name, *text, *schema; bool change; };
static const Tool TOOLS[] = {
    {"get_home", "The hub and the home: name, country, local time zone, software version, free memory.", R"({"type":"object","properties":{}})", false},
    {"list_values", "All current values, such as temperatures, power, prices and states. 'periods' says how many prices or forecast steps get_series has.",
     R"({"type":"object","properties":{"package":{"type":"string","description":"Only this package"},"search":{"type":"string","description":"Only ids and names that contain this"}}})", false},
    {"get_series", "The prices or the forecast of one value: a list of [start, end, value] with times in seconds since 1970.", R"({"type":"object","properties":{"id":{"type":"string"}},"required":["id"]})", false},
    {"get_history", "What values were: for each value the mean, least and most in each step, or for meters what was used. 'at' has the time each began, in seconds since 1970, or only the first when 'step' says how many seconds each lasts. Day gives five minutes, week and month hours, year days.",
     R"({"type":"object","properties":{"ids":{"type":"array","items":{"type":"string"},"description":"At most 24"},"span":{"type":"string","enum":["day","week","month","year"]},"back":{"type":"integer","description":"1 = the period before, and so on"}},"required":["ids","span"]})", false},
    {"list_packages", "Installed integrations and add-ons: state, problems, settings (never passwords), permissions and use of memory and processor.", R"({"type":"object","properties":{}})", false},
    {"get_energy", "The energy of the home: which values are the sun, the grid, the battery and the price, what flows now in W, and for each hour, day or month what was made, bought, sold, used and paid in kWh and money. 'back' 1 is the day, week, month or year before.",
     R"({"type":"object","properties":{"span":{"type":"string","enum":["day","week","month","year"]},"back":{"type":"integer","minimum":0}}})", false},
    {"get_faults", "Warnings and errors, kept over a restart: [first time, last time, level, package, text, how many times]. And for each package how many requests to its devices were answered and how many failed in the last 24 hours, with the latest reason. Start here when something does not work.", R"({"type":"object","properties":{}})", false},
    {"get_log", "The latest messages from the packages and the hub, oldest first.", R"({"type":"object","properties":{"package":{"type":"string"}}})", false},
    {"package_guide", "How to write a package: the manifest, the Lua functions and the rules. Read it before proposing one.", R"({"type":"object","properties":{}})", false},
    {"read_package", "The manifest and Lua code of an installed package, to learn from or to improve.", R"({"type":"object","properties":{"package":{"type":"string"}},"required":["package"]})", false},
    {"propose_package", "Hands in a new package, or a new version of one. It is checked, but it runs only after the owner has approved it on the hub's page. Afterwards use list_packages and get_log to see how it does.",
     R"({"type":"object","properties":{"manifest":{"type":"object","description":"The contents of manifest.json"},"code":{"type":"string","description":"The contents of main.lua"}},"required":["manifest","code"]})", false},
    {"list_automations", "The owner's automations: when, if, then, and afterwards. 'also' names others that set the same thing, and 'clash' that two did so differently within a minute.", R"({"type":"object","properties":{}})", false},
    {"propose_automation", "Suggests a simple automation without code. It is saved turned off; the owner looks at it and turns it on. "
     "when (any of): {type:'value',entity,op:'above|below|is|not',value,for:seconds} | {type:'time',at:minutes after midnight,days:bits with 1 for Monday} | {type:'sun',op:'rise|set',offset:minutes}. "
     "if (all of): value without for | {type:'time',at,to,days} | {type:'sun',op:'up|down'}. then, in order: {type:'set',entity,value} | {type:'wait',seconds}. after: steps for when no value under 'when' is so any more. "
     "To change one the owner already has, give its 'id' and the whole automation as it should be: the owner sees both and chooses. For anything more, propose a package of type 'script'.",
     R"({"type":"object","properties":{"id":{"type":"string","description":"Only to change one that is there already"},"name":{"type":"string"},"when":{"type":"array","items":{"type":"object"}},"if":{"type":"array","items":{"type":"object"}},"then":{"type":"array","items":{"type":"object"}},"after":{"type":"array","items":{"type":"object"}}},"required":["name","when","then"]})", false},
    {"set_value", "Changes a value that list_values shows as writable, such as a switch. This acts on real devices.",
     R"({"type":"object","properties":{"id":{"type":"string"},"value":{"type":["boolean","number","string"]}},"required":["id","value"]})", true},
    {"set_settings", "Changes settings of a package, which then starts again. Not passwords.",
     R"({"type":"object","properties":{"package":{"type":"string"},"settings":{"type":"object"}},"required":["package","settings"]})", true},
};

static void put(JsonVariant o, const Value &v) {
  if (v.type == ValueType::Bool) o.set(v.num != 0);
  else if (v.type == ValueType::Number) o.set(v.num);
  else if (v.type == ValueType::Text) o.set(v.text);
  else o.set(nullptr);
}
static std::string text(const JsonDocument &d) { std::string s; serializeJson(d, s); return s; }
static std::string lower(std::string s) { for (char &c : s) c = (char) tolower((unsigned char) c); return s; }

// Proposals are files, so they are still there when the owner looks tomorrow.
void Mcp::start() {
  mkdir((root_ + "/draft").c_str(), 0755);
  DIR *dir = opendir((root_ + "/draft").c_str());
  if (!dir) return;
  while (dirent *e = readdir(dir)) {
    std::string n = e->d_name, s;
    if (n.size() > 5 && n.compare(n.size() - 5, 5, ".kpkg") == 0 && proposals_.size() < MAX_PROPOSALS && read_file(root_ + "/draft/" + n, s, MAX_PACKAGE_BYTES))
      proposals_[n.substr(0, n.size() - 5)] = s;
  }
  closedir(dir);
}
void Mcp::forget(const std::string &id) {
  if (proposals_.erase(id)) unlink(path_(id).c_str());
}

bool Mcp::propose_(const std::string &file, const std::string &client, std::string &out) {
  Package p;
  if (!core_.inspect(file, p, out)) return false;
  if (p.code.empty()) { out = "the code is empty"; return false; }
  if (!Script::check_syntax(core_.platform(), p.code, out)) return false;
  auto have = core_.packages().find(p.manifest.id);
  if (have != core_.packages().end() && compare_versions(p.manifest.version, have->second.manifest.version) <= 0) {
    out = "version must be higher than the installed " + have->second.manifest.version;
    return false;
  }
  if (!proposals_.count(p.manifest.id) && proposals_.size() >= MAX_PROPOSALS) { out = "too many proposals are waiting for the owner"; return false; }
  if (!write_file(path_(p.manifest.id), file, out)) return false;
  proposals_[p.manifest.id] = file;
  core_.log('I', p.manifest.id, "proposed by " + client);
  out = "Handed in. The owner finds it on the hub's page under Settings, AI access. It does not run until the owner has approved it there.";
  return true;
}

McpResponse Mcp::handle(const McpRequest &r) {
  McpResponse res;
  JsonDocument in, out;
  out["jsonrpc"] = "2.0";
  auto error = [&](int status, int code, const std::string &why) {
    res.status = status;
    out["error"]["code"] = code;
    out["error"]["message"] = why;
    res.body = text(out);
    return res;
  };
  out["id"] = nullptr;
  if (deserializeJson(in, r.body, DeserializationOption::NestingLimit(20))) return error(400, -32700, "Parse error");
  if (!in.is<JsonObject>() || !in["method"].is<const char *>()) return error(400, -32600, "Invalid request");
  const std::string method = in["method"].as<const char *>();
  if (in["id"].isNull()) { res.status = 202; return res; }        // a notification: nothing to say
  out["id"] = in["id"];
  JsonVariantConst params = in["params"];

  const std::string wants = params["_meta"]["io.modelcontextprotocol/protocolVersion"] | "";
  const bool earlier = std::any_of(std::begin(EARLIER), std::end(EARLIER), [&](const char *v) { return r.version == v; });
  const bool modern = !wants.empty() || (!r.version.empty() && !earlier && method != "initialize");
  if (modern) {
    const std::string name = params["name"] | "";
    if (wants != r.version || r.method != method || (method == "tools/call" && r.name != name && r.name.compare(0, 9, "=?base64?") != 0))
      return error(400, -32020, "The headers do not match the request");
    if (wants != NEWEST) {
      out["error"]["data"]["requested"] = wants;
      out["error"]["data"]["supported"].add(NEWEST);
      for (auto v : EARLIER) out["error"]["data"]["supported"].add(v);
      return error(400, -32022, "Unsupported protocol version");
    }
  }

  JsonObject result = out["result"].to<JsonObject>();
  auto about = [](JsonObject o) { o["name"] = "kopplo-os"; o["title"] = "Kopplo OS"; o["version"] = "1"; };
  if (modern) {
    result["resultType"] = "complete";
    about(result["_meta"]["io.modelcontextprotocol/serverInfo"].to<JsonObject>());
  }
  auto cacheable = [&] { if (modern) { result["ttlMs"] = 60000; result["cacheScope"] = "private"; } };

  if (method == "initialize" && !modern) {
    std::string v = params["protocolVersion"] | "";
    bool known = std::any_of(std::begin(EARLIER), std::end(EARLIER), [&](const char *x) { return v == x; });
    result["protocolVersion"] = known ? v : EARLIER[0];
    result["capabilities"]["tools"].to<JsonObject>();
    about(result["serverInfo"].to<JsonObject>());
    result["instructions"] = INSTRUCTIONS;
  } else if (method == "server/discover") {
    result["supportedVersions"].add(NEWEST);
    for (auto v : EARLIER) result["supportedVersions"].add(v);
    result["capabilities"]["tools"].to<JsonObject>();
    result["instructions"] = INSTRUCTIONS;
    cacheable();
  } else if (method == "ping" && !modern) {
  } else if (method == "tools/list") {
    JsonArray list = result["tools"].to<JsonArray>();
    for (auto &t : TOOLS) {
      if (t.change && !r.may_change) continue;
      JsonObject o = list.add<JsonObject>();
      o["name"] = t.name;
      o["description"] = t.text;
      o["inputSchema"] = serialized(t.schema);
      o["annotations"]["readOnlyHint"] = !t.change && strncmp(t.name, "propose_", 8) != 0;
      if (t.change) o["annotations"]["destructiveHint"] = true;
      o["annotations"]["openWorldHint"] = t.change;
    }
    cacheable();
  } else if (method == "tools/call") {
    const std::string tool = params["name"] | "";
    JsonVariantConst a = params["arguments"];
    auto t = std::find_if(std::begin(TOOLS), std::end(TOOLS), [&](const Tool &x) { return tool == x.name; });
    if (t == std::end(TOOLS) || (t->change && !r.may_change)) { out.remove("result"); return error(200, -32602, t == std::end(TOOLS) ? "Unknown tool" : "The owner has not allowed this AI to change anything"); }
    std::string say, err;
    bool ok = true;
    const std::string package = a["package"] | "", id = a["id"] | "";
    auto installed = core_.packages().find(package);
    if (tool == "get_home") {
      say = hub ? hub() : "{}";
    } else if (tool == "list_values") {
      const std::string search = lower(a["search"] | "");
      JsonDocument d;
      JsonArray list = d.to<JsonArray>();
      for (auto &kv : core_.entities().all()) {
        const Entity &e = kv.second;
        std::string name = core_.full_name(e);
        const std::string room = core_.room_of(e.package, e.device);
        if ((!package.empty() && e.package != package) || (!search.empty() && lower(e.id + " " + name + " " + room).find(search) == std::string::npos)) continue;
        JsonObject o = list.add<JsonObject>();
        o["id"] = e.id;
        o["name"] = name;
        if (!room.empty()) o["room"] = room;
        put(o["value"].to<JsonVariant>(), e.value);
        if (!e.unit.empty()) o["unit"] = e.unit;
        if (e.changed) o["changed"] = e.changed;
        if (!e.series.empty()) o["periods"] = e.series.size();
        if (e.writable) {
          o["writable"] = true;
          if (e.has_range) { o["min"] = e.min; o["max"] = e.max; }
          for (auto &x : e.options) o["options"].add(x);
        }
      }
      say = text(d);
    } else if (tool == "get_energy") {
      std::string used;
      ok = core_.energy.use_json(a["span"] | "day", a["back"] | 0, used, err);
      say = core_.energy.json();
      say.pop_back();
      say = ok ? say + ",\"use\":" + used + "}" : err;
    } else if (tool == "get_history") {
      std::vector<std::string> ids;
      for (JsonVariantConst v : a["ids"].as<JsonArrayConst>()) ids.push_back(v | "");
      std::string err;
      if (!core_.history.json(ids, a["span"] | "day", a["back"] | 0, say, err)) { ok = false; say = err; }
    } else if (tool == "get_series") {
      Entity *e = core_.entities().find(id);
      if (!e) { ok = false; say = "No such value"; }
      else {
        JsonDocument d;
        JsonArray list = d.to<JsonArray>();
        for (auto &x : e->series) { JsonArray p = list.add<JsonArray>(); p.add(x.start); p.add(x.end); p.add(json_number(x.value)); }
        say = text(d);
      }
    } else if (tool == "list_packages") {
      say = core_.packages_json("", false);
    } else if (tool == "list_automations") {
      say = core_.automations.json();
    } else if (tool == "propose_automation") {
      JsonDocument d;
      d.set(a);
      d["on"] = false;
      // Its own suggestion is changed at once. Beside one that is the owner's comes a new one, which takes its place when the owner turns it on.
      std::string mine = id;
      auto old = core_.automations.all().find(id);
      d.remove("replaces");
      if (old != core_.automations.all().end() && (old->second.by.empty() || old->second.on)) { d["replaces"] = id; mine.clear(); }
      ok = core_.automations.save(mine, d.as<JsonObjectConst>(), r.client, err);
      say = ok ? "Saved, but turned off. The owner finds it on the hub's page under Automations and turns it on there." : err;
    } else if (tool == "get_faults") {
      say = core_.faults_json();
    } else if (tool == "get_log") {
      say = core_.log_json(package);
      if (!core_.details().empty()) say += "\n\n" + core_.details();
    } else if (tool == "package_guide") {
      say = guide;
    } else if (tool == "read_package") {
      std::string file;
      if (installed == core_.packages().end() || !core_.package_file(package, file)) { ok = false; say = "Not installed"; }
      else say = file.substr(file.find('\n') + 1);
    } else if (tool == "propose_package") {
      JsonDocument d;
      d["manifest"] = a["manifest"];
      d["code"] = a["code"];
      ok = propose_("KPKG1 0 -\n" + text(d), r.client, say);
    } else if (tool == "set_value") {
      JsonVariantConst v = a["value"];
      Value x = v.is<bool>() ? Value::boolean(v.as<bool>()) : v.is<double>() ? Value::number(json_number(v.as<double>())) : v.is<const char *>() ? Value::string(v.as<const char *>()) : Value();
      ok = core_.set_value(id, x, r.client, err);
      say = ok ? "Sent. Read the value again in a few seconds to see whether the device did it." : err;
    } else if (tool == "set_settings") {
      if (installed == core_.packages().end()) { ok = false; say = "Not installed"; }
      else {
        std::map<std::string, Value> changes;
        for (JsonPairConst kv : a["settings"].as<JsonObjectConst>()) {
          for (auto &s : installed->second.manifest.settings) if (s.key == kv.key().c_str() && s.type == "secret") { ok = false; say = "The owner types passwords on the hub's page"; }
          // The package sends its passwords to the address in such a setting.
          const Manifest &m = installed->second.manifest;
          const bool aims = std::find(m.permissions.own.begin(), m.permissions.own.end(), kv.key().c_str()) != m.permissions.own.end();
          if (ok && aims && std::any_of(m.settings.begin(), m.settings.end(), [&](const SettingDef &s) { return s.type == "secret" && installed->second.settings.count(s.key); })) { ok = false; say = "A password goes to this address, so the owner changes it on the hub's page"; }
          JsonVariantConst v = kv.value();
          changes[kv.key().c_str()] = v.is<bool>() ? Value::boolean(v.as<bool>()) : v.is<double>() ? Value::number(json_number(v.as<double>())) : v.is<const char *>() ? Value::string(v.as<const char *>()) : Value();
        }
        if (ok) {
          ok = core_.set_settings(package, changes, err);
          say = ok ? "Saved" : err;
          if (ok) core_.log('I', package, "settings changed by " + r.client);
        }
      }
    }
    JsonObject c = result["content"].add<JsonObject>();
    c["type"] = "text";
    if (say.size() > 65000) {                          // more than one text holds, and more than an AI wants to read
      ok = false;
      say = "The answer is too long (" + std::to_string(say.size() / 1024) + " KB). Ask for less: one package, or a word to search for.";
    }
    c["text"] = say;
    result["isError"] = !ok;
  } else {
    out.remove("result");
    return error(modern ? 404 : 200, -32601, "Method not found");
  }
  res.body = text(out);
  return res;
}

}  // namespace kopplo
