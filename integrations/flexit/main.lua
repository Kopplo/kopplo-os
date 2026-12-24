--@use wire
-- The unit speaks BACnet, the language of ventilation in larger houses: one packet asks for many values at once.
local AI, AO, AV, BV, MS, PI = 0, 1, 2, 5, 19, 48
local number = option("device") or 2
local w, echo, line = nil, 10, {}
local function object(t, i) return string.pack(">BI4", 0x0C, t << 22 | i) end
local function packet(id, service, body)
  local s = string.char(1, 4, 0, 4, id, service) .. body
  return string.pack(">BBI2", 0x81, 0x0A, #s + 4) .. s
end
-- What each value is called here, and where it lies. The combined units (EcoNordic) keep some of them elsewhere.
local AT = {comfort = {BV, 50, 13}, now = {MS, 361}, mode = {MS, 42, 13}, away_to = {AV, 1985}, home_to = {AV, 1994}, fire = {MS, 360}, fire_time = {PI, 270}, fire_left = {AV, 2038}, boost_left = {AV, 2031},
  outside = {AI, 1}, supply = {AI, 4}, supply_rpm = {AI, 5}, exhaust = {AI, 11}, extract_rpm = {AI, 12}, extract = {AI, 59}, room = {AI, 75}, humidity = {AI, 96}, supply_fan = {AO, 3}, extract_fan = {AO, 4}, wheel = {AO, 0}, recovery = {AV, 2023},
  heater = {BV, 445}, heater_power = {AV, 194}, filter_time = {AV, 285}, filter_every = {AV, 286}, filter = {BV, 522}, hood = {BV, 402, 13}, cooling = {BV, 478, 13},
  s_high = {AV, 1835}, s_home = {AV, 1836}, s_away = {AV, 1837}, s_fire = {AV, 1838}, s_hood = {AV, 1839}, e_high = {AV, 1840}, e_home = {AV, 1841}, e_away = {AV, 1842}, e_fire = {AV, 1843}, e_hood = {AV, 1844}}
local ECO = {fire = {MS, 358}, fire_left = {AV, 2036}, boost_left = {AV, 2029}, hood = {BV, 2, 13}, s_high = {AV, 20}, s_home = {AV, 19}, s_away = {AV, 18}, s_fire = {AV, 16}, s_hood = {AV, 15}, e_high = {AV, 14}, e_home = {AV, 13}, e_away = {AV, 12}, e_fire = {AV, 11}, e_hood = {AV, 10}}
local kind, ASK, WHO = nil, nil, {}
local function learn(text)
  kind = text
  if text:find("^80048") or text:find("^80050") then for k, v in pairs(ECO) do AT[k] = v end end
  local s = {}
  for k, v in pairs(AT) do
    if k ~= "fire" then s[#s + 1] = object(v[1], v[2]) .. "\x1E\x09\x55\x1F" WHO[v[1] << 22 | v[2]] = k end
  end
  ASK = table.concat(s)
end
local function write(key, value, name)
  local a = AT[key]
  local x = a[1] == AV and string.pack(">Bf", 0x44, value) or a[1] == BV and string.char(0x91, value) or value < 256 and string.char(0x21, value) or string.pack(">BI2", 0x22, value)
  echo = echo < 250 and echo + 1 or 11
  line[echo] = name
  if not w.send(packet(echo, 15, object(a[1], a[2]) .. "\x19\x55\x3E" .. x .. "\x3F" .. (a[3] and string.char(0x49, a[3]) or ""))) then return kopplo.log("The device did not accept the change", name, "no connection") end
  kopplo.after(2, w.again)
end
-- Goes through an answer to a question for many values: gives what stands there for each place.
local function values(s)
  local at, out, id = 1, {}, nil
  while at <= #s do
    local b = s:byte(at)
    if b == 0x0C and at + 5 <= #s then id, at = string.unpack(">I4", s, at + 1), at + 6
    elseif b == 0x29 then at = at + 2
    elseif b == 0x4E then
      local t = s:byte(at + 1) or 0
      local n, from = t & 7, at + 2
      if n == 5 then n = s:byte(from) or 0 from = from + 1 end
      local x = s:sub(from, from + n - 1)
      if #x == n and n > 0 then
        local tagged = t >> 4
        if tagged == 4 and n == 4 then x = string.unpack(">f", x) elseif tagged == 7 then x = x:sub(2) else x = n <= 4 and string.unpack(">I" .. n, x) or nil end
        if id and out[id] == nil then out[id] = x end
      end
      at = from + n + 1
    elseif b == 0x5E then
      local stop = s:find("\x5F", at + 5, true)
      if not stop then break end
      at = stop + 1
    else at = at + 1 end
  end
  return out
end
local function r1(x) return x and math.floor(x * 10 + 0.5) / 10 end
local MODES, STATE = {"Off", "Away", "Home", "High", "Fireplace"}, {"Off", "Away", "Home", "High", "Cooker hood", "Fireplace", "High for a while"}
local function use(v)
  local function t(key, name) if v[key] then show(key, r1(v[key]), {name = name, unit = "°C", class = "temperature"}) end end
  if v.extract == 0 then v.extract = nil end
  t("outside", "Outside air") t("supply", "Supply air") t("extract", "Extract air") t("exhaust", "Exhaust air") t("room", "Room temperature")
  local function p(key, name, class) if v[key] then show(key, r1(v[key]), {name = name, unit = "%", class = class}) end end
  if v.humidity ~= 0 then p("humidity", "Humidity of the extract air", "humidity") end
  p("supply_fan", "Supply fan") p("extract_fan", "Extract fan") p("wheel", "Heat exchanger") p("recovery", "Heat recovery")
  if v.supply_rpm then show("supply_rpm", math.floor(v.supply_rpm + 0.5), {name = "Supply fan speed", unit = "rpm"}) end
  if v.extract_rpm then show("extract_rpm", math.floor(v.extract_rpm + 0.5), {name = "Extract fan speed", unit = "rpm"}) end
  if v.heater_power then show("heater_power", math.floor(v.heater_power * 1000 + 0.5), {name = "Electric heater, power", unit = "W", class = "power"}) end
  if v.filter_time and v.filter_every then show("filter_left", math.floor((v.filter_every - v.filter_time) / 24 + 0.5), {name = "Days to filter change", unit = "d", class = "duration"}) end
  if v.filter then show("filter", v.filter == 1, {name = "Change the filter", type = "binary_sensor", class = "problem"}) end
  if v.fire_left then show("fire_left", math.floor(v.fire_left + 0.5), {name = "Fireplace mode, time left", unit = "min", class = "duration"}) end
  if v.boost_left then show("boost_left", math.floor(v.boost_left + 0.5), {name = "High for a while, time left", unit = "min", class = "duration"}) end
  show("state", STATE[v.now], {name = "State"})
  show("mode", STATE[v.now] and (v.now == 6 and "Fireplace" or v.now == 7 and "High" or v.now == 5 and "Home" or STATE[v.now]), {name = "Mode", type = "select", options = MODES, on_set = function(to)
    -- The same place in the unit both starts and stops the fireplace mode.
    if (to == "Fireplace") ~= (v.now == 6) then write("fire", 2, "Mode") end
    if to == "Fireplace" then return end
    if v.comfort == 0 and to ~= "Away" then write("comfort", 1, "Mode") end
    for i = 1, 4 do if MODES[i] == to then write("mode", i, "Mode") end end
  end})
  local function n(key, name, unit, class, lo, hi, step) if v[key] then show(key, r1(v[key]), {name = name, unit = unit, class = class, type = "number", min = lo, max = hi, step = step, on_set = function(x) write(key, AT[key][1] == PI and math.floor(x) or x, name) end}) end end
  n("home_to", "Set temperature at home", "°C", "temperature", 10, 30, 0.5)
  n("away_to", "Set temperature when away", "°C", "temperature", 10, 30, 0.5)
  n("fire_time", "Fireplace mode lasts", "min", "duration", 1, 360, 1)
  for _, x in ipairs{{"away", "away"}, {"home", "home"}, {"high", "high"}, {"hood", "cooker hood"}, {"fire", "fireplace"}} do
    n("s_" .. x[1], "Supply fan, " .. x[2], "%", nil, 30, 100, 1)
    n("e_" .. x[1], "Extract fan, " .. x[2], "%", nil, 30, 100, 1)
  end
  for _, x in ipairs{{"heater", "Electric heater"}, {"hood", "Cooker hood mode"}, {"cooling", "Free cooling allowed"}} do
    if v[x[1]] then show(x[1], v[x[1]] == 1, {name = x[2], type = "switch", on_set = function(to) write(x[1], to and 1 or 0, x[2]) end}) end
  end
end
w = wire{who = "The ventilation unit", host = trim(kopplo.setting("address")), port = 47808, udp = true, ask = function()
  if kind then w.send(packet(2, 14, ASK)) else w.send(packet(1, 14, object(8, number) .. "\x1E\x09\x4D\x09\x1C\x1F")) end
end, hear = function(s)
  if #s < 9 or s:byte(1) ~= 0x81 or s:byte(5) ~= 1 then return false end
  local what, id = s:byte(7) & 0xF0, s:byte(8)
  if what == 0x20 then line[id] = nil return end                    -- a change was accepted
  if what ~= 0x30 then
    if id == 1 then return "no unit with this device number" end
    if id == 2 then return "it refuses the question" end
    kopplo.log("The device did not accept the change", line[id] or "", "refused")
    line[id] = nil
    return
  end
  if id == 1 then
    -- The second text is the serial number; its first figures tell the kind.
    learn(s:match("80%d%d%d%d%-%d+") or "Nordic")
    kopplo.after(1, w.again)
  elseif id == 2 then
    local v, any = {}, false
    for place, x in pairs(values(s:sub(10))) do if WHO[place] then v[WHO[place]] = x any = true end end
    if not any then return "not understood" end
    use(v)
  end
end}
