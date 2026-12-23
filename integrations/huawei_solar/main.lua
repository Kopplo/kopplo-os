-- One Modbus client only: the SDongle serves a single connection, so everything goes through one
-- connection that stays open, one question at a time.
local host = kopplo.setting("address"):match("^%s*(.-)%s*$")
local unit = kopplo.setting("unit")

local function sensor(key, name, unit_, class) kopplo.entity{key = key, name = name, unit = unit_, class = class} end
sensor("solar_power", "Solar power", "W", "power")
sensor("inverter_power", "Inverter power", "W", "power")
sensor("house_power", "House consumption", "W", "power")
sensor("grid_power", "Power from the grid (minus: sold)", "W", "power")
sensor("battery_level", "Battery level", "%", "battery")
sensor("battery_power", "Battery power (plus: charging)", "W", "power")
sensor("energy_today", "Solar energy today", "kWh", "energy")
sensor("energy_total", "Solar energy in total", "kWh", "energy")
sensor("bought_total", "Bought from the grid in total", "kWh", "energy")
sensor("sold_total", "Sold to the grid in total", "kWh", "energy")
sensor("battery_charged_today", "Battery charged today", "kWh", "energy")
sensor("battery_discharged_today", "Battery discharged today", "kWh", "energy")
sensor("status", "Inverter status")
sensor("battery_status", "Battery status")
sensor("inverter_temperature", "Inverter temperature", "°C", "temperature")
sensor("grid_frequency", "Grid frequency", "Hz", "frequency")
for i = 1, 3 do sensor("grid_power_l" .. i, "Power from the grid, phase " .. i, "W", "power") end
for i = 1, 3 do sensor("grid_voltage_l" .. i, "Grid voltage, phase " .. i, "V", "voltage") end
for i = 1, 2 do sensor("string" .. i .. "_power", "Solar string " .. i, "W", "power") end

local STATUS = {[0x100] = "Starting", [0x200] = "On grid", [0x201] = "On grid, limited", [0x202] = "On grid, derated",
  [0x203] = "Off grid", [0x308] = "Idle, no sun", [0xA000] = "Idle, no sun"}
local BATTERY = {[0] = "Offline", "Standby", "Running", "Fault", "Sleeping"}
local MODE = {[0] = "Adaptive", "Fixed charge and discharge", "Maximise self-consumption", "Time of use (LG)", "Fully fed to grid", "Time of use", "External control"}

-- data starts at register `first`; r(32064, ">i4", 10) reads one value and divides it
local function reader(first, data)
  return function(at, kind, divide)
    return string.unpack(kind, data, (at - first) * 2 + 1) / (divide or 1)
  end
end
local function put(key, v) kopplo.update(key, v) end

local flipped = false          -- some meters are mounted the other way round
local ac, has_battery = 0, nil

local function status_text(code)
  code = code // 1 | 0
  if code <= 3 then return "Standby" end
  if STATUS[code] then return STATUS[code] end
  if code >= 0x300 and code <= 0x30F then return "Shut down" end
  return "Unknown"
end

-- What can be changed: the same settings as in Home Assistant's Huawei Solar.
local start
local busy, fresh = false, false                        -- fresh: read the settings again in the next round
local function again()
  if busy then return kopplo.after(2, again) end
  fresh = true
  start()
end
local function write(what, list)
  local function one(i)
    if not list[i] then
      return kopplo.after(3, again)
    end
    kopplo.modbus({host = host, unit = unit, start = list[i][1], write = {table.unpack(list[i], 2)}, timeout = 10, settle = 1, pause = 100}, function(res)
      if res.data then return kopplo.after(0.1, function() one(i + 1) end) end
      kopplo.log("The inverter did not accept the change", what, res.error)
      kopplo.after(3, again)
    end)
  end
  one(1)
end
local function wide(v) v = math.floor(v + 0.5) return v >> 16 & 0xFFFF, v & 0xFFFF end       -- 32 bits

local known, most = {}, {charge = 5000, discharge = 5000}
local forced = {power = 2000, minutes = 60}
local function number(key, name, unit_, class, min, max, step, on_set)
  if not known[key] then known[key] = true kopplo.entity{key = key, name = name, unit = unit_, class = class, type = "number", min = min, max = max, step = step, on_set = on_set} end
end
local function select(key, name, words, first, last, on_set)
  if known[key] then return end
  known[key] = true
  local options = {}
  for i = first, last do options[#options + 1] = words[i] end
  kopplo.entity{key = key, name = name, type = "select", options = options, on_set = function(to)
    for i = first, last do if words[i] == to then on_set(i) end end
  end}
end
local sell_watts = 0
local FORCE = {[0] = "No", "Charge", "Discharge"}
local SELL, SELL_CODE = {"No limit", "Sell nothing", "Up to a set power"}, {0, 5, 6}

local function battery_settings(r)
  select("battery_mode", "Battery mode", MODE, 0, 6, function(i) write("Battery mode", {{47086, i}}) end)
  number("battery_max_charge", "Highest charging power", "W", "power", 0, most.charge, 100, function(v) write("Highest charging power", {{47075, wide(v)}}) end)
  number("battery_max_discharge", "Highest discharging power", "W", "power", 0, most.discharge, 100, function(v) write("Highest discharging power", {{47077, wide(v)}}) end)
  number("battery_full_at", "Stop charging at", "%", nil, 90, 100, 1, function(v) write("Stop charging at", {{47081, math.floor(v * 10 + 0.5)}}) end)
  number("battery_empty_at", "Stop discharging at", "%", nil, 0, 20, 1, function(v) write("Stop discharging at", {{47082, math.floor(v * 10 + 0.5)}}) end)
  number("grid_charge_until", "Charge from the grid until", "%", nil, 20, 100, 1, function(v) write("Charge from the grid until", {{47088, math.floor(v * 10 + 0.5)}}) end)
  if not known.grid_charge then
    known.grid_charge = true
    kopplo.entity{key = "grid_charge", name = "Charge from the grid", type = "switch", on_set = function(on) write("Charge from the grid", {{47087, on and 1 or 0}}) end}
  end
  number("force_power", "Force the battery, power", "W", "power", 0, math.max(most.charge, most.discharge), 100, function(v) forced.power = v kopplo.update("force_power", v) end)
  number("force_minutes", "Force the battery, minutes", "min", nil, 1, 1440, 1, function(v) forced.minutes = v kopplo.update("force_minutes", v) end)
  select("force", "Force the battery", FORCE, 0, 2, function(i)
    if i == 0 then return write("Force the battery", {{47100, 0}}) end
    local power = math.min(forced.power, i == 1 and most.charge or most.discharge)
    write("Force the battery", {{i == 1 and 47247 or 47249, wide(power)}, {47083, math.floor(forced.minutes)}, {47246, 0}, {47100, i}})
  end)
  put("force_power", forced.power)
  put("force_minutes", forced.minutes)
  put("battery_mode", MODE[r(47086, ">I2") // 1 | 0])
  put("battery_max_charge", math.min(most.charge, r(47075, ">I4")))
  put("battery_max_discharge", math.min(most.discharge, r(47077, ">I4")))
  put("battery_full_at", r(47081, ">I2", 10))
  put("battery_empty_at", r(47082, ">I2", 10))
  put("grid_charge", r(47087, ">I2") == 1)
  put("grid_charge_until", r(47088, ">I2", 10))
end

local blocks = {
  {start = 32064, count = 52, required = true, use = function(r)
    ac = r(32080, ">i4")
    put("solar_power", r(32064, ">i4"))
    put("inverter_power", ac)
    put("inverter_temperature", r(32087, ">i2", 10))
    put("status", status_text(r(32089, ">I2")))
    put("energy_total", r(32106, ">I4", 100))
    put("energy_today", r(32114, ">I4", 100))
  end},
  {start = 32016, count = 4, use = function(r)
    put("string1_power", r(32016, ">i2", 10) * r(32017, ">i2", 100))
    put("string2_power", r(32018, ">i2", 10) * r(32019, ">i2", 100))
  end},
  {start = 37100, count = 38, gone = {"grid_power", "house_power"}, use = function(r)
    local meter = r(37113, ">i4")                       -- plus is selling
    if not flipped and ac - meter < -300 then flipped = true
    elseif flipped and ac + meter < -300 then flipped = false end
    local sign = flipped and 1 or -1
    put("grid_power", sign * meter)
    put("house_power", math.max(0, ac + sign * meter))
    for i = 1, 3 do
      put("grid_voltage_l" .. i, r(37099 + 2 * i, ">i4", 10))
      put("grid_power_l" .. i, sign * r(37130 + 2 * i, ">i4"))
    end
    put("grid_frequency", r(37118, ">i2", 100))
    local sold, bought = math.abs(r(37119, ">i4", 100)), math.abs(r(37121, ">i4", 100))
    if flipped then sold, bought = bought, sold end
    put("sold_total", sold)
    put("bought_total", bought)
  end},
  {start = 37760, count = 28, battery = true, gone = {"battery_level", "battery_power", "battery_status"}, use = function(r)
    put("battery_level", r(37760, ">I2", 10))
    put("battery_status", BATTERY[r(37762, ">I2") // 1 | 0] or "Unknown")
    put("battery_power", r(37765, ">i4"))
    put("battery_charged_today", r(37784, ">I4", 100))
    put("battery_discharged_today", r(37786, ">I4", 100))
  end},
  {start = 37046, count = 4, battery = true, once = true, use = function(r)
    for i, k in ipairs{"charge", "discharge"} do
      local v = r(37044 + 2 * i, ">I4") // 1 | 0
      if v > 0 and v < 100000 then most[k] = v end
    end
  end},
  {start = 47075, count = 14, battery = true, every = 20, use = battery_settings},
  {start = 47100, count = 1, battery = true, every = 4, use = function(r)
    if known.force then put("force", FORCE[r(47100, ">I2") // 1 | 0]) end     -- not when the settings before it could not be read
  end},
  {start = 47415, count = 3, every = 20, use = function(r)
    local mode = r(47415, ">I2")
    sell_watts = math.max(0, r(47416, ">i4"))
    select("sell_limit", "Limit selling", SELL, 1, 3, function(i)
      write("Limit selling", i == 3 and {{47416, wide(sell_watts)}, {47415, 6}} or {{47415, SELL_CODE[i]}, {47416, 0, 0}})
    end)
    number("sell_limit_power", "Limit selling, highest power", "W", "power", 0, 50000, 100, function(v) write("Limit selling, highest power", {{47416, wide(v)}, {47415, 6}}) end)
    put("sell_limit", mode == 0 and SELL[1] or mode == 5 and SELL[2] or mode == 6 and SELL[3] or nil)
    put("sell_limit_power", sell_watts)
  end},
}

local round, failures = 0, 0

local function finish(err)
  busy = false
  if not err then
    failures = 0
    return kopplo.status()
  end
  failures = failures + 1
  if failures < 3 then return end                       -- the dongle now and then skips one
  for _, k in ipairs{"solar_power", "inverter_power", "house_power", "grid_power", "battery_level", "battery_power", "status", "battery_status"} do put(k, nil) end
  kopplo.status("The inverter does not answer: %s", err)
end

local function read(i, attempt)
  local b = blocks[i]
  if not b then fresh = false return finish() end
  if (b.battery and has_battery == false and round % 60 ~= 1) or (b.every and round % b.every ~= 1 and not fresh) or (b.once and b.done) then return read(i + 1, 1) end
  kopplo.modbus({host = host, unit = unit, start = b.start, count = b.count, timeout = 10, settle = 1, pause = 100}, function(res)
    if res.data then
      b.use(reader(b.start, res.data))
      b.done = true
      if b.start == 37760 then has_battery = true end
      return kopplo.after(0.05, function() read(i + 1, 1) end)
    end
    if res.exception == 6 and attempt < 4 then          -- busy
      return kopplo.after(1, function() read(i, attempt + 1) end)
    end
    if b.required or not res.exception then return finish(res.error) end
    if b.start == 37760 then has_battery = false end    -- this inverter has no battery, or no meter
    for _, k in ipairs(b.gone or {}) do put(k, nil) end
    kopplo.after(0.05, function() read(i + 1, 1) end)
  end)
end

start = function()
  if busy then return end
  busy, round = true, round + 1
  read(1, 1)
end
kopplo.after(2, start)
kopplo.every(kopplo.setting("interval"), start)
