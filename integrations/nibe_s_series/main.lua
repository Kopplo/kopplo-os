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
for _, v in ipairs(LIST) do kopplo.entity{key = v[3], name = v[4], unit = v[5], class = v[6]} end

local missing, round, failures, busy = {}, 0, 0, false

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
        for _, x in ipairs(LIST) do kopplo.update(x[3], nil) end
        kopplo.status("The heat pump does not answer: %s", res.error)
      end
      return
    end
    missing[v[3]] = not res.data
    kopplo.update(v[3], res.data and value(v, res.data))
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
