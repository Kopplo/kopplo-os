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
sensor("battery_mode", "Battery mode")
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
  {start = 47086, count = 1, battery = true, every = 20, use = function(r)
    put("battery_mode", MODE[r(47086, ">I2") // 1 | 0] or "Unknown")
  end},
}

local round, failures, busy = 0, 0, false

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
  if not b then return finish() end
  if (b.battery and has_battery == false and round % 60 ~= 1) or (b.every and round % b.every ~= 1) then return read(i + 1, 1) end
  kopplo.modbus({host = host, unit = unit, start = b.start, count = b.count, timeout = 10, settle = 1}, function(res)
    if res.data then
      b.use(reader(b.start, res.data))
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

local function start()
  if busy then return end
  busy, round = true, round + 1
  read(1, 1)
end
kopplo.after(2, start)
kopplo.every(kopplo.setting("interval"), start)
