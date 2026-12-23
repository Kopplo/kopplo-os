-- The S series answers one question at a time and has no block that every model fills,
-- so each value is asked for by itself. What a pump does not have is asked for again once an hour.
local host = kopplo.setting("address"):match("^%s*(.-)%s*$")
local PRIORITY = {[10] = "Off", [20] = "Hot water", [30] = "Heating", [40] = "Pool", [41] = "Pool 2", [50] = "Transfer", [60] = "Cooling"}

-- kind of register, address, key, name, unit, class, format, divide by
local LIST = {
  {"input", 1, "outdoor", "Outdoor temperature (BT1)", "°C", "temperature", ">i2", 10},
  {"input", 5, "supply", "Supply line (BT2)", "°C", "temperature", ">i2", 10},
  {"input", 7, "return_line", "Return line (BT3)", "°C", "temperature", ">i2", 10},
  {"input", 1017, "calculated_supply", "Calculated supply line", "°C", "temperature", ">i2", 10},
  {"input", 116, "room", "Room (BT50)", "°C", "temperature", ">i2", 10},
  {"input", 8, "hot_water_top", "Hot water, top (BT7)", "°C", "temperature", ">i2", 10},
  {"input", 9, "hot_water_charging", "Hot water, charging (BT6)", "°C", "temperature", ">i2", 10},
  {"input", 10, "brine_in", "Brine in (BT10)", "°C", "temperature", ">i2", 10},
  {"input", 11, "brine_out", "Brine out (BT11)", "°C", "temperature", ">i2", 10},
  {"input", 1028, "priority", "Works on", nil, nil, ">I2", PRIORITY},
  {"input", 1046, "compressor", "Compressor speed", "Hz", "frequency", ">I2", 10},
  {"input", 2166, "power", "Power used", "W", "power", "swap", 1},
  {"input", 1027, "additional_heat", "Additional heat", "kW", "power", ">i2", 100},
  {"input", 1975, "alarm", "Alarm number", nil, nil, ">i2", 1},
  {"holding", 18, "degree_minutes", "Degree minutes", nil, nil, ">i2", 10},
}
-- What can be changed. Shown when the pump has it: address, key, name, unit, class, format, divide by, lowest, highest, step
local CHANGE = {
  {30, "heating_offset", "Heating, offset", nil, nil, ">i2", 1, -10, 10, 1},
  {26, "heating_curve", "Heating curve", nil, nil, ">i2", 1, 0, 15, 1},
  {206, "room_target", "Room, set to", "°C", "temperature", ">i2", 10, 5, 30, 0.5},
  {56, "hot_water_demand", "Hot water demand", nil, nil, ">i2", {[0] = "Small", [1] = "Medium", [2] = "Large", [4] = "Smart control"}},
  {104, "ventilation", "Ventilation", nil, nil, ">I2", {[0] = "Normal", [1] = "Speed 1", [2] = "Speed 2", [3] = "Speed 3", [4] = "Speed 4"}},
  {2743, "operating_mode", "Operating mode", nil, nil, ">I2", {[0] = "Automatic", [1] = "Manual", [2] = "Additional heat only"}},
}
for _, v in ipairs(LIST) do kopplo.entity{key = v[3], name = v[4], unit = v[5], class = v[6]} end

local missing, round, failures, busy = {}, 0, 0, false
local declared = {}
for _, c in ipairs(CHANGE) do LIST[#LIST + 1] = {"holding", c[1], c[2], c[3], c[4], c[5], c[6], c[7], change = c} end

local function declare(v)
  local c, words = v.change, type(v[8]) == "table" and v[8]
  declared[v[3]] = true
  local options = {}
  for n = 0, 4 do if words and words[n] then options[#options + 1] = words[n] end end
  kopplo.entity{key = v[3], name = v[4], unit = v[5], class = v[6], type = words and "select" or "number", options = words and options or nil,
    min = c[8], max = c[9], step = c[10], on_set = function(to)
      local n = not words and math.floor(to * v[8] + 0.5) or nil
      for k, w in pairs(words or {}) do if w == to then n = k end end
      kopplo.modbus({host = host, start = v[2], write = {n}, many = true}, function(res)
        if res.data then kopplo.update(v[3], to)
        else kopplo.log("The heat pump did not accept the change", v[4], res.error) end
      end)
    end}
end

local function value(v, data)
  local n
  if v[7] == "swap" then                                -- 32 bits, low half first
    local low, high = string.unpack(">I2I2", data)
    n = high << 16 | low
    if n >= 0x80000000 then return nil end
  else
    n = string.unpack(v[7], data)
    if n == -32768 or n == 65535 and v[7] == ">I2" then return nil end      -- no sensor there
  end
  if type(v[8]) == "table" then return v[8][n] or "Unknown" end
  return n / v[8]
end

local function step(i, answered)
  local v = LIST[i]
  if not v then
    busy, failures = false, 0
    return kopplo.status(not answered and "The heat pump gives no values. Is Modbus TCP turned on in it?" or nil)
  end
  if missing[v[3]] and round % 60 ~= 1 then return step(i + 1, answered) end
  kopplo.modbus({host = host, start = v[2], count = v[7] == "swap" and 2 or 1, input = v[1] == "input"}, function(res)
    if not res.data and not res.exception then
      busy, failures = false, failures + 1
      if failures >= 2 then
        for _, x in ipairs(LIST) do if not x.change or declared[x[3]] then kopplo.update(x[3], nil) end end
        kopplo.status("The heat pump does not answer: %s", res.error)
      end
      return
    end
    missing[v[3]] = res.exception == 2 or res.exception == 3      -- the others pass by themselves
    if v.change and res.data and not declared[v[3]] then declare(v) end
    if not v.change or declared[v[3]] then kopplo.update(v[3], res.data and value(v, res.data)) end
    kopplo.after(0.05, function() step(i + 1, answered or res.data) end)
  end)
end

local function poll()
  if busy then return end
  busy, round = true, round + 1
  step(1, false)
end
kopplo.after(2, poll)
kopplo.every(kopplo.setting("interval"), poll)
