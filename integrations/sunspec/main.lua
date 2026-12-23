-- A SunSpec device has a list: "SunS", then blocks with a number (the model), a length and the values in a fixed order.
-- Places are counted from the model's own number, as in https://github.com/sunspec/models
local EVERY = 15
local units = {}
for u in (kopplo.setting("units") or "1"):gmatch("%d+") do
  if tonumber(u) <= 255 and #units < 4 then units[#units + 1] = {unit = tonumber(u)} end
end

-- place, kind, place of its scale, key, name, unit, class
local INVERTER = {{14, "i", 15, "power", "Power", "W", "power"}, {24, "acc", 26, "energy", "Energy", "kWh", "energy"}, {2, "u", 6, "current", "Current", "A", "current"},
  {10, "u", 13, "voltage_l1", "Voltage L1", "V", "voltage"}, {11, "u", 13, "voltage_l2", "Voltage L2", "V", "voltage"}, {12, "u", 13, "voltage_l3", "Voltage L3", "V", "voltage"},
  {16, "u", 17, "frequency", "Frequency", "Hz", "frequency"}, {31, "i", 32, "dc_power", "Solar power", "W", "power"}, {29, "u", 30, "dc_voltage", "Solar voltage", "V", "voltage"},
  {33, "i", 37, "temperature", "Temperature", "°C", "temperature"}, {38, "state", nil, "state", "State"}}
local INVERTER_FLOAT = {{22, "f", nil, "power", "Power", "W", "power"}, {32, "facc", nil, "energy", "Energy", "kWh", "energy"}, {2, "f", nil, "current", "Current", "A", "current"},
  {16, "f", nil, "voltage_l1", "Voltage L1", "V", "voltage"}, {18, "f", nil, "voltage_l2", "Voltage L2", "V", "voltage"}, {20, "f", nil, "voltage_l3", "Voltage L3", "V", "voltage"},
  {24, "f", nil, "frequency", "Frequency", "Hz", "frequency"}, {38, "f", nil, "dc_power", "Solar power", "W", "power"}, {36, "f", nil, "dc_voltage", "Solar voltage", "V", "voltage"},
  {40, "f", nil, "temperature", "Temperature", "°C", "temperature"}, {48, "state", nil, "state", "State"}}
local METER = {{18, "i", 22, "meter_power", "Meter power", "W", "power"}, {19, "i", 22, "meter_power_l1", "Meter power L1", "W", "power"}, {20, "i", 22, "meter_power_l2", "Meter power L2", "W", "power"}, {21, "i", 22, "meter_power_l3", "Meter power L3", "W", "power"},
  {38, "acc", 54, "meter_exported", "Exported", "kWh", "energy"}, {46, "acc", 54, "meter_imported", "Imported", "kWh", "energy"}}
local METER_FLOAT = {{28, "f", nil, "meter_power", "Meter power", "W", "power"}, {30, "f", nil, "meter_power_l1", "Meter power L1", "W", "power"}, {32, "f", nil, "meter_power_l2", "Meter power L2", "W", "power"}, {34, "f", nil, "meter_power_l3", "Meter power L3", "W", "power"},
  {60, "facc", nil, "meter_exported", "Exported", "kWh", "energy"}, {68, "facc", nil, "meter_imported", "Imported", "kWh", "energy"}}
local BATTERY = {{8, "u", 22, "battery", "Battery", "%", "battery"}, {11, "charge", nil, "battery_state", "Battery state"}}
local MODELS = {[124] = {BATTERY, 26}}
for _, m in ipairs{101, 102, 103} do MODELS[m] = {INVERTER, 40} MODELS[m + 10] = {INVERTER_FLOAT, 50} end
for _, m in ipairs{201, 202, 203, 204} do MODELS[m] = {METER, 55} MODELS[m + 10] = {METER_FLOAT, 70} end
local STATES = {"Off", "Sleeping", "Starting", "Producing", "Limited", "Shutting down", "Fault", "Standby"}
local CHARGE = {"Off", "Empty", "Discharging", "Charging", "Full", "Holding", "Testing"}

local function raw(data, at, format) if #data >= at * 2 + string.packsize(format) then return (string.unpack(format, data, at * 2 + 1)) end end
local function scaled(v, scale)
  if not v or not scale or scale < -10 or scale > 10 then return nil end
  return scale < 0 and v / 10 ^ -scale or v * 10 ^ scale
end
-- nil: the device does not have this value
local function value(data, x)
  local at, kind = x[1], x[2]
  if kind == "f" or kind == "facc" then
    local v = raw(data, at, ">f")
    if not v or v ~= v or v == math.huge or v == -math.huge then return nil end
    if kind == "facc" then return v > 0 and tonumber(string.format("%.3f", v / 1000)) or nil end
    return tonumber(string.format("%.6g", v))
  end
  local u = raw(data, at, ">I2")
  if kind == "state" then return STATES[u] elseif kind == "charge" then return CHARGE[u] end
  local scale = raw(data, x[3], ">i2")
  if kind == "acc" then
    local v = raw(data, at, ">I4")
    v = v ~= 0 and v ~= 0xFFFFFFFF and scaled(v, scale)
    return v and v / 1000 or nil
  end
  if u == (kind == "i" and 0x8000 or 0xFFFF) then return nil end
  return scaled(kind == "i" and raw(data, at, ">i2") or u, scale)
end
local function text(data, at, words) return (data:sub(at * 2 + 1, (at + words) * 2):gsub("%z.*", ""):gsub("[^ -~]", ""):match("^%s*(.-)%s*$")) end

local declared = {}                                      -- also after the device has been looked at again
local function show(b, key, name, unit, class, v)
  local k = b.device.id .. "_" .. (b.nth > 1 and b.nth .. "_" or "") .. key
  if not b.known[key] then
    if v == nil then return end                         -- declared when there is something to show
    b.known[key] = true
    if not declared[k] then kopplo.entity{key = k, name = name .. (b.nth > 1 and " " .. b.nth or ""), unit = unit, class = class, device = b.device} end
    declared[k] = true
  end
  kopplo.update(k, v)
end
local function strings(b, data)                         -- model 160: each string of panels
  local n = math.min(raw(data, 8, ">I2") or 0, 5)
  for i = 1, n do
    local at = 10 + (i - 1) * 20
    local w = raw(data, at + 11, ">I2")
    show(b, "string_" .. i, "String " .. i, "W", "power", w and w ~= 0xFFFF and scaled(w, raw(data, 4, ">i2")) or nil)
  end
end

local function ask(d, start, count, fn)
  kopplo.modbus({host = kopplo.setting("address"), port = math.floor(kopplo.setting("port")), unit = d.unit, start = start, count = count}, function(res)
    if res.data and #res.data >= count * 2 then fn(res.data) else fn(nil, res.error or "unexpected answer", res.exception) end
  end)
end
local function report()
  for _, d in ipairs(units) do if d.problem then return kopplo.status(d.problem) end end
  kopplo.status()
end
local function failed(d, why)
  d.failures, d.busy = (d.failures or 0) + 1, false
  if d.failures < 3 and d.blocks then return end
  d.problem = why
  report()
  for _, b in ipairs(d.blocks or {}) do for key in pairs(b.known) do show(b, key, nil, nil, nil, nil) end end
end

-- What the device consists of. Asked once, and again when it has been away for long.
local function look(d, done)
  local blocks, device, seen, count = {}, nil, {}, 0
  local function walk(at)
    ask(d, at, 2, function(data, why)
      if not data then return failed(d, "The inverter does not answer") end
      local model, length = string.unpack(">I2I2", data)
      count = count + 1
      if model == 0xFFFF or length == 0 or count > 40 then
        if #blocks == 0 then return failed(d, "Nothing in this device that can be read") end
        d.blocks = blocks
        return done()
      end
      local function on() walk(at + 2 + length) end
      if model == 1 then
        ask(d, at, math.min(66, length + 2), function(c)
          if not c then return failed(d, "The inverter does not answer") end
          local serial = text(c, 50, 16)
          local id = (serial ~= "" and serial or "unit" .. d.unit):lower():gsub("[^%w]", "")
          id = "s" .. id:sub(-10)
          local n = 1
          while seen[id .. (n > 1 and "_" .. n or "")] do n = n + 1 end
          id = id .. (n > 1 and "_" .. n or "")
          seen[id] = {}
          device = {id = id, name = text(c, 2, 16) .. " " .. text(c, 18, 16), model = text(c, 18, 16)}
          on()
        end)
      elseif device and (MODELS[model] or model == 160) then
        local kind = model == 160 and 160 or MODELS[model][1]
        seen[device.id][kind] = (seen[device.id][kind] or 0) + 1
        blocks[#blocks + 1] = {at = at, model = model, count = math.min(model == 160 and 110 or MODELS[model][2], length + 2), device = device, nth = seen[device.id][kind], known = {}}
        on()
      else on() end
    end)
  end
  local places = {40000, 50000, 0}
  local function begin(i)
    ask(d, places[i], 2, function(data, why, exception)
      if data == "SunS" then return walk(places[i] + 2) end
      if not data and not exception then return failed(d, "The inverter does not answer") end
      if places[i + 1] then return begin(i + 1) end
      failed(d, "This device does not follow SunSpec, or SunSpec is switched off in it")
    end)
  end
  begin(1)
end

local function read(d)
  local function block(i)
    local b = d.blocks[i]
    if not b then
      d.failures, d.problem, d.busy = 0, nil, false
      return report()
    end
    ask(d, b.at, b.count, function(data, why, exception)
      if not data then return failed(d, "The inverter does not answer") end
      if raw(data, 0, ">I2") ~= b.model then d.blocks = nil return failed(d, "The inverter does not answer") end      -- it has been changed
      if b.model == 160 then strings(b, data)
      else for _, x in ipairs(MODELS[b.model][1]) do show(b, x[4], x[5], x[6], x[7], value(data, x)) end end
      block(i + 1)
    end)
  end
  block(1)
end

local rounds = 0
local function round()
  rounds = rounds + 1
  for _, d in ipairs(units) do
    local wait = math.min(20, (d.failures or 0) ^ 2)     -- after failures: less often, at most every five minutes
    if not d.busy and rounds >= (d.next or 0) then
      d.busy, d.next = true, rounds + 1 + (wait > 1 and wait or 0)
      if d.blocks then read(d) else look(d, function() read(d) end) end
    end
  end
end
kopplo.every(EVERY, round)
kopplo.after(1, round)
