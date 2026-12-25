// A whole simulated home, day after day: a model of a house with solar panels, a battery, a meter, a heater, a car and the price of
// electricity, seen by the hub only through its devices. The real integrations, add-ons, automations and two Lua programs run it, with
// the clock going much faster than it does. HOME_DAYS=60 for longer than the two days of every run. The numbers it prints are the
// memory of the packages and how much work a day is.
struct House {
  int64_t t = 0, midnight = 0;
  double room = 20, outside = 0, solar = 0, load = 0, grid = 0, battery = 0, soc = 40, car = 0, car_wants = 0;      // W, percent, kWh
  double bought = 700, sold = 500, made = 12000, heat = 90, charged = 1200, cost = 0, car_cost = 0, car_kwh = 0;       // kWh and kronor
  bool heater = false, lamp = false, plugged = false, may_charge = false, reachable = true;
  int amps = 32, mode = 2;
  double coldest = 99, warmest = -99, least_price_kwh = 0, missed = 0;
  std::map<std::string, int> asked, told;
  double put_in = 0, taken = 0; int today = -1;          // the battery, since midnight
  struct Day { double in{0}, out{0}, made{0}, bought{0}, sold{0}, home{0}, cost{0}; };
  std::map<int, Day> days;                             // by the day of the year, what the energy page should say

  static double price(int64_t at) {                    // the same every day in shape: cheapest at night, dearest in the evening
    time_t x = at; tm l; localtime_r(&x, &l);
    const double h = l.tm_hour + l.tm_min / 60.0;
    return std::round((0.9 + 0.5 * sin((h - 10) / 24 * 2 * M_PI + 1) + 0.3 * sin(h / 12 * 2 * M_PI) + 0.03 * (l.tm_yday % 7)) * 1000) / 1000;
  }
  void step(int64_t now) {                             // one second
    t = now;
    time_t x = now; tm l; localtime_r(&x, &l);
    const double h = l.tm_hour + l.tm_min / 60.0 + l.tm_sec / 3600.0;
    outside = 2 + 5 * sin((h - 9) / 24 * 2 * M_PI) - (l.tm_yday % 5);
    solar = h > 7 && h < 18 ? std::round(6500 * sin((h - 7) / 11 * M_PI) * (l.tm_yday % 3 ? 1 : 0.4)) : 0;
    if (h >= 17.5 && h < 17.51 && !plugged) { plugged = true; car_wants = 18; }
    if (h >= 7.5 && h < 7.51 && plugged) { if (getenv("USAGE")) printf("  unplugged %s wants %.1f\n", asctime(&l), car_wants); missed = std::max(missed, car_wants); plugged = false; }
    car = plugged && may_charge && car_wants > 0 ? amps * 230 * 3 / 1000.0 : 0;
    const double heating = heater ? 3000 : 0;
    load = 350 + (h > 17 && h < 20 ? 1800 : 0) + (lamp ? 40 : 0) + heating + car * 1000;
    double left = solar - load;
    battery = 0;
    if (left > 0 && soc < 100) battery = std::min(left, 5000.0); else if (left < 0 && soc > 5 && mode == 2) battery = std::max(left, -5000.0);
    soc = std::min(100.0, soc + battery / 3600 / 100);  // 10 kWh
    grid = std::round(left - battery);                 // plus: sold
    const double kwh = 1 / 3600.0 / 1000;
    made += solar * kwh; heat += heating * kwh; charged += car / 3600; car_wants -= car / 3600;
    if (grid > 0) sold += grid * kwh; else { bought -= grid * kwh; cost -= grid * kwh * price(now); }
    Day &d = days[l.tm_yday];
    if (l.tm_yday != today) { today = l.tm_yday; put_in = taken = 0; }
    if (battery > 0) { put_in += battery * kwh; d.in += battery * kwh; } else { taken -= battery * kwh; d.out -= battery * kwh; }
    d.made += solar * kwh; d.home += load * kwh;
    if (grid > 0) d.sold += grid * kwh; else { d.bought -= grid * kwh; d.cost -= grid * kwh * price(now); }
    if (car) { car_kwh += car / 3600; car_cost += car / 3600 * price(now); }
    room += (heating / 1000 + 0.25 - 0.13 * (room - outside)) / 3600 / 1.5;
    coldest = std::min(coldest, room); warmest = std::max(warmest, room);
  }
  HttpResponse web(const HttpRequest &r) {
    HttpResponse x; JsonDocument d;
    const std::string &u = r.url;
    auto has = [&](const char *s) { return u.find(s) != std::string::npos; };
    if (!reachable) { x.error = "timeout"; return x; }
    x.status = 200;
    asked[u.substr(0, u.find('/', 8))]++;
    if (has("192.168.1.31/shelly")) { d["name"] = "Heater"; d["mac"] = "AABBCC010203"; d["model"] = "SNSW-001P16EU"; d["gen"] = 2; d["auth_en"] = false; }
    else if (has("192.168.1.32/shelly")) { d["name"] = "Hall"; d["mac"] = "AABBCC040506"; d["model"] = "S3SW-001X8EU"; d["gen"] = 3; d["auth_en"] = false; }
    else if (has("Shelly.GetStatus")) {
      const bool hall = has(".32/");
      JsonObject s = d["switch:0"].to<JsonObject>();
      s["id"] = 0; s["output"] = hall ? lamp : heater; s["apower"] = hall ? (lamp ? 40 : 0) : heater ? 3000 : 0; s["voltage"] = 231; s["aenergy"]["total"] = hall ? 100 : std::round(heat * 1000);
      if (hall) { d["temperature:100"]["id"] = 100; d["temperature:100"]["tC"] = std::round(room * 10) / 10; }
    }
    else if (has("Switch.Set")) { (has(".32/") ? lamp : heater) = has("on=true"); told[has(".32/") ? "lamp" : "heater"]++; d["was_on"] = true; }
    else if (has("rpc/")) d.to<JsonObject>();
    else if (has("open-meteo")) {
      d["current"]["temperature_2m"] = std::round(outside * 10) / 10; d["current"]["weather_code"] = 3; d["current"]["wind_speed_10m"] = 3;
      for (int i = 0; i < 48; i++) { d["hourly"]["time"].add(t / 3600 * 3600 + i * 3600); d["hourly"]["temperature_2m"].add(3.5); d["hourly"]["shortwave_radiation"].add(120); }
    }
    else if (has("elprisetjustnu")) {
      tm l{}; l.tm_isdst = -1;
      if (sscanf(u.c_str() + u.find("prices/") + 7, "%d/%d-%d", &l.tm_year, &l.tm_mon, &l.tm_mday) != 3) { x.status = 404; return x; }
      l.tm_year -= 1900; l.tm_mon--;
      const int day = l.tm_mday;
      const int64_t start = mktime(&l);
      time_t n = t; tm today; localtime_r(&n, &today);
      if (start > t && today.tm_hour < 13) { x.status = 404; return x; }
      JsonArray a = d.to<JsonArray>();
      auto text = [](int64_t at) { time_t q = at; tm m; localtime_r(&q, &m); char b[40]; strftime(b, sizeof b, "%Y-%m-%dT%H:%M:%S%z", &m); std::string s = b; return s.insert(s.size() - 2, ":"); };
      for (int64_t at = start;; at += 900) { time_t q = at; tm m; localtime_r(&q, &m); if (m.tm_mday != day) break; JsonObject o = a.add<JsonObject>(); o["SEK_per_kWh"] = price(at); o["time_start"] = text(at); o["time_end"] = text(at + 900); }
    }
    else if (has("easee")) {
      if (has("login") || has("refresh_token")) { d["accessToken"] = "a"; d["refreshToken"] = "b"; d["expiresIn"] = 3600; }
      else if (has("pause_charging")) { may_charge = false; told["car"]++; d.to<JsonArray>(); }
      else if (has("resume_charging")) { may_charge = true; told["car"]++; d.to<JsonArray>(); }
      else if (has("set_dynamic_charger_current")) { JsonDocument b; deserializeJson(b, r.body); amps = b["amps"]; may_charge = amps > 0; told["amps"]++; d.to<JsonArray>(); }
      else if (has("/config")) { d["isEnabled"] = true; d["maxChargerCurrent"] = 32; }
      else if (has("/state") && has("/sites/")) {
        JsonObject c = d["circuitStates"].add<JsonObject>()["chargerStates"].add<JsonObject>(); c["chargerID"] = "EXAMPLE1"; c = c["chargerState"].to<JsonObject>();
        c["isOnline"] = true; c["chargerOpMode"] = !plugged ? 1 : car_wants <= 0 ? 4 : car ? 3 : 2; c["totalPower"] = car; c["sessionEnergy"] = 0; c["lifetimeEnergy"] = charged; c["dynamicChargerCurrent"] = may_charge ? amps : 0; c["outputCurrent"] = amps;
      }
      else if (has("detailed")) { d["id"] = 7; JsonObject c = d["circuits"].add<JsonObject>(); c["id"] = 1; c["chargers"].add<JsonObject>()["id"] = "EXAMPLE1"; }
      else if (has("/chargers")) { JsonObject c = d.add<JsonObject>(); c["id"] = "EXAMPLE1"; c["name"] = "Garage"; }
      else if (has("/sites")) d.add<JsonObject>()["id"] = 7;
      else x.status = 404;
    }
    else { x.status = 404; return x; }
    serializeJson(d, x.body);
    return x;
  }
  ModbusResponse bus(const ModbusRequest &r) {
    ModbusResponse x;
    if (!reachable) { x.error = "no connection"; return x; }
    asked["modbus"]++;
    if (r.function > 4) { for (size_t i = 0; i < r.values.size(); i++) if (r.start + i == 47086) { mode = r.values[i]; told["mode"]++; } return x; }
    std::map<int, uint16_t> v;
    auto wide = [&](int a, double n) { const int32_t i = (int32_t) std::lround(n); v[a] = (uint16_t) (i >> 16); v[a + 1] = (uint16_t) i; };
    wide(32064, solar); wide(32080, solar); wide(32106, made * 100); v[32087] = 400; v[32085] = 5000; v[32089] = 512;
    v[37100] = 1; wide(37113, grid); wide(37119, sold * 100); wide(37121, bought * 100); v[37118] = 5000;
    v[37760] = (uint16_t) std::lround(soc * 10); v[37762] = 2; wide(37765, (int32_t) std::lround(battery)); wide(37784, put_in * 100); wide(37786, taken * 100);
    v[47086] = mode; wide(47075, 5000); wide(47077, 5000); v[47081] = 1000; v[47082] = 50;
    for (int i = 0; i < r.count; i++) { const uint16_t w = v.count(r.start + i) ? v[r.start + i] : 0; x.data += (char) (w >> 8); x.data += (char) w; }
    return x;
  }
};

static void test_whole_home() {
  const int days = getenv("HOME_DAYS") ? atoi(getenv("HOME_DAYS")) : 2;
  setenv("TZ", "CET-1CEST,M3.5.0,M10.5.0/3", 1); tzset();
  Fake f; Dir d; std::string err; House h;
  f.epoch = 1806058800;                                // Friday 26 March 2027 at noon: summer time begins two days later
  h.step(f.epoch);
  f.net = [&](const HttpRequest &r) { if (r.url.compare(0, strlen(Catalog::PLACE), Catalog::PLACE) == 0) { HttpResponse x; x.status = 404; return x; } return h.web(r); };
  f.bus = [&](const ModbusRequest &r) { return h.bus(r); };
  auto c = std::make_unique<Core>(f, d.p);
  CHECK(c->start(err));
  c->automations.place(true, 55.7, 13.2);
  auto add = [&](const char *dir, std::map<std::string, Value> settings) {
    const std::string id = strrchr(dir, '/') + 1;
    if (!c->install(pack_dir(f, dir), false, err) || (!settings.empty() && !c->set_settings(id, settings, err))) { failures++; printf("  FAILED %s: %s\n", dir, err.c_str()); }
  };
  auto text = [](const char *s) { return Value::string(s); };
  add("integrations/huawei_solar", {{"address", text("192.168.1.20")}});
  add("integrations/shelly", {{"addresses", text("192.168.1.31, 192.168.1.32")}});
  add("integrations/easee", {{"user", text("someone@example.com")}, {"password", text("example")}});
  add("integrations/elprisetjustnu", {{"area", text("SE4")}});
  add("integrations/open_meteo", {{"latitude", Value::number(55.7)}, {"longitude", Value::number(13.2)}});
  run(f, *c, 120);
  const std::string room = "shelly.s040506_temperature100", heater = "shelly.s010203_switch0", lamp = "shelly.s040506_switch0";
  add("addons/thermostat", {{"sensor", text(room.c_str())}, {"output", text(heater.c_str())}});
  add("addons/cheapest_hours", {{"price", text("elprisetjustnu.price")}, {"hours", Value::number(4)}});
  // The same add-on more than once, with other hours to keep to.
  auto again = [&](const char *dir, const std::string &id, std::map<std::string, Value> settings) { if (!c->install(pack_dir(f, dir), false, err, id) || !c->set_settings(id, settings, err)) { failures++; printf("  FAILED %s: %s\n", id.c_str(), err.c_str()); } };
  struct Hours { int from, ready, hours; bool apart; };
  const std::map<std::string, Hours> hours{{"cheapest_hours-2", {18, 7, 4, false}}, {"cheapest_hours-3", {18, 7, 5, true}}, {"cheapest_hours-4", {9, 16, 3, true}}, {"cheapest_hours-5", {6, 6, 2, false}}};
  for (auto &x : hours) again("addons/cheapest_hours", x.first, {{"price", text("elprisetjustnu.price")}, {"hours", Value::number(x.second.hours)}, {"from", Value::number(x.second.from)}, {"ready", Value::number(x.second.ready)}, {"apart", Value::boolean(x.second.apart)}});
  add("addons/solar_surplus", {{"grid", text("huawei_solar.grid_power")}, {"need", Value::number(1500)}, {"battery", text("huawei_solar.battery_power")}, {"battery_plus", text("Charging")}, {"level", text("huawei_solar.battery_level")}, {"level_from", Value::number(60)}});
  std::map<std::string, std::map<int, int>> ran;         // minutes, by the day of the year on which the time to choose in ends
  double sunny = 0, sun_minutes = 0;
  add("addons/energy_from_power", {{"source", text("huawei_solar.solar_power")}});
  add("addons/energy_cost", {{"source", text("huawei_solar.bought_total")}, {"price", text("elprisetjustnu.price")}});
  add("addons/usage_meter", {{"source", text("huawei_solar.sold_total")}});
  add("addons/power_peaks", {{"source", text("huawei_solar.house_power")}});
  add("addons/sun_and_moon", {{"latitude", Value::number(55.7)}, {"longitude", Value::number(13.2)}});
  // Two programs in Lua, as an owner or an AI writes them: less for the car when the house needs much, and a report for each day.
  auto script = [&](const char *id, const char *more, const std::string &code) {
    if (!c->install(pack(f, body_of(std::string(R"({"id":")") + id + R"(","name":")" + id + R"(","version":"1.0.0","permissions":{"read":["*"])" + more + "}}", code), false), true, err)) { failures++; printf("  FAILED %s: %s\n", id, err.c_str()); }
  };
  script("lab_guard", R"(,"control":["easee.*"])", R"(
    kopplo.entity{key = "limit", name = "Current for the car", unit = "A"}
    local function look()
      local house, car = kopplo.get("huawei_solar.house_power"), kopplo.get("easee.power")
      if not house or not car or not kopplo.get("easee.charging") then return end   -- a limit would start a car that waits
      local free = 17000 - (house - car)                         -- a main fuse of 25 A
      local amps = math.max(6, math.min(32, free // 690))
      kopplo.update("limit", amps)
      if amps ~= kopplo.get("easee.current_limit") then kopplo.set("easee.current_limit", amps) end
    end
    kopplo.every(60, look))");
  script("lab_report", "", R"(
    kopplo.entity{key = "days", name = "Days"}
    kopplo.entity{key = "text", name = "Yesterday"}
    local n, low, high, day = tonumber(kopplo.kept("n")) or 0, nil, nil, nil
    kopplo.on_change("shelly.s040506_temperature100", function(v)
      if not v then return end
      low, high = math.min(low or v, v), math.max(high or v, v)
    end)
    kopplo.every(60, function()
      local t = kopplo.time()
      if day and day ~= t.midnight then
        n = n + 1
        kopplo.keep("n", tostring(n))
        kopplo.update("text", string.format("%.1f to %.1f degrees, %s kr", low or 0, high or 0, kopplo.get("energy_cost.yesterday") or "?"))
        low, high = nil, nil
      end
      day = t.midnight
      kopplo.update("days", n)
    end))");
  // One that never ends, and one that wants all memory: the hub stops them, and the home goes on.
  c->install(pack(f, body_of(R"({"id":"lab_loop","name":"Loop","version":"1.0.0"})", "kopplo.every(5, function() while true do end end)"), false), true, err);
  c->install(pack(f, body_of(R"({"id":"lab_fat","name":"Fat","version":"1.0.0"})", "local t = {} kopplo.every(5, function() for i = 1, 1e6 do t[#t + 1] = 'text ' .. i end end)"), false), true, err);
  const char *rules[] = {
    R"({"name":"Car at the cheapest hours","when":[{"type":"value","entity":"cheapest_hours-3.active","op":"is","value":true}],"then":[{"type":"set","entity":"easee.charging","value":true}],"after":[{"type":"set","entity":"easee.charging","value":false}]})",
    R"({"name":"Hall in the evening","when":[{"type":"sun","op":"set","offset":-15}],"then":[{"type":"set","entity":"shelly.s040506_switch0","value":true}]})",
    R"({"name":"Hall at night","when":[{"type":"time","at":1380}],"if":[{"type":"value","entity":"shelly.s040506_switch0","op":"is","value":true}],"then":[{"type":"set","entity":"shelly.s040506_switch0","value":false}]})",
    R"({"name":"Cooler at night","when":[{"type":"time","at":1350}],"then":[{"type":"set","entity":"thermostat.target","value":18.5}]})",
    R"({"name":"Warm in the morning","when":[{"type":"time","at":330}],"then":[{"type":"set","entity":"thermostat.target","value":20.5}]})",
    R"({"name":"Keep the battery when it is cheap","when":[{"type":"value","entity":"elprisetjustnu.price","op":"below","value":0.6,"for":600}],"then":[{"type":"set","entity":"huawei_solar.battery_mode","value":"Time of use"}],"after":[{"type":"set","entity":"huawei_solar.battery_mode","value":"Maximise self-consumption"}]})"};
  for (const char *r : rules) { JsonDocument j; deserializeJson(j, r); std::string id; if (!c->automations.save(id, j.as<JsonObjectConst>(), "", err)) { failures++; printf("  FAILED automation: %s\n", err.c_str()); } }
  CHECK(c->set_value("thermostat.target", Value::number(20.5), "test", err) && c->set_value("thermostat.on", Value::boolean(true), "test", err));
  auto pass = [&](int seconds) { for (int i = 0; i < seconds; i++) { h.step(f.epoch); f.skew += 1000; f.epoch++; c->loop(); c->loop(); if (i % 60) continue;
    c->history.work();
    time_t t = f.epoch; tm l; localtime_r(&t, &l);
    for (auto &x : hours) if (Value v = val(*c, (x.first + ".active").c_str()); v.available() && v.num) {
      const Hours &w = x.second;
      ran[x.first][l.tm_yday + (w.from >= w.ready && l.tm_hour >= w.from)]++;
      if (w.from < w.ready ? l.tm_hour < w.from || l.tm_hour >= w.ready : w.from > w.ready && l.tm_hour < w.from && l.tm_hour >= w.ready) { failures++; printf("  FAILED %s is on at %d:%02d\n", x.first.c_str(), l.tm_hour, l.tm_min); }
    }
    if (Value v = val(*c, "solar_surplus.active"); v.available() && v.num) { sun_minutes++; sunny += h.solar - h.load > 1300; }
  } };
  pass(6 * 3600);
  CHECK(c->packages().at("lab_loop").error == "ran for too long" && c->packages().at("lab_fat").error == "not enough memory");
  CHECK(c->uninstall("lab_loop", err) && c->uninstall("lab_fat", err));
  h.coldest = 99; h.warmest = -99;
  const double made0 = h.made, cost0 = h.cost;
  size_t first = 0, last = 0;
  auto start = Fake::real();
  for (int day = 0; day < days; day++) {
    if (day == 0) { h.reachable = false; pass(3 * 3600); h.reachable = true; pass(21 * 3600); }      // the network is gone for three hours
    else if (day == 1) { pass(5 * 3600 + 1234); c.reset(); c = std::make_unique<Core>(f, d.p); CHECK(c->start(err)); c->automations.place(true, 55.7, 13.2); pass(19 * 3600 - 1234); }      // a power cut
    else pass(86400);
    size_t used = 0;
    for (auto &p : c->packages()) if (p.second.script) used += p.second.script->usage().memory;
    if (day < 3) first = std::max(first, used);
    last = used;
    if (getenv("USAGE")) { printf("  day %d: %d KB;", day + 1, (int) (used / 1024)); for (auto &p : c->packages()) if (p.second.script) printf(" %s %d", p.first.c_str(), (int) (p.second.script->usage().memory / 1024)); printf("\n"); }
  }
  const double took = (Fake::real() - start) / 1e6 / days;
  pass(300);
  auto near = [&](const char *what, double got, double want, double most) { checks++; if (!(fabs(got - want) <= most)) { failures++; printf("  FAILED the home: %s is %.2f, not %.2f\n", what, got, want); } };
  auto num = [&](const char *id) { Value v = val(*c, id); return v.available() ? v.num : NAN; };
  near("room", num(room.c_str()), h.room, 0.3);
  near("solar energy", num("energy_from_power.energy"), h.made - 12000, (h.made - made0) * 0.12 + 1);      // three hours were not seen
  near("bought", num("huawei_solar.bought_total"), h.bought, 0.5);
  near("what it cost", num("energy_cost.total"), h.cost, h.cost * 0.06 + 1); (void) cost0;
  for (auto &x : hours) {
    const std::map<int, int> &m = ran[x.first];
    CHECK((int) m.size() >= days - 1);
    int n = 0;
    for (auto &day : m) if (++n > 1 && n < (int) m.size() && days > 3) near((x.first + " in minutes").c_str(), day.second, x.second.hours * 60, day.first < 88 ? 65 : 3);       // the night with one hour less
  }
  if (days > 3) CHECK(sun_minutes > 60 && sunny > sun_minutes * 0.8);
  if (getenv("USAGE")) printf("  the sun was spare for %.0f minutes, rightly %.0f\n", sun_minutes, sunny);
  near("days in the report", num("lab_report.days"), days, 1);
  // The energy page: it finds what is what, and its days are those of the house.
  {
    const Energy::Setup &s = c->energy.setup();
    CHECK(!c->energy.chosen() && s.made == std::vector<std::string>{"huawei_solar.energy_total"} && s.bought[0] == "huawei_solar.bought_total" && s.sold[0] == "huawei_solar.sold_total" && s.grid == "huawei_solar.grid_power" && s.battery_turned && s.level == "huawei_solar.battery_level" && s.price == "elprisetjustnu.price");
    CHECK(c->energy.money() == "SEK");
    CHECK(std::count(s.parts.begin(), s.parts.end(), "easee.total_energy") + std::count(s.parts.begin(), s.parts.end(), "easee-1.total_energy") <= 1); CHECK(s.parts.size() == 3 && c->energy.power_of("shelly.s040506_switch0_energy") == "shelly.s040506_switch0_power" && c->energy.power_of("easee.total_energy") == "easee.power");
    near("home now", c->energy.now().home, h.load, 1500); near("battery now", c->energy.now().battery, -h.battery, 1500);     // read up to a minute ago
    time_t x = f.epoch; tm t; localtime_r(&x, &t);
    for (int back = 0; back < std::min(days, 20); back++) {
      Energy::Use u; const House::Day &d = h.days[t.tm_yday - back];
      CHECK(c->energy.use("day", back, u, err) && u.at.size() >= 23 && u.at.size() <= 25);
      const double away = back >= days - 1 ? 3 : 0.7;             // the day with the break, and the one with the power cut
      near("made that day", Energy::total(u.made), d.made, away); near("bought that day", Energy::total(u.bought), d.bought, away); near("sold that day", Energy::total(u.sold), d.sold, away);
      near("charged that day", Energy::total(u.charged), d.in, away + .5); near("from the battery that day", Energy::total(u.discharged), d.out, away + .5); near("used that day", Energy::total(u.home), d.home, away + 1.5);
      near("paid that day", Energy::total(u.paid), d.cost, away + .5);
    }
    Energy::Use u; double bought = 0, cost = 0;
    for (auto &d : h.days) { bought += d.second.bought; cost += d.second.cost; }
    CHECK(c->energy.use("year", 0, u, err) && u.at.size() == 12); near("bought this year", Energy::total(u.bought), bought, 2.5); near("paid this year", Energy::total(u.paid), cost, 5);
    CHECK(c->energy.use("week", 0, u, err) && u.at.size() == 7 && c->energy.use("month", 0, u, err) && u.at.size() >= 28);
    CHECK(!c->energy.use("decade", 0, u, err));
    std::string out; JsonDocument j; CHECK(c->energy.use_json("day", 1, out, err) && !deserializeJson(j, out) && j["home"].size() == j["at"].size() && j["total"]["bought"].is<double>()); CHECK(!deserializeJson(j, c->energy.json()) && j["now"]["solar"].is<double>());
    j.clear(); j["price"] = "elprisetjustnu.price"; j["bought"].add("huawei_solar.solar_power"); CHECK(!c->energy.choose(j.as<JsonObjectConst>(), err)); CHECK_HAS(err, "not a meter");
    j["bought"][0] = "huawei_solar.bought_total"; j["fee"] = 1; j["parts"].add("shelly.s010203_switch0_energy"); CHECK(c->energy.choose(j.as<JsonObjectConst>(), err) && c->energy.chosen());
    CHECK(c->energy.use("day", 1, u, err) && u.parts.size() == 1 && Energy::total(u.parts[0]) > 5 && std::isnan(Energy::total(u.made))); near("with a fee", Energy::total(u.paid), h.days[t.tm_yday - 1].cost + h.days[t.tm_yday - 1].bought, 1.5);
    j.clear(); j.to<JsonObject>(); CHECK(c->energy.choose(j.as<JsonObjectConst>(), err) && !c->energy.chosen() && !c->energy.setup().made.empty());
  }
  CHECK(h.coldest > 17 && h.warmest < 23);             // warmest: the network went while the heater was on
  CHECK(h.missed <= 0.01);                             // the car was full each morning
  CHECK(h.car_cost / h.car_kwh < 0.8);                 // and paid less than the mean price
  CHECK(h.told["heater"] < days * 60 && h.told["mode"] <= (days + 1) * 4 && h.told["lamp"] <= (days + 1) * 3 && h.told["car"] <= (days + 1) * 6);
  if (days > 3) CHECK(last < first * 1.25);                  // memory does not grow
  for (auto &p : c->packages()) {
    checks++;
    if (!p.second.script || p.second.script->usage().errors) { failures++; printf("  FAILED the home: %s has errors\n", p.first.c_str()); }
  }
  for (auto &a : c->automations.all()) CHECK(a.second.on && (days < 3 || a.second.last_run));
  // What the web page would get, for looking at it with the numbers of a home: tools/look.py
  if (const char *to = getenv("DUMP")) {
    if (system(("rm -rf " + std::string(to) + "/hub && cp -r " + d.p + " " + to + "/hub").c_str())) {}      // for the hub's own screen in the simulator
    Api api(*c, d.p); api.start();
    std::vector<std::string> paths{"hub", "packages", "entities", "automations", "energy", "live?4294967295", "resources", "history?day&back=0&ids=huawei_solar.grid_power"};
    for (const char *span : {"day", "week", "month", "year"}) for (int b = 0; b < 3; b++) paths.push_back(std::string("energy?") + span + "&back=" + std::to_string(b));
    for (auto &p : paths) { ApiRequest q; q.method = "GET"; q.path = "/api/" + p; q.on_screen = true; std::string file = std::string(to) + "/" + p + ".json"; if (FILE *o = fopen(file.c_str(), "w")) { const double from = Fake::real(); fputs(api.handle(q).body.c_str(), o); fclose(o); printf("  %6.1f ms %s\n", (Fake::real() - from) / 1000, p.c_str()); } }
  }
  int questions = 0; for (auto &x : h.asked) questions += x.second;
  printf("  %d days in a home: %d packages use %d KB, %d KB at most in the first three; a day takes %.1f s on this computer and %d questions to devices\n", days, (int) c->packages().size(), (int) (last / 1024), (int) (first / 1024), took, questions / days);
  printf("  room %.1f to %.1f degrees, the car %.0f kWh for %.2f kr/kWh, heater %d, lamp %d, battery %d, car %d times\n", h.coldest, h.warmest, h.car_kwh, h.car_cost / h.car_kwh, h.told["heater"], h.told["lamp"], h.told["mode"], h.told["car"]);
  if (getenv("USAGE")) for (auto &p : c->packages()) if (p.second.script) { const Usage &u = p.second.script->usage(); printf("  %-18s %4d KB, peak %4d, %6d ms, %d calls\n", p.first.c_str(), (int) (u.memory / 1024), (int) (u.memory_peak / 1024), (int) (u.cpu_us / 1000), (int) u.calls); }
  if (getenv("VERBOSE")) { printf("%s\n", c->log_json().c_str()); for (auto &x : h.asked) printf("  %s %d\n", x.first.c_str(), x.second / days); }
}
