-- The meter sends a text every 1 to 10 seconds: "/" and its name, lines such as "1-0:1.7.0(00.543*kW)", "!" and a checksum.
-- The numbers in the lines are OBIS codes, the same in the Netherlands, Belgium, Luxembourg, Sweden and Finland.
local VALUES = {
  ["1.7.0"] = {"power", "Power from the grid", "kW", "power"}, ["2.7.0"] = {"power_out", "Power to the grid", "kW", "power"},
  ["1.8.0"] = {"energy", "Energy from the grid", "kWh", "energy"}, ["2.8.0"] = {"energy_out", "Energy to the grid", "kWh", "energy"},
  ["1.8.1"] = {"energy_1", "Energy from the grid, tariff 1", "kWh", "energy"}, ["1.8.2"] = {"energy_2", "Energy from the grid, tariff 2", "kWh", "energy"},
  ["2.8.1"] = {"energy_out_1", "Energy to the grid, tariff 1", "kWh", "energy"}, ["2.8.2"] = {"energy_out_2", "Energy to the grid, tariff 2", "kWh", "energy"},
}
for phase, code in ipairs{20, 40, 60} do
  VALUES[code + 1 .. ".7.0"] = {"power_l" .. phase, "Power L" .. phase, "kW", "power"}
  VALUES[code + 2 .. ".7.0"] = {"power_out_l" .. phase, "Power to the grid L" .. phase, "kW", "power"}
  VALUES[code + 11 .. ".7.0"] = {"current_l" .. phase, "Current L" .. phase, "A", "current"}
  VALUES[code + 12 .. ".7.0"] = {"voltage_l" .. phase, "Voltage L" .. phase, "V", "voltage"}
end
local UNITS = {W = {"kW", 0.001}, Wh = {"kWh", 0.001}}

local CRC = {}
for i = 0, 255 do
  local c = i
  for _ = 1, 8 do c = c & 1 > 0 and c >> 1 ~ 0xA001 or c >> 1 end
  CRC[i] = c
end
local function checksum(s)
  local c = 0
  for i = 1, #s do c = c >> 8 ~ CRC[(c ~ s:byte(i)) & 255] end
  return c
end

local link, buffer, failures, quiet, taken = nil, "", 0, 0, nil
local known, open = {}, nil
local function failed(why)
  if link then kopplo.disconnect(link) link = nil end
  failures = failures + 1
  if failures >= 2 then
    kopplo.status(why)
    for key in pairs(known) do kopplo.update(key, nil) end
  end
  kopplo.after(math.min(300, 5 * 2 ^ math.min(6, failures)), function() open() end)
end

local function show(key, name, unit, class, value)
  if not known[key] then
    known[key] = true
    kopplo.entity{key = key, name = name, unit = unit, class = class}
  end
  kopplo.update(key, value)
end
local function telegram(s)
  local any, gas = false, nil
  for line in s:gmatch("[^\r\n]+") do
    local medium, channel, code, rest = line:match("^(%d)%-(%d+):(%d+%.%d+%.%d+)(%(.*%))")
    local value, unit = (rest or ""):match("%(([%d%.]+)%*(%w+)%)$")
    value = tonumber(value)
    if value and medium == "1" and VALUES[code] then
      local v = VALUES[code]
      local other = UNITS[unit]
      if other then unit, value = other[1], value * other[2] end
      if unit == v[3] then show(v[1], v[2], v[3], v[4], value) any = true end
    elseif value and medium == "0" and unit == "m3" and (code == "24.2.1" or code == "24.2.3") then
      gas = gas or {}
      gas[#gas + 1] = {channel = channel, value = value}
    end
  end
  for _, g in ipairs(gas or {}) do                      -- gas and water look alike here: the kind of meter is on another line
    local kind = s:match("0%-" .. g.channel .. ":24%.1%.0%((%d+)%)")
    if kind == "003" then show("gas", "Gas", "m³", "gas", g.value) elseif kind == "007" then show("water", "Water", "m³", "water", g.value) end
  end
  return any
end

local function received(data)
  buffer = buffer .. data
  if #buffer > 8192 then buffer = "" return end         -- something else than a meter
  while true do
    local from = buffer:find("/", 1, true)
    if not from then buffer = "" return end
    local stop, last, sum = buffer:find("!(%x*)\r?\n", from)
    if not stop then return end
    local s = buffer:sub(from, stop)
    buffer = buffer:sub(last + 1)
    local now = kopplo.now()
    if sum ~= "" and tonumber(sum, 16) ~= checksum(s) then
      kopplo.log("a text with a wrong checksum")
    elseif not now or not taken or now - taken >= 5 or now < taken or quiet > 0 then      -- once every five seconds is enough
      if telegram(s) then
        taken, quiet, failures = now, 0, 0
        kopplo.status()
      end
    end
  end
end

open = function()
  buffer, quiet = "", 1
  link = kopplo.connect({host = kopplo.setting("address"), port = math.floor(kopplo.setting("port"))}, function(event, data)
    if event == "closed" then
      link = nil
      failed("No answer from the reader")
    elseif event == "data" then received(data) end
  end)
end
kopplo.every(30, function()
  if not link then return end
  quiet = quiet + 1
  if quiet > 3 then failed("The reader sends nothing from the meter") end
end)
open()
