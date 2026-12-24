// What the owner does on panels: adding and setting up packages, the home, Wi-Fi, access and care.
// The same steps, names and questions as on the web page.
#include <cstring>
#include "parts.h"

namespace kopplo {

static std::string json(const JsonDocument &d) { std::string s; serializeJson(d, s); return s; }
static std::string size_text(double bytes) {
  char b[24];
  if (bytes >= 1e9) snprintf(b, sizeof(b), "%.1f GB", bytes / 1e9);
  else if (bytes >= 1048576) snprintf(b, sizeof(b), "%.1f MB", bytes / 1048576);
  else snprintf(b, sizeof(b), "%.0f KB", bytes / 1024);
  return b;
}
static std::string language_name(const std::string &code) {
  static const char *const names[][2] = {{"en", "English"}, {"sv", "Svenska"}, {"no", "Norsk"}, {"nb", "Norsk"}, {"da", "Dansk"}, {"fi", "Suomi"}, {"de", "Deutsch"}, {"fr", "Français"}, {"es", "Español"}, {"pt", "Português"}, {"it", "Italiano"}, {"nl", "Nederlands"}, {"pl", "Polski"}, {"cs", "Čeština"}, {"et", "Eesti"}, {"lv", "Latviešu"}, {"lt", "Lietuvių"}, {"tr", "Türkçe"}, {"uk", "Українська"}, {"el", "Ελληνικά"}};
  for (auto &n : names) if (code == n[0]) return n[1];
  return code;
}
static std::string percent(double n) {
  char b[16];
  snprintf(b, sizeof(b), n < 10 ? "%.1f %%" : "%.0f %%", n);
  return n > 0 && n < .1 ? "<0.1 %" : b;
}

// ---------------------------------------------------------------- adding, updating and removing
std::string Screen::category_(const std::string &c) const {
  const std::pair<const char *, std::string> all[] = {{"heating", tc_("Heating")}, {"ventilation", tc_("Ventilation")}, {"climate", tc_("Indoor climate")}, {"solar_battery", tc_("Solar and battery")}, {"charging", tc_("Car charging")}, {"car", tc_("Cars")},
    {"energy_price", tc_("Electricity prices")}, {"meter", tc_("Meters")}, {"energy", tc_("Energy")}, {"weather", tc_("Weather")}, {"light", tc_("Lights")}, {"home", tc_("Smart home")},
    {"appliance", tc_("Appliances")}, {"water", tc_("Water")}, {"garden", tc_("Garden and pool")}, {"security", tc_("Locks and alarms")}, {"media", tc_("Music and TV")}, {"network", tc_("Network and computers")},
    {"calendar", tc_("Calendar and waste")}, {"travel", tc_("Travel and traffic")}, {"notification", tc_("Notifications")}, {"helper", tc_("Helpers")}, {"other", tc_("Other")}};
  for (auto &x : all) if (c == x.first) return x.second;
  return "";
}
// First the kinds, as on the web page, with a way to search in everything.
void Screen::add_(const std::string &type, const std::string &kind) {
  ask_core_([this, type, kind]() -> std::function<void()> {
    Pick q;
    std::vector<std::pair<std::string, std::string>> rows;
    std::map<std::string, size_t> kinds;
    for (auto &kv : core_.catalog.all()) {
      const Catalog::Entry &e = kv.second;
      if (e.type != type || core_.packages().count(kv.first)) continue;
      bool here = e.countries.empty() || api_.country().empty() || std::find(e.countries.begin(), e.countries.end(), api_.country()) != e.countries.end();
      if (here) kinds[e.category]++;
      if (kind != "*" && !kind.empty() && kind != e.category) continue;
      std::string words = kv.first;
      for (const std::string &c : e.countries) words += " " + country_name(c);
      std::string group = category_(e.category);
      rows.push_back({group + "\t" + e.name, row_text(kv.first, group, e.name, e.description, words, !here)});
    }
    const bool first = kind.empty() && rows.size() > 12;
    if (first) {
      q.rows = row_text("*", "", tc_("Search everything"), std::to_string(rows.size()), "");
      rows.clear();
      for (auto &k : kinds) rows.push_back({category_(k.first), row_text(k.first, "", category_(k.first), std::to_string(k.second), "")});
    }
    std::sort(rows.begin(), rows.end());
    for (auto &r : rows) q.rows += r.second;
    q.title = type == "addon" ? tc_("Add add-on") : kind.empty() || kind == "*" ? tc_("Add integration") : category_(kind);
    q.none = tc_("Nothing more to install.");
    q.sign = first ? "›" : "+";
    q.stay = true;
    q.search = !first;
    q.done = [this, type, first](const std::vector<std::string> &ids) { if (first) add_(type, ids[0]); else about_(ids[0]); };
    return [this, q] { pick_(q); };
  });
}
// What it does, in the words of its README, before it is added.
void Screen::about_(const std::string &id) {
  Panel &p = panel_(t_("One moment"), false, "Cancel");
  wait_(p, t_("Getting it"));
  uint32_t n = p.number;
  core_.post([this, id, n] {
    auto &all = core_.catalog.all();
    auto e = all.find(id);
    const std::string name = e == all.end() ? id : e->second.name, what = e == all.end() ? "" : e->second.description;
    core_.catalog.about(id, [this, id, n, name, what](std::string text) {
      if (text.empty()) { later_(n, [this, id] { install_(id); }); return; }
      later_(n, [this, id, name, what, text] {
        Panel &p = panel_(name, true, "Close");
        words_(p.body, what);
        // Of the marks only the headings are kept, as another colour.
        size_t at = 0;
        std::string block;
        auto put = [&](bool head) { if (!block.empty()) words_(p.body, block, head ? MAIN : TEXT, small_); block.clear(); };
        while (at < text.size()) {
          size_t end = std::min(text.find('\n', at), text.size());
          std::string line = text.substr(at, end - at), out;
          at = end + 1;
          const bool head = line.rfind("## ", 0) == 0;
          if (head) line.erase(0, 3);
          if (line.rfind("- ", 0) == 0) line = "•  " + line.substr(2);
          for (size_t i = 0; i < line.size(); i++) {
            if (line[i] == '*' || line[i] == '`' || line[i] == '[') continue;
            if (line[i] == ']' && i + 1 < line.size() && line[i + 1] == '(') { i = std::min(line.find(')', i), line.size()); continue; }
            out += line[i];
          }
          out.erase(out.find_last_not_of(' ') + 1);
          if (head || out.empty()) put(false);
          if (!out.empty()) block += (block.empty() ? "" : "\n") + out;
          if (head) put(true);
        }
        put(false);
        main_(p, t_("Add"), [this, id] { install_(id); });
      });
    });
  });
}
void Screen::install_(const std::string &id) {
  Panel &p = panel_(t_("One moment"), false, "Cancel");
  wait_(p, t_("Getting it"));
  uint32_t n = p.number;
  core_.post([this, id, n] {
    core_.catalog.file(id, [this, id, n](std::string file, std::string err) {
      if (!err.empty()) { later_(n, [this, err] { tell_(t_("That did not work"), t_(err.c_str()), true); }); return; }
      auto a = std::make_shared<ApiResponse>(api_on_the_core_("POST", "/api/packages/inspect", file));
      auto whole = std::make_shared<std::string>(std::move(file));
      later_(n, [this, a, whole, id] {
        JsonDocument d;
        deserializeJson(d, a->body);
        if (a->status != 200) { tell_(t_("That did not work"), t_(d["error"] | ""), true); return; }
        std::string s = std::string(d["description"] | "") + "\n\n" + t_("It will be able to:") + "\n", can;
        auto line = [&can](const std::string &x) { can += "•  " + x + "\n"; };
        for (JsonVariantConst x : d["hosts"].as<JsonArrayConst>()) line(fill(t_("Contact {0}"), x | ""));
        if (d["own"].size()) line(t_("Contact the address you write yourself"));
        if (d["lan"]) line(t_("Talk to devices on your home network"));
        if (d["bluetooth"]) line(t_("Listen to Bluetooth sensors nearby"));
        for (JsonVariantConst x : d["read"].as<JsonArrayConst>()) line(x == "*" ? t_("Read all values on the hub") : fill(t_("Read {0}"), x | ""));
        for (JsonVariantConst x : d["control"].as<JsonArrayConst>()) line(x == "*" ? t_("Control everything on the hub") : fill(t_("Control {0}"), x | ""));
        if (can.empty()) line(t_("Nothing outside its own values"));
        s += can + "\n" + fill(t_("Uses at most {0} KB of memory."), std::to_string(d["memory_kb"] | 0));
        const char *installed = d["installed"];
        if (installed) s += "\n" + fill(t_("Replaces version {0}. Its settings and passwords stay."), installed);
        bool known = d["signed"];
        Panel &p = confirm_(fill(t_("Install {0} {1}?"), {d["name"] | "", d["version"] | ""}), s, installed ? t_("Update") : t_("Install"), false, [this, whole, id, known] {
          send_("POST", known ? "/api/packages" : "/api/packages?own=1", *whole, [this, id] { leave_all_(); package_settings_(id, true); });
        }, true);
        if (!known) words_(p.body, t_("This package is not signed by Kopplo. Only install it if you trust where it came from."), WARN);
      });
    });
  });
}
void Screen::update_(const std::vector<ScreenUpdate> &list) {
  std::string ids, more;
  for (const ScreenUpdate &u : list) {
    ids += (ids.empty() ? "\"" : ",\"") + u.id + "\"";
    if (!u.more.empty()) more += (more.empty() ? "" : "\n") + u.name + "\n";
    for (const std::string &x : u.more) {
      size_t at = x.find(':');
      std::string kind = x.substr(0, at), what = at == std::string::npos ? "" : x.substr(at + 1);
      more += "•  " + (kind == "lan" ? t_("Talk to devices on your home network") : kind == "bluetooth" ? t_("Listen to Bluetooth sensors nearby") : kind == "host" ? fill(t_("Contact {0}"), what) : kind == "own" ? t_("Contact the address you write yourself")
            : kind == "read" ? (what == "*" ? t_("Read all values on the hub") : fill(t_("Read {0}"), what)) : what == "*" ? t_("Control everything on the hub") : fill(t_("Control {0}"), what)) + "\n";
    }
  }
  if (more.empty()) return act_("POST", "/api/updates", "{\"install\":[" + ids + "]}");
  confirm_(t_("Allow more than before?"), more, t_("Update"), false, [this, ids] { send_("POST", "/api/updates", "{\"install\":[" + ids + "],\"agreed\":true}", [this] { leave_all_(); }); });
}
void Screen::remove_(const std::string &id, const std::string &name) {
  owner_([this, id, name] {
    confirm_(fill(t_("Remove {0}?"), name), t_("Its values, settings and passwords are deleted from the hub."), t_("Remove"), true, [this, id] { send_("DELETE", "/api/packages/" + id, "", [this] { leave_all_(); }); });
  });
}

// ---------------------------------------------------------------- settings of a package
// Every value on the hub that fits, for pick_(). On the core's thread.
std::string Screen::value_rows_(const std::function<bool(const Entity &)> &fits) {
  std::string rows;
  for (auto &kv : core_.packages()) {
    std::vector<const Entity *> mine;
    for (auto it = core_.entities().all().lower_bound(kv.first + "."); it != core_.entities().all().end() && it->second.package == kv.first; ++it) if (fits(it->second)) mine.push_back(&it->second);
    std::sort(mine.begin(), mine.end(), [](const Entity *a, const Entity *b) { return a->order < b->order; });
    for (const Entity *e : mine) rows += row_text(e->id, kv.second.manifest.name, core_.full_name(*e), value_(*e).text, "");
  }
  return rows;
}
static std::vector<std::string> split(const std::string &list) {      // "a, b"
  std::vector<std::string> out;
  for (size_t at = 0; at < list.size();) {
    const size_t end = std::min(list.find(',', at), list.size());
    std::string x = list.substr(at, end - at);
    x.erase(0, x.find_first_not_of(' '));
    x.erase(x.find_last_not_of(' ') + 1);
    if (!x.empty()) out.push_back(x);
    at = end + 1;
  }
  return out;
}
static std::string name_in(const std::string &rows, const std::string &id) {
  size_t a = ("\n" + rows).find("\n" + id + "\t");
  if (id.empty() || a == std::string::npos) return id;
  size_t g = rows.find('\t', a) + 1, n = rows.find('\t', g) + 1;
  return (n - 1 > g ? rows.substr(g, n - 1 - g) + ": " : "") + rows.substr(n, rows.find('\t', n) - n);
}
// `first`: straight after installing. Then it asks only when the hub cannot fill in everything itself.
void Screen::package_settings_(const std::string &id, bool first) {
  ask_core_([this, id, first]() -> std::function<void()> {
    auto a = std::make_shared<ApiResponse>(api_on_the_core_("GET", "/api/packages/" + id, ""));
    auto d = std::make_shared<JsonDocument>();
    if (a->status != 200 || deserializeJson(*d, a->body)) return nullptr;
    auto rows = std::make_shared<std::map<std::string, std::string>>();
    bool asks = false, secret = false;
    JsonDocument known;
    for (JsonObjectConst s : (*d)["settings"].as<JsonArrayConst>()) {
      std::string type = s["type"] | "", kind = s["class"] | "";
      if (type == "entity") (*rows)[s["key"] | ""] = value_rows_([&](const Entity &e) { return kind.empty() || e.device_class == kind || e.type == kind; });
      if (!s["suggested"].isNull()) known[s["key"].as<std::string>()] = s["suggested"];
      bool filled = !s["value"].isNull() || !s["suggested"].isNull() || (s["set"] | false);
      asks |= (s["required"] | false) && !filled;
      secret |= s["set"] | false;
    }
    if (first) {
      if ((*d)["state"] != "needs_setup") return nullptr;
      if (!asks) { api_on_the_core_("PUT", "/api/packages/" + id + "/settings", json(known)); return nullptr; }
    }
    // A saved password must not end up somewhere else because somebody walked past and typed another address.
    return [this, id, d, rows, ask = secret && !first] { if (ask) owner_([this, id, d, rows] { settings_form_(id, d, rows); }); else settings_form_(id, d, rows); };
  });
}
void Screen::settings_form_(const std::string &id, std::shared_ptr<JsonDocument> d, std::shared_ptr<std::map<std::string, std::string>> rows) {
  struct Field { std::string key, type, value; bool required, set; lv_obj_t *o; };
  auto fields = std::make_shared<std::vector<Field>>();
  Panel &p = panel_((*d)["name"] | "", false, "Cancel");
  lv_obj_t *empty = nullptr;
  for (JsonObjectConst s : (*d)["settings"].as<JsonArrayConst>()) {
    Field f{s["key"] | "", s["type"] | "", "", s["required"] | false, s["set"] | false, nullptr};
    std::string label = s["label"] | "";
    JsonVariantConst now = s["value"].isNull() ? s["suggested"] : s["value"];
    if (!now.isNull()) f.value = now.is<const char *>() ? now.as<std::string>() : now.is<bool>() ? (now.as<bool>() ? "1" : "") : plain_number(now.as<double>());
    size_t i = fields->size();
    if (f.type == "bool") f.o = tick_(p.body, label, !f.value.empty());
    else if (f.type == "select" || f.type == "entity") {
      bool entity = f.type == "entity";
      std::string list;
      if (entity) list = (*rows)[f.key]; else for (JsonVariantConst o : s["options"].as<JsonArrayConst>()) list += row_text(o | "", "", o | "", "");
      choice_(p.body, label, f.value.empty() ? t_("Choose") : entity ? name_in(list, f.value) : f.value, [this, fields, i, label, list, entity](lv_obj_t *l) {
        Pick q;
        q.title = label;
        q.rows = list;
        q.none = t_("Nothing to choose yet. Add an integration first.");
        if (!(*fields)[i].value.empty()) q.chosen = {(*fields)[i].value};
        q.done = [fields, i, l, list, entity](const std::vector<std::string> &ids) { (*fields)[i].value = ids[0]; show_(l, (entity ? name_in(list, ids[0]) : ids[0]) + "  ▼"); };
        pick_(q);
      });
    } else if (!s["offers"].isNull()) {                // what the package has found, to be ticked
      f.type = "offers";
      std::string list;
      for (JsonObjectConst o : s["offers"].as<JsonArrayConst>()) list += row_text(o["id"] | "", "", o["label"] | "", "");
      auto chosen = [this, list](const std::vector<std::string> &ids) { return (ids.empty() ? t_("Choose") : ids.size() == 1 ? name_in(list, ids[0]) : std::to_string(ids.size()) + " ✓") + "  ▼"; };
      std::string shown = chosen(split(f.value));
      choice_(p.body, label, shown.substr(0, shown.size() - strlen("  ▼")), [this, fields, i, label, list, chosen](lv_obj_t *l) {
        Pick q;
        q.title = label;
        q.rows = list;
        q.none = t_("Nothing found.");
        q.button = t_("Save");
        q.most = 40;
        q.chosen = split((*fields)[i].value);
        q.done = [fields, i, l, chosen, this](const std::vector<std::string> &ids) {
          leave_();
          std::string all;
          for (auto &x : ids) all += (all.empty() ? "" : ", ") + x;
          (*fields)[i].value = all;
          show_(l, chosen(ids));
        };
        pick_(q);
      });
    } else {
      bool secret = f.type == "secret";
      f.o = field_(p, label, secret ? "" : f.value, secret ? Typing::Secret : f.type == "number" ? Typing::Number : Typing::Text, secret && f.set ? t_("Saved. Leave empty to keep it.") : "");
      if (!empty && f.required && f.value.empty() && !f.set) empty = f.o;
    }
    fields->push_back(std::move(f));
  }
  main_(p, t_("Save"), [this, id, fields] {
    JsonDocument v;
    for (const Field &f : *fields) {
      std::string s = f.type == "offers" || f.type == "select" || f.type == "entity" || f.type == "bool" ? f.value : lv_textarea_get_text(f.o);
      if (f.type == "bool") { v[f.key] = lv_obj_has_state(f.o, LV_STATE_CHECKED); continue; }
      if (f.type == "secret" && s.empty() && (f.set || !f.required)) continue;
      if (s.empty() && f.required) { wrong_(t_("Something is still missing.")); return; }
      if (s.empty()) v[f.key] = nullptr; else if (f.type == "number") v[f.key] = atof(s.c_str()); else v[f.key] = s;
    }
    busy_(true);
    send_("PUT", "/api/packages/" + id + "/settings", json(v), [this] { leave_all_(); });
  });
  if (empty) type_in_(empty);
}

// ---------------------------------------------------------------- the home
void Screen::home_form_() {
  call_("GET", "/api/hub", "", [this](int, JsonDocument &d) {
    struct State { std::string place, country, language; double la{0}, lo{0}; bool moved{false}; lv_obj_t *town{nullptr}, *land{nullptr}; };
    auto s = std::make_shared<State>();
    s->place = d["place"] | ""; s->country = d["country"] | ""; s->language = d["language"] | "en";
    Panel &p = panel_(t_("Your home"), false, "Cancel");
    lv_obj_t *name = field_(p, t_("Name of your home"), d["name"] | "", Typing::Text);
    s->town = choice_(p.body, t_("Town"), s->place.empty() ? t_("Search for your town") : s->place, [this, s](lv_obj_t *) {
      town_([this, s](const std::string &place, const std::string &country, double la, double lo) {
        s->place = place; s->la = la; s->lo = lo; s->moved = true;
        show_(s->town, place + "  ▼");
        if (!country.empty()) { s->country = country; show_(s->land, country_name(country) + "  ▼"); }
      });
    });
    words_(p.body, t_("For weather and sunrise. Rounded to about a kilometre and kept on the hub. The search is made by Open-Meteo."), DIM, small_);
    s->land = choice_(p.body, t_("Country"), s->country.empty() ? t_("Choose") : country_name(s->country), [this, s](lv_obj_t *l) {
      Pick q;
      q.title = t_("Country");
      q.rows = country_rows([](const std::string &code, const std::string &name) { return row_text(code, "", name, "", code); });
      q.chosen = {s->country};
      q.done = [s, l](const std::vector<std::string> &ids) { s->country = ids[0]; show_(l, country_name(ids[0]) + "  ▼"); };
      pick_(q);
    });
    auto codes = std::make_shared<JsonDocument>();     // only which languages there are
    JsonDocument little;
    little["*"]["Home"] = true;
    deserializeJson(*codes, languages, DeserializationOption::Filter(little));
    if (codes->as<JsonObjectConst>().size()) choice_(p.body, t_("Language"), language_name(s->language), [this, s, codes](lv_obj_t *l) {
      Pick q;
      q.title = t_("Language");
      q.rows = row_text("en", "", language_name("en"), "");
      for (JsonPairConst kv : codes->as<JsonObjectConst>()) q.rows += row_text(kv.key().c_str(), "", language_name(kv.key().c_str()), "");
      q.chosen = {s->language};
      q.done = [s, l](const std::vector<std::string> &ids) { s->language = ids[0]; show_(l, language_name(ids[0]) + "  ▼"); };
      pick_(q);
    });
    main_(p, t_("Save"), [this, s, name] {
      JsonDocument d;
      d["name"] = lv_textarea_get_text(name);
      if (!s->country.empty()) d["country"] = s->country;
      d["language"] = s->language;
      if (s->moved) { d["place"] = s->place; d["latitude"] = s->la; d["longitude"] = s->lo; }
      busy_(true);
      send_("PUT", "/api/hub", json(d), [this] { leave_all_(); });
    });
  });
}
void Screen::town_(std::function<void(const std::string &, const std::string &, double, double)> done) {
  Panel &p = panel_(t_("Town"), false, "Cancel");
  lv_obj_t *f = field_(p, "", "", Typing::Text, t_("Search for your town")), *hits = box_(p.body, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_style_pad_gap(hits, 10, 0);
  auto last = std::make_shared<std::string>(), shown = std::make_shared<std::string>();
  uint32_t n = p.number;
  p.pace = 500;
  p.again = [this, f, hits, last, shown, n, done] {
    std::string q = lv_textarea_get_text(f);
    if (q != *last) { *last = q; return; }             // still typing
    if (q == *shown || q.size() < 2) return;
    *shown = q;
    std::string url = "https://geocoding-api.open-meteo.com/v1/search?count=6&name=";
    for (unsigned char c : q) { char b[4]; if (isalnum(c)) url += (char) c; else { snprintf(b, sizeof(b), "%%%02X", c); url += b; } }
    core_.post([this, url, q, hits, shown, n, done] {
      HttpRequest r;
      r.url = url + "&language=" + core_.language().substr(0, 2);
      core_.platform().http(std::move(r), [this, q, hits, shown, n, done](HttpResponse a) {
        auto body = std::make_shared<std::string>(a.status == 200 ? std::move(a.body) : "");
        later_(n, [this, q, hits, shown, n, done, body] {
          if (q != *shown) return;                     // an older question
          lv_obj_clean(hits);
          JsonDocument d;
          if (deserializeJson(d, *body)) { words_(hits, t_("The search needs internet access. You can do this later in Settings."), DIM); return; }
          for (JsonObjectConst x : d["results"].as<JsonArrayConst>()) {
            std::string name = x["name"] | "", part = x["admin1"] | "", country = x["country"] | "", code = x["country_code"] | "";
            double la = x["latitude"] | 0.0, lo = x["longitude"] | 0.0;
            item_(hits, name, part + (part.empty() || country.empty() ? "" : ", ") + country, "", [this, n, done, name, code, la, lo] { leave_(n); done(name, code, la, lo); });
          }
          if (!lv_obj_get_child_count(hits)) words_(hits, t_("Nothing found."), DIM);
        });
      });
    });
  };
  type_in_(f);
}

// ---------------------------------------------------------------- Wi-Fi
void Screen::wifi_() {
  if (!data_->setup) { owner_([this] { wifi_list_(); }); return; }
  wifi_list_();
}
void Screen::wifi_list_() {
  Panel &p = panel_(data_->setup ? t_("Connect to your Wi-Fi") : t_("Change Wi-Fi"), false, "Cancel");
  words_(p.body, t_("Choose the Wi-Fi the hub will use. It uses 2.4 GHz, like most smart home devices."), DIM);
  lv_obj_t *list = box_(p.body, LV_FLEX_FLOW_COLUMN);
  lv_obj_set_style_pad_gap(list, 10, 0);
  words_(list, t_("Looking for Wi-Fi networks"), DIM);
  button_(p.body, t_("Type the name"), [this] { wifi_join_("", true, ""); });
  auto seen = std::make_shared<std::string>();
  p.pace = 1500;
  p.again = [this, list, seen] {
    call_("GET", "/api/wifi", "", [this, list, seen](int, JsonDocument &d) {
      std::string now;
      for (JsonObjectConst n : d["networks"].as<JsonArrayConst>()) now += (n["ssid"] | std::string()) + "\n";
      if (now.empty() || now == *seen) return;
      *seen = now;
      lv_obj_clean(list);
      for (JsonObjectConst n : d["networks"].as<JsonArrayConst>()) {
        std::string ssid = n["ssid"] | "";
        bool secure = n["secure"] | true;
        int s = n["signal"] | -90;
        item_(list, ssid, (s >= -60 ? t_("Strong signal") : s >= -75 ? t_("Good signal") : t_("Weak signal")) + (secure ? "" : ", " + t_("open")), "›", [this, ssid, secure] { wifi_join_(ssid, secure, ""); });
      }
    });
  };
}
void Screen::wifi_join_(const std::string &ssid, bool secure, const std::string &error) {
  Panel &p = panel_(ssid.empty() ? t_("Wi-Fi") : ssid, false, "Cancel");
  lv_obj_t *name = ssid.empty() ? field_(p, t_("Wi-Fi name"), "", Typing::Text) : nullptr, *pw = secure ? field_(p, t_("Wi-Fi password"), "", Typing::Secret) : nullptr;
  if (!error.empty()) wrong_(error);
  main_(p, t_("Connect"), [this, ssid, name, pw, secure] {
    JsonDocument d;
    std::string to = name ? lv_textarea_get_text(name) : ssid;
    d["ssid"] = to;
    d["password"] = pw ? lv_textarea_get_text(pw) : "";
    busy_(true);
    send_("POST", "/api/wifi", json(d), [this, to, secure] {
      Panel &p = panel_(fill(t_("Connecting to \"{0}\""), to), true, nullptr);
      wait_(p, t_("This takes up to half a minute."));
      if (!data_->setup) words_(p.body, t_("If it does not work, the hub goes back to the Wi-Fi it has now."), DIM);
      p.pace = 2000;
      p.at = lv_tick_get();
      auto rounds = std::make_shared<int>(0);
      p.again = [this, to, secure, rounds] {
        call_("GET", "/api/hub", "", [this, to, secure, rounds](int, JsonDocument &d) {
          std::string now = d["wifi"] | "";
          std::string bad = now == "wrong_password" ? t_("The Wi-Fi password is not right.") : now == "not_found" ? t_("The hub cannot find this Wi-Fi. It needs one on 2.4 GHz.") : now == "failed" || ++*rounds > 30 ? t_("The Wi-Fi did not let the hub in. Try again.") : "";
          if (now == "connected" && d["ssid"] == to) { leave_all_(); if (!data_->setup) tell_(t_("The hub is connected"), t_("Its address is now:") + " http://" + (d["address"] | "")); return; }
          if (bad.empty()) return;
          leave_();
          wifi_join_(to, secure, bad);
        });
      };
    });
  });
  if (name || pw) type_in_(name ? name : pw);
}

// ---------------------------------------------------------------- resources and the log
void Screen::resources_() {
  Panel &p = panel_(t_("Resources"), false, "Close");
  lv_obj_t *box = box_(p.body, LV_FLEX_FLOW_COLUMN);
  p.pace = 2000;
  // Only the numbers change after the first time, unless there is another package.
  auto labels = std::make_shared<std::map<std::string, lv_obj_t *>>();
  p.again = [this, box, labels] {
    call_("GET", "/api/resources", "", [this, box, labels](int, JsonDocument &d) {
      double cores = std::max<size_t>(1, d["processor"].size()), total = d["memory_total"] | 1.0, cpu = 0, used = (total - (d["free_memory"] | 0.0)) / total * 100, all_cpu = 0, all_memory = 0;
      for (JsonVariantConst v : d["processor"].as<JsonArrayConst>()) cpu += v.as<double>() / cores;
      struct Line { std::string name, note; double cpu, memory; bool bad; };
      std::vector<Line> lines;
      for (JsonObjectConst x : d["packages"].as<JsonArrayConst>()) {
        lines.push_back({x["name"] | "", fill(t_("{0}, most {1} of {2}. {3} requests. Longest run {4} ms."), {size_text(x["memory"] | 0.0), size_text(x["memory_peak"] | 0.0), size_text(x["memory_limit"] | 0.0), std::to_string(x["requests"] | 0), std::to_string(x["longest_ms"] | 0)}),
                         (x["cpu"] | 0.0) / cores, (x["memory"] | 0.0) / total * 100, false});
        all_cpu += lines.back().cpu;
        all_memory += lines.back().memory;
      }
      std::sort(lines.begin(), lines.end(), [](const Line &a, const Line &b) { return a.memory > b.memory; });
      lines.insert(lines.begin(), {t_("The hub itself"), t_("Wi-Fi, this page and everything around the packages"), std::max(0.0, cpu - all_cpu), std::max(0.0, used - all_memory), false});
      lines.push_back({t_("In total"), "", cpu, used, false});
      if (labels->size() != 3 * lines.size()) {
        lv_obj_clean(box);
        labels->clear();
        auto three = [&](lv_obj_t *r, const std::string &key, const std::string &b, const std::string &c, uint32_t color) {
          for (auto &x : {std::make_pair("c", b), std::make_pair("m", c)}) {
            lv_obj_t *l = text_(r, x.second, normal_, color);
            lv_obj_set_width(l, 150);
            lv_obj_set_style_text_align(l, LV_TEXT_ALIGN_RIGHT, 0);
            if (!key.empty()) (*labels)[key + x.first] = l;
          }
        };
        lv_obj_t *r = box_(box, LV_FLEX_FLOW_ROW);
        lv_obj_set_flex_grow(text_(r, t_("Used by"), small_, DIM), 1);
        three(r, "", t_("Processor"), t_("Memory"), DIM);
        for (const Line &x : lines) {
          r = box_(box, LV_FLEX_FLOW_ROW);
          card_look(r);
          lv_obj_t *w = box_(r, LV_FLEX_FLOW_COLUMN);
          lv_obj_set_width(w, 1);
          lv_obj_set_flex_grow(w, 1);
          lv_obj_set_style_pad_gap(w, 4, 0);
          words_(w, x.name, TEXT);
          (*labels)[x.name + "n"] = words_(w, x.note, DIM, small_);
          if (x.note.empty()) lv_obj_add_flag((*labels)[x.name + "n"], LV_OBJ_FLAG_HIDDEN);
          three(r, x.name, percent(x.cpu), percent(x.memory), TEXT);
        }
        return;
      }
      for (const Line &x : lines) {
        if (!labels->count(x.name + "n")) { labels->clear(); return; }        // another one instead: all afresh the next time
        show_((*labels)[x.name + "n"], x.note);
        show_((*labels)[x.name + "c"], percent(x.cpu));
        show_((*labels)[x.name + "m"], percent(x.memory));
      }
    });
  };
}
void Screen::log_() {
  call_("GET", "/api/faults", "", [this](int, JsonDocument &d) {
    Panel &p = panel_(t_("Log"), false, "Close");
    JsonArrayConst all = d["faults"].as<JsonArrayConst>();
    words_(p.body, t_("Faults and warnings"), TEXT, title_);
    if (!all.size()) words_(p.body, t_("None. They are kept here, also over a restart."), DIM);
    int n = 0;
    for (size_t i = all.size(); i-- > 0 && n < 40; n++) {
      std::string level = all[i][2] | "";
      int64_t t = all[i][1] | (int64_t) 0;
      const uint32_t times = all[i][5] | 1u;
      lv_obj_t *b = box_(p.body, LV_FLEX_FLOW_COLUMN);
      lv_obj_set_style_pad_gap(b, 2, 0);
      words_(b, (t ? hour_text(t, data_->clock_12h, true) + "  " : "") + (all[i][3] | "") + (times > 1 ? "  " + fill(t_("{0} times"), std::to_string(times)) : ""), DIM, small_);
      words_(b, all[i][4] | "", level == "E" ? BAD : level == "W" ? WARN : TEXT, small_);
    }
    if (d["packages"].size()) words_(p.body, t_("Contact with the devices, last 24 hours"), TEXT, title_);
    for (JsonObjectConst x : d["packages"].as<JsonArrayConst>()) {
      const uint32_t ok = x["ok"] | 0u, bad = x["failed"] | 0u;
      lv_obj_t *b = box_(p.body, LV_FLEX_FLOW_COLUMN);
      lv_obj_set_style_pad_gap(b, 2, 0);
      words_(b, x["name"] | "", TEXT);
      words_(b, bad ? fill(t_("{0} of {1} failed"), {std::to_string(bad), std::to_string(ok + bad)}) + ": " + (x["why"] | "") : fill(t_("{0} answers, all well"), std::to_string(ok)), bad > ok ? BAD : bad * 20 > ok ? WARN : DIM, small_);
    }
  });
}

// ---------------------------------------------------------------- access
void Screen::web_only_(Panel &p, const std::string &why) {
  std::string address = "http://" + (data_->address.empty() ? std::string("kopplo.local") : data_->address);
  lv_obj_t *r = box_(p.body, LV_FLEX_FLOW_ROW);
  card_look(r);
  lv_obj_set_flex_grow(text_(r, why + "\n\n" + address, normal_, DIM), 1);
  qr(r, address, 200);
}
void Screen::ai_() {
  call_("GET", "/api/ai", "", [this](int, JsonDocument &d) {
    Panel &p = panel_(t_("AI access"), false, "Close");
    words_(p.body, t_("Let your own AI, such as Claude or Gemini on your computer, read the hub and write integrations for you. Nothing it writes runs before you have approved it on the web page."), DIM);
    if (d["proposals"].size()) words_(p.body, fill(t_("{0} waiting for your approval"), std::to_string(d["proposals"].size())), WARN);
    for (JsonObjectConst a : d["access"].as<JsonArrayConst>()) {
      std::string id = a["id"] | "", name = a["name"] | "";
      lv_obj_t *r = item_(p.body, name, (a["change"] | false) ? t_("May read and change") : t_("May only read"), "", nullptr);
      button_(r, t_("Remove"), [this, id, name] {
        owner_([this, id, name] { confirm_(fill(t_("Remove {0}?"), name), t_("It can no longer reach the hub."), t_("Remove"), true, [this, id] { send_("DELETE", "/api/ai/" + id, "", [this] { leave_all_(); ai_(); }); }); });
      });
    }
    web_only_(p, t_("A new AI gets a long key, so connect it on the hub's web page, on the computer where the AI is. Scan this with your phone:"));
  });
}
void Screen::tailscale_() {
  call_("GET", "/api/hub", "", [this](int, JsonDocument &d) {
    Panel &p = panel_(t_("Access from outside"), false, "Close");
    JsonObjectConst s = d["tailscale"];
    if (!(s["on"] | false)) {
      words_(p.body, t_("Tailscale is a private network between your own devices, free for personal use. The hub is not opened to the internet and nothing goes through Kopplo."), DIM);
      web_only_(p, t_("It needs a long key from your Tailscale account, so set it up on the hub's web page. Scan this with your phone:"));
      return;
    }
    std::string address = s["address"] | "";
    if (address.empty()) words_(p.body, s["state"] == "failed" ? t_("Tailscale does not let the hub in. The key may be used up or too old: turn this off and on again with a new key.") : t_("Connecting"), WARN);
    else {
      lv_obj_t *r = box_(p.body, LV_FLEX_FLOW_ROW);
      card_look(r);
      lv_obj_set_flex_grow(text_(r, t_("With Tailscale on in your phone or computer, the hub is at:") + "\n\nhttp://" + address, normal_, TEXT), 1);
      qr(r, "http://" + address, 200);
    }
    int64_t ends = s["expires"] | (int64_t) 0;
    if (ends > 0) {
      time_t t = (time_t) ends;
      tm l;
      localtime_r(&t, &l);
      char b[16];
      strftime(b, sizeof(b), "%Y-%m-%d", &l);
      words_(p.body, fill(t_("Access ends on {0}. To keep it, choose \"Disable key expiry\" for {1} in your list of machines at tailscale.com."), {b, address}), WARN);
    }
    button_(p.body, t_("Turn off"), [this] {
      owner_([this] { confirm_(t_("Turn off access from outside?"), t_("The hub restarts, and you reach it only at home."), t_("Turn off"), true, [this] { send_("PUT", "/api/tailscale", "{\"on\":false}", [this] { restarting_(); }); }); });
    });
  });
}
void Screen::password_() {
  Panel &p = panel_(t_("Change password"), false, "Cancel");
  lv_obj_t *old = field_(p, t_("Password now"), "", Typing::Secret), *now = field_(p, t_("New password"), "", Typing::Secret);
  words_(p.body, t_("All other devices are logged out."), DIM);
  main_(p, t_("Save"), [this, old, now] {
    JsonDocument d;
    d["password"] = lv_textarea_get_text(old);
    d["new_password"] = lv_textarea_get_text(now);
    busy_(true);
    send_("POST", "/api/password", json(d), [this] { leave_all_(); });
  });
  type_in_(old);
}

// ---------------------------------------------------------------- care
void Screen::restarting_() {
  leave_all_();
  wait_(panel_(t_("Restarting"), false, nullptr), t_("It takes about half a minute."));
}
void Screen::restart_() {
  confirm_(t_("Restart the hub?"), t_("It takes about half a minute. Your settings stay."), t_("Restart"), false, [this] { send_("POST", "/api/restart", "", [this] { restarting_(); }); });
}
void Screen::start_over_() {
  Panel &p = panel_(t_("Start over?"), false, "Cancel");
  words_(p.body, t_("Everything on the hub is deleted: integrations, settings, the password and the Wi-Fi. This cannot be undone."), BAD);
  lv_obj_t *pw = field_(p, t_("Password"), "", Typing::Secret);
  main_(p, t_("Delete everything"), [this, pw] {
    JsonDocument d;
    d["password"] = lv_textarea_get_text(pw);
    busy_(true);
    send_("POST", "/api/start_over", json(d), [this] { restarting_(); });
  }, true);
  type_in_(pw);
}
// The owner's own names, the room, and which values the home page shows. The same as on the web page.
// The order of the cards on the home page, the same as on the web page, where they can be dragged.
void Screen::arrange_() {
  struct Line { std::string key, name, over; bool shown; lv_obj_t *label, *small, *tick; };
  ask_core_([this]() -> std::function<void()> {
    auto lines = std::make_shared<std::vector<Line>>();
    std::vector<ScreenCard> cards;
    for (auto &kv : core_.packages()) cards_of_(kv.second, "", false, cards);
    home_cards_(cards, true);
    for (const ScreenCard &c : cards) lines->push_back({key_of(c), c.name, c.over, !core_.home_cards().hidden.count(key_of(c)), nullptr, nullptr, nullptr});
    return [this, lines] {
      Panel &p = panel_(t_("Arrange the home page"), false, "Cancel");
      auto fill = [this, lines](size_t i) {
        Line &l = (*lines)[i];
        show_(l.label, l.name);
        show_(l.small, l.over);
        if (l.over.empty()) lv_obj_add_flag(l.small, LV_OBJ_FLAG_HIDDEN); else lv_obj_remove_flag(l.small, LV_OBJ_FLAG_HIDDEN);
        if (l.shown) lv_obj_add_state(l.tick, LV_STATE_CHECKED); else lv_obj_remove_state(l.tick, LV_STATE_CHECKED);
      };
      // The rows stay where they are; what stands in them moves.
      auto move = [lines, fill](size_t i, int way) {
        if (i + way >= lines->size()) return;           // also before the first: it is a very large number then
        Line &a = (*lines)[i], &b = (*lines)[i + way];
        for (Line *l : {&a, &b}) l->shown = lv_obj_has_state(l->tick, LV_STATE_CHECKED);
        std::swap(a.key, b.key); std::swap(a.name, b.name); std::swap(a.over, b.over); std::swap(a.shown, b.shown);
        fill(i); fill(i + way);
      };
      for (size_t i = 0; i < lines->size(); i++) {
        Line &l = (*lines)[i];
        lv_obj_t *r = box_(p.body, LV_FLEX_FLOW_ROW), *names = box_(r, LV_FLEX_FLOW_COLUMN);
        lv_obj_set_width(names, 1);
        lv_obj_set_flex_grow(names, 1);
        lv_obj_set_style_pad_gap(names, 0, 0);
        l.small = text_(names, l.over, small_, DIM);
        l.label = text_(names, l.name, normal_, TEXT);
        button_(r, "↑", [move, i] { move(i, -1); });
        button_(r, "↓", [move, i] { move(i, 1); });
        l.tick = tick_(r, "", l.shown);
        lv_obj_set_width(lv_obj_get_parent(l.tick), LV_SIZE_CONTENT);
        fill(i);
      }
      main_(p, t_("Save"), [this, lines] {
        JsonDocument d;
        d["order"].to<JsonArray>();
        d["hidden"].to<JsonArray>();
        for (const Line &l : *lines) {
          d["order"].add(l.key);
          if (!lv_obj_has_state(l.tick, LV_STATE_CHECKED)) d["hidden"].add(l.key);
        }
        send_("PUT", "/api/home", json(d), [this] { leave_all_(); });
      });
    };
  });
}

void Screen::names_(const std::string &id) {
  struct Line { std::string key, name, was; bool shown, shown_was; lv_obj_t *o; };
  struct State { std::string name, room, model; std::set<std::string> rooms; std::vector<Line> lines; };
  size_t cut = id.find('/');
  std::string package = id.substr(0, cut), device = id.substr(cut);
  ask_core_([this, package, device]() -> std::function<void()> {
    auto s = std::make_shared<State>();
    s->name = core_.device_name(package, device.substr(1));
    s->room = core_.room_of(package, device.substr(1));
    auto d = core_.entities().devices().find(package + device);
    if (d != core_.entities().devices().end()) s->model = d->second.model;
    for (auto &p : core_.packages()) for (auto &l : p.second.looks) if (!l.second.room.empty()) s->rooms.insert(l.second.room);
    std::vector<const Entity *> mine;
    for (auto &e : core_.entities().all()) if (e.second.package == package && "/" + e.second.device == device) mine.push_back(&e.second);
    std::sort(mine.begin(), mine.end(), [](const Entity *a, const Entity *b) { return a->order < b->order; });
    for (const Entity *e : mine) { std::string n = core_.value_name(*e); bool on = !core_.look(package, e->key).hidden; s->lines.push_back({e->key, n, n, on, on, nullptr}); }
    return [this, s, package, device] {
      Panel &p = panel_(t_("Names and room"), false, "Cancel");
      if (!s->model.empty()) words_(p.body, s->model, DIM);
      lv_obj_t *name = field_(p, t_("Name"), s->name, Typing::Text), *room = field_(p, t_("Room"), s->room, Typing::Text, t_("For example: Kitchen"));
      if (!s->rooms.empty()) {
        lv_obj_t *r = box_(p.body, LV_FLEX_FLOW_ROW_WRAP);
        for (const std::string &x : s->rooms) button_(r, x, [room, x] { lv_textarea_set_text(room, x.c_str()); });
      }
      words_(p.body, t_("Values on the home page. An empty name gives the original one back."), DIM, small_);
      for (size_t i = 0; i < s->lines.size(); i++) {
        lv_obj_t *r = box_(p.body, LV_FLEX_FLOW_ROW), *left = box_(r, LV_FLEX_FLOW_ROW);
        lv_obj_set_width(left, 1);
        lv_obj_set_flex_grow(left, 1);
        s->lines[i].o = tick_(left, s->lines[i].name, s->lines[i].shown);
        button_(r, t_("Rename"), [this, s, i] {
          type_(t_("Name"), s->lines[i].name, Typing::Text, "", [s, i](const std::string &x, std::string &) { s->lines[i].name = x; show_(lv_obj_get_child(lv_obj_get_parent(s->lines[i].o), 0), x.empty() ? "…" : x); return true; });
        });
      }
      main_(p, t_("Save"), [this, s, name, room, package, device] {
        JsonDocument d;
        d[device]["room"] = std::string(lv_textarea_get_text(room));
        if (s->name != lv_textarea_get_text(name)) d[device]["name"] = std::string(lv_textarea_get_text(name));
        for (Line &l : s->lines) {
          bool shown = lv_obj_has_state(l.o, LV_STATE_CHECKED);
          if (shown != l.shown_was) d[l.key]["hidden"] = !shown;
          if (l.name != l.was) d[l.key]["name"] = l.name;
        }
        send_("PUT", "/api/looks/" + package, json(d), [this] { leave_all_(); });
      });
    };
  });
}

void Screen::erase_card_() {
  owner_([this] {
    confirm_(t_("Erase the memory card?"), t_("Everything on the card is deleted, also what did not come from the hub. This cannot be undone."), t_("Erase"), true, [this] { send_("POST", "/api/card", "{\"do\":\"format\"}", [this] { leave_all_(); }); });
  });
}

// ---------------------------------------------------------------- what the values were
bool Screen::drawable_(const Entity &e) {
  // While a device does not answer there is no value, but its unit tells what it was, and its history is still there.
  bool gone = !e.value.available(), number = e.value.type == ValueType::Number || (gone && (!e.unit.empty() || e.type == "number")), yes_no = e.value.type == ValueType::Bool || (gone && e.type == "binary_sensor");
  return (!e.writable && e.series.empty() && e.device_class != "timestamp" && (number || yes_no)) || (e.writable && number) || e.type == "switch";
}
void Screen::choose_values_() {
  ask_core_([this]() -> std::function<void()> {
    Pick q;
    q.title = tc_("Choose values");
    q.rows = value_rows_([](const Entity &e) { return drawable_(e); });
    q.none = tc_("Here you see how your values change over time. Add an integration first.");
    q.button = tc_("Show");
    q.most = 8;
    auto old = core_.history.chosen();
    for (auto &c : old) if (core_.entities().find(c.first)) q.chosen.push_back(c.first);
    q.done = [this, old](const std::vector<std::string> &ids) {
      // The colour stays with the value.
      JsonDocument d;
      d["chosen"].to<JsonArray>();
      bool used[8] = {};
      for (auto &c : old) if (std::find(ids.begin(), ids.end(), c.first) != ids.end()) used[c.second & 7] = true;
      for (const std::string &id : ids) {
        auto it = std::find_if(old.begin(), old.end(), [&](const std::pair<std::string, int> &c) { return c.first == id; });
        int color = 0;
        if (it != old.end()) color = it->second; else { while (color < 7 && used[color]) color++; used[color] = true; }
        JsonArray x = d["chosen"].add<JsonArray>();
        x.add(id);
        x.add(color);
      }
      send_("PUT", "/api/history", json(d), [this] { leave_all_(); });
    };
    return [this, q] { pick_(q); };
  });
}
// The curve of one value, from its name on a page.
void Screen::info_(const std::string &id, const std::string &name, const std::string &span) {
  bool again = !panels_.empty();
  Panel &p = panel_(name, again, "Close");
  lv_obj_t *r = box_(p.body, LV_FLEX_FLOW_ROW), *b = box_(p.body, LV_FLEX_FLOW_COLUMN);
  to_the_left(r);
  for (auto &x : spans_()) { std::string to = x.first; button_(r, x.second, [this, id, name, to] { info_(id, name, to); }, to == span); }
  ask_core_([this, id, span, b]() -> std::function<void()> {
    auto all = std::make_shared<const std::vector<ScreenCurves>>(curves_of_the_({{id, 0}}, span, 0));
    return [this, all, b] { if (all->empty()) words_(b, t_("Nothing was recorded in this time."), DIM); else curves_(b, all, 0); };
  });
}

}  // namespace kopplo
