-- Sensors that call out what they measure. Neighbours have them, too, so the owner chooses which are theirs.
local mine, any = {}, false
for a in (kopplo.setting("devices") or ""):lower():gmatch("[^,]+") do
  a = a:gsub("[^%x]", "")
  if #a == 12 then mine[a], any = true, true end
end
local seen, order, known, held, quiet = {}, {}, {}, {}, nil

local SENSOR = {temperature = {"Temperature", "°C", "temperature"}, humidity = {"Humidity", "%", "humidity"}, battery = {"Battery", "%", "battery"}, pressure = {"Pressure", "hPa", "pressure"},
  illuminance = {"Light", "lx", "illuminance"}, energy = {"Energy", "kWh", "energy"}, power = {"Power", "W", "power"}, voltage = {"Voltage", "V", "voltage"}, current = {"Current", "A", "current"},
  dew_point = {"Dew point", "°C", "temperature"}, co2 = {"Carbon dioxide", "ppm", "carbon_dioxide"}, pm25 = {"Particles 2.5", "µg/m³", "pm25"}, pm10 = {"Particles 10", "µg/m³", "pm10"}, tvoc = {"Volatile organic compounds", "µg/m³", "volatile_organic_compounds"},
  moisture = {"Moisture", "%", "moisture"}, count = {"Count"}, distance = {"Distance", "mm", "distance"}, rotation = {"Rotation", "°"}, duration = {"Duration", "s", "duration"}, gas = {"Gas", "m³", "gas"}, volume = {"Volume", "L", "volume"},
  water = {"Water", "L", "water"}, speed = {"Speed", "m/s", "wind_speed"}, uv = {"UV index"}, weight = {"Weight", "kg", "weight"}, button = {"Button"}, presses = {"Presses"}, dimmer = {"Turned"}}
local BINARY = {on = {"State"}, opening = {"Open", "opening"}, power_on = {"Power on", "power"}, battery_low = {"Battery low", "battery"}, door = {"Door", "door"}, garage = {"Garage door", "garage_door"}, lock = {"Unlocked", "lock"}, wet = {"Water leak", "moisture"},
  motion = {"Motion", "motion"}, occupancy = {"Occupancy", "occupancy"}, presence = {"Presence", "presence"}, smoke = {"Smoke", "smoke"}, window = {"Window", "window"}, vibration = {"Vibration", "vibration"}, tamper = {"Opened by force", "tamper"},
  gas_alarm = {"Gas alarm", "gas"}, co = {"Carbon monoxide", "carbon_monoxide"}, problem = {"Problem", "problem"}, cold = {"Cold", "cold"}, heat = {"Heat", "heat"}, light = {"Light seen", "light"}, moving = {"Moving", "moving"}, plug = {"Plugged in", "plug"}, running = {"Running", "running"}, sound = {"Sound", "sound"}, safety = {"Unsafe", "safety"}, charging = {"Charging", "battery_charging"}, connected = {"Connected", "connectivity"}}

-- ------------------------------------------------ BTHome 2: a number for the kind, then the value, the smallest byte first
local BT = {[0x01] = {"battery", "B"}, [0x02] = {"temperature", "<i2", .01}, [0x03] = {"humidity", "<I2", .01}, [0x04] = {"pressure", "<I3", .01}, [0x05] = {"illuminance", "<I3", .01}, [0x06] = {"weight", "<I2", .01}, [0x07] = {nil, "<I2"},
  [0x08] = {"dew_point", "<i2", .01}, [0x09] = {"count", "B"}, [0x0A] = {"energy", "<I3", .001}, [0x0B] = {"power", "<I3", .01}, [0x0C] = {"voltage", "<I2", .001}, [0x0D] = {"pm25", "<I2"}, [0x0E] = {"pm10", "<I2"}, [0x12] = {"co2", "<I2"}, [0x13] = {"tvoc", "<I2"}, [0x14] = {"moisture", "<I2", .01},
  [0x2E] = {"humidity", "B"}, [0x2F] = {"moisture", "B"}, [0x3D] = {"count", "<I2"}, [0x3E] = {"count", "<I4"}, [0x3F] = {"rotation", "<i2", .1}, [0x40] = {"distance", "<I2"}, [0x41] = {"distance", "<I2", 100}, [0x42] = {"duration", "<I3", .001}, [0x43] = {"current", "<I2", .001}, [0x44] = {"speed", "<I2", .01},
  [0x45] = {"temperature", "<i2", .1}, [0x46] = {"uv", "B", .1}, [0x47] = {"volume", "<I2", .1}, [0x48] = {"volume", "<I2", .001}, [0x49] = {nil, "<I2"}, [0x4A] = {"voltage", "<I2", .1}, [0x4B] = {"gas", "<I3", .001}, [0x4C] = {"gas", "<I4", .001}, [0x4D] = {"energy", "<I4", .001}, [0x4E] = {"volume", "<I4", .001}, [0x4F] = {"water", "<I4", .001},
  [0x50] = {nil, "<I4"}, [0x51] = {nil, "<I2"}, [0x52] = {nil, "<I2"}, [0x55] = {"volume", "<I4", .001}, [0x57] = {"temperature", "b"}, [0x58] = {"temperature", "b", .35}, [0x59] = {"count", "b"}, [0x5A] = {"count", "<i2"}, [0x5B] = {"count", "<i4"}, [0x5C] = {"power", "<i4", .01}, [0x5D] = {"current", "<i2", .001}, [0xF0] = {nil, "<I2"}, [0xF1] = {nil, "<I4"}, [0xF2] = {nil, "<I3"}}
local BT_BINARY = {[0x0F] = "on", [0x10] = "power_on", [0x11] = "opening", [0x15] = "battery_low", [0x16] = "charging", [0x17] = "co", [0x18] = "cold", [0x19] = "connected", [0x1A] = "door", [0x1B] = "garage", [0x1C] = "gas_alarm", [0x1D] = "heat", [0x1E] = "light", [0x1F] = "lock", [0x20] = "wet", [0x21] = "motion",
  [0x22] = "moving", [0x23] = "occupancy", [0x24] = "plug", [0x25] = "presence", [0x26] = "problem", [0x27] = "running", [0x28] = "safety", [0x29] = "smoke", [0x2A] = "sound", [0x2B] = "tamper", [0x2C] = "vibration", [0x2D] = "window"}
local PRESS = {"Press", "Double press", "Triple press", "Long press", "Long double press", "Long triple press"}
PRESS[0x80] = "Held"

local function bthome(d)
  local info = d:byte(1)
  if not info or info >> 5 ~= 2 then return nil end
  if info & 1 == 1 then return {}, "encrypted" end
  local v, at, nth, buttons, packet = {}, 2, {}, 0, nil
  while at <= #d do
    local id = d:byte(at)
    at = at + 1
    if id == 0 then packet, at = d:byte(at), at + 1
    elseif id == 0x3A then
      buttons = buttons + 1
      local p = PRESS[d:byte(at)]
      if p then v[#v + 1] = {"button", p, buttons} end
      at = at + 1
    elseif id == 0x3C then
      local way, steps = d:byte(at), d:byte(at + 1)
      if steps and way and way > 0 then v[#v + 1] = {"dimmer", (way == 1 and "Left " or "Right ") .. steps, 1} end
      at = at + 2
    elseif BT_BINARY[id] then
      local b = d:byte(at)
      if b then v[#v + 1] = {BT_BINARY[id], b == 1, 1, true} end
      at = at + 1
    elseif id == 0x53 or id == 0x54 then at = at + 1 + (d:byte(at) or 0)      -- a text
    else
      local k = BT[id]
      if not k then break end                           -- the length of an unknown one is not known
      local size = string.packsize(k[2])
      if at + size - 1 > #d then break end
      local x = string.unpack(k[2], d, at)
      at = at + size
      if k[1] then
        nth[k[1]] = (nth[k[1]] or 0) + 1
        if k[3] then x = math.floor(x * k[3] * 10000 + 0.5) / 10000 end
        v[#v + 1] = {k[1], x, nth[k[1]]}
      end
    end
  end
  return v, nil, packet
end

local function degrees(x) return math.floor(x * 100 + 0.5) / 100 end
local function ruuvi(d)                                 -- format 5
  if d:byte(1) ~= 5 or #d < 18 then return nil end
  local t, h, p, _, _, _, power = string.unpack(">i2I2I2i2i2i2I2", d, 2)
  local v = {}
  if t ~= -32768 then v[#v + 1] = {"temperature", degrees(t * 0.005), 1} end
  if h ~= 0xFFFF then v[#v + 1] = {"humidity", degrees(h * 0.0025), 1} end
  if p ~= 0xFFFF then v[#v + 1] = {"pressure", (p + 50000) / 100, 1} end
  if power >> 5 ~= 2047 then v[#v + 1] = {"voltage", ((power >> 5) + 1600) / 1000, 1} end
  return v
end
local function govee(d)                                 -- H5072, H5075, H5100 and their relatives: both in one number of 24 bits
  local at = #d == 6 and 2 or #d == 8 and 3 or nil      -- after the maker's number
  if not at or #d == 8 and d:sub(1, 2) ~= "\1\1" then return nil end
  local n, battery = string.unpack(">I3B", d, at)
  local below = n & 0x800000 > 0
  n = n & 0x7FFFFF
  local t = n // 1000 / 10
  if battery & 0x80 > 0 or t > 100 then return nil end
  return {{"temperature", below and -t or t, 1}, {"humidity", n % 1000 / 10, 1}, {"battery", battery & 0x7F, 1}}
end
local function atc(d)                                   -- Xiaomi thermometers with the free software of pvvx or ATC1441
  if #d == 15 then
    local t, h, mv, b = string.unpack("<i2I2I2B", d, 7)
    return {{"temperature", t / 100, 1}, {"humidity", h / 100, 1}, {"battery", b, 1}, {"voltage", mv / 1000, 1}}
  elseif #d == 13 then
    local t, h, b, mv = string.unpack(">i2BBI2", d, 7)
    return {{"temperature", t / 10, 1}, {"humidity", h, 1}, {"battery", b, 1}, {"voltage", mv / 1000, 1}}
  end
end
local function switchbot(d)                             -- the thermometers
  local kind = d:byte(1) & 0x7F
  if #d < 6 or kind ~= 0x54 and kind ~= 0x69 and kind ~= 0x77 then return nil end
  local t = (d:byte(5) & 0x7F) + (d:byte(4) & 0x0F) / 10
  if d:byte(5) & 0x80 == 0 then t = -t end
  return {{"temperature", t, 1}, {"humidity", d:byte(6) & 0x7F, 1}, {"battery", d:byte(3) & 0x7F, 1}}
end

-- ------------------------------------------------ what is shown
local function show(address, name, list)
  local device = {id = "b" .. address, name = name}
  for _, x in ipairs(list) do
    local kind, value, nth, binary = x[1], x[2], x[3], x[4]
    local about = (binary and BINARY or SENSOR)[kind]
    local key = "b" .. address .. "_" .. kind .. (nth > 1 and "_" .. nth or "")
    if not known[key] then
      known[key] = true
      kopplo.entity{key = key, name = about[1] .. (nth > 1 and " " .. nth or ""), type = binary and "binary_sensor" or "sensor", unit = not binary and about[2] or nil, class = binary and about[2] or about[3], device = device}
    end
    kopplo.update(key, value)
  end
end
local function brief(list)
  for _, x in ipairs(list) do
    if x[1] == "temperature" then return string.format("%.1f °C", x[2]) end
  end
  local x = list[1]
  return x and (x[4] and BINARY or SENSOR)[x[1]][1] or nil
end
local function offer()
  local list = {}
  for _, a in ipairs(order) do
    local s = seen[a]
    if not s.problem then list[#list + 1] = {a, s.name .. (s.brief and ", " .. s.brief or "") .. (s.rssi > -65 and ", close to the hub" or s.rssi < -85 and ", far away" or "")} end
  end
  for a in pairs(mine) do if not seen[a] then list[#list + 1] = {a, a .. ", not heard now"} end end
  kopplo.offer("devices", list)
end
local function report()
  if quiet then return kopplo.status("This hub does not hear Bluetooth. Use an ESPHome device as a bridge") end
  for a in pairs(mine) do
    local s = seen[a]
    if s and s.problem then return kopplo.status("%s is encrypted. Switch its encryption off, or use an ESPHome device as a bridge", s.name) end
  end
  if not any then
    if #order == 0 then return kopplo.status("Listening. A thermometer is heard within minutes, a door or a button when it is used") end
    return kopplo.status("%s devices heard. Choose yours in the settings", tostring(#order))
  end
  kopplo.status()
end

kopplo.bluetooth({services = {0xFCD2, 0x181A, 0xFD3D}, companies = {0x0499, 0xEC88, 0x0001}}, function(ad)
  if not ad then quiet = true return report() end
  quiet = nil
  local list, problem, packet
  local kind = "Bluetooth"
  if ad.service == 0xFCD2 then list, problem, packet = bthome(ad.data) kind = "BTHome"
  elseif ad.service == 0x181A then list = atc(ad.data) kind = "ATC"
  elseif ad.service == 0xFD3D then list = switchbot(ad.data) kind = "SwitchBot"
  elseif ad.company == 0x0499 then list = ruuvi(ad.data) kind = "Ruuvi"
  elseif ad.company == 0xEC88 or (ad.name or ""):find("^GV") then list = govee(ad.data) kind = "Govee" end
  if not list then return end
  local s = seen[ad.address]
  if not s then
    if #order >= 40 and not mine[ad.address] then return end
    s = {name = kind .. " " .. ad.address:sub(-4):upper()}
    seen[ad.address] = s
    order[#order + 1] = ad.address
  end
  if ad.name and ad.name:match("^[%g ]+$") then s.name = #ad.name > 3 and ad.name or s.name end
  local before = s.brief
  s.rssi, s.problem, s.brief, s.at = ad.rssi, problem, brief(list) or s.brief, kopplo.now()
  if not before or not s.offered then s.offered = true offer() end
  if mine[ad.address] then
    if packet and packet == s.packet then               -- the same call once more
      local rest = {}
      for _, x in ipairs(list) do if x[1] ~= "button" and x[1] ~= "dimmer" then rest[#rest + 1] = x end end
      list = rest
    elseif packet then
      for _, x in ipairs(list) do
        if x[1] == "button" then                        -- twice the same press is news, too: this number always changes
          held[ad.address] = (held[ad.address] or 0) + 1
          list[#list + 1] = {"presses", held[ad.address], 1}
          break
        end
      end
    end
    s.packet = packet or s.packet
    show(ad.address, s.name, list)
  end
  report()
end)
report()
offer()
-- A thermometer calls every few minutes, a door at least once in some hours.
kopplo.every(60, function()
  offer()
  local now = kopplo.now()
  if not now then return end
  for key in pairs(known) do
    local s = seen[key:sub(2, 13)]
    local steady = key:find("_temperature") or key:find("_humidity") or key:find("_pressure")
    if s and s.at and now - s.at > (steady and 3600 or 86400) then kopplo.update(key, nil) end
  end
end)
