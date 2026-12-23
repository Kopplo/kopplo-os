local host = kopplo.setting("address"):match("^%s*(.-)%s*$")
local real = kopplo.setting("real_temperature")

local function sensor(key, name, unit, class) kopplo.entity{key = key, name = name, unit = unit, class = class} end
-- register, key, name
local TEMPERATURES = {{1, "outdoor", "Outdoor air"}, {2, "supply", "Supply air"}, {3, "extract", "Extract air"},
  {4, "exhaust", "Exhaust air"}, {6, "exchanger", "After the heat exchanger"}, {7, "room", "Room"}}
for _, t in ipairs(TEMPERATURES) do sensor(t[2], t[3], "°C", "temperature") end
sensor("mode", "Mode")
sensor("supply_fan", "Supply fan", "%")
sensor("exhaust_fan", "Exhaust fan", "%")
sensor("recovery", "Heat recovery", "%")
sensor("heating", "Heating", "%")
sensor("cooling", "Cooling", "%")
sensor("filter_days", "Days until the filter change", "d", "duration")
kopplo.entity{key = "alarm", name = "Alarm", type = "binary_sensor", class = "problem"}

local correction, round, failures, busy = {}, 0, 0, false

-- What can be changed. It is read back right after.
local poll
local function change(what, start, value, bits)
  kopplo.modbus({host = host, start = start, write = {value}, bits = bits}, function(res)
    if not res.data then kopplo.log("The ventilation unit did not accept the change", what, res.error) end
    kopplo.after(2, function() poll() end)
  end)
end
local SWITCHES = {{"power", "Ventilation on"}, {"overpressure", "Overpressure"}, {"boost", "Boost"}, {"away", "Away"}}
for i, s in ipairs(SWITCHES) do kopplo.entity{key = s[1], name = s[2], type = "switch", on_set = function(on) change(s[2], i - 1, on and 1 or 0, "coil") end} end
kopplo.entity{key = "clear_alarms", name = "Clear the alarms", type = "button", on_set = function() change("Clear the alarms", 4, 1, "coil") end}
kopplo.entity{key = "filter_changed", name = "The filter is changed", type = "button", on_set = function() change("The filter is changed", 5, 1, "coil") end}
local shift = 0                                         -- how wrong the sensor is that the set temperature is about
kopplo.entity{key = "setpoint", name = "Set temperature", type = "number", unit = "°C", class = "temperature", min = 15, max = 30, step = 1,
  on_set = function(v) change("Set temperature", 1, math.floor(v + shift + 0.5)) end}

local function signed(v) return v >= 32768 and v - 65536 or v end
local function percent(v) return math.floor(math.min(255, math.abs(signed(v))) * 100 / 255 + 0.5) end

local function show(input, holding, coils, alarms)
  local function reg(data, i) return (string.unpack(">I2", data, i * 2 + 1)) end
  for _, t in ipairs(TEMPERATURES) do
    local v = signed(reg(input, t[1])) / 10
    if v < -60 or v > 120 or v == -0.1 and reg(input, t[1]) == 0xFFFF then v = nil end      -- no such sensor
    kopplo.update(t[2], v and v - (real and correction[t[1]] or 0))
  end
  local follows = reg(holding, 10)                      -- which sensor the set temperature is about
  local sensor_no = follows == 0 and 2 or (follows == 2 or follows == 4) and 7 or 3
  shift = real and correction[sensor_no] or 0
  kopplo.update("setpoint", reg(holding, 0) - shift)
  kopplo.update("supply_fan", math.min(100, reg(input, 24)))
  kopplo.update("exhaust_fan", math.min(100, reg(input, 25)))
  kopplo.update("heating", percent(reg(input, 28)))
  kopplo.update("recovery", percent(reg(input, 29)))
  kopplo.update("cooling", percent(reg(input, 30)))
  kopplo.update("filter_days", reg(input, 19))
  local c = coils:byte(1)
  for i, s in ipairs(SWITCHES) do kopplo.update(s[1], c & 1 << (i - 1) ~= 0) end
  kopplo.update("mode", c & 1 == 0 and "Off" or c & 4 ~= 0 and "Boost" or c & 8 ~= 0 and "Away" or c & 2 ~= 0 and "Overpressure" or "Normal")
  if alarms then
    local bits = alarms:byte(1) | alarms:byte(2) << 8
    kopplo.update("alarm", bits & 0xFF3B ~= 0)          -- the others only say what it is doing
  end
end

poll = function()
  if busy then return end
  busy, round = true, round + 1
  local got = {}
  local steps = {
    {kind = "input", start = 0, count = 34},
    {kind = "holding", start = 1, count = 11},
    {kind = "coil", start = 0, count = 4},
    {kind = "discrete", start = 9, count = 16, optional = true},
  }
  if real and round % 6 == 1 then table.insert(steps, 1, {kind = "holding", start = 80, count = 7, optional = true, calibration = true}) end
  local function step(i, attempt)
    local s = steps[i]
    if not s then
      busy, failures = false, 0
      kopplo.status()
      return show(got.input, got.holding, got.coil, got.discrete)
    end
    kopplo.modbus({host = host, start = s.start, count = s.count, input = s.kind == "input", bits = s.kind == "coil" and "coil" or s.kind == "discrete" and "input" or nil}, function(res)
      if res.data and s.calibration then
        for n = 1, 7 do correction[n] = signed(string.unpack(">I2", res.data, n * 2 - 1)) / 10 end
      elseif res.data then
        got[s.kind] = res.data
      elseif not (s.optional and res.exception) then
        if attempt == 1 then return kopplo.after(2, function() step(i, 2) end) end
        busy, failures = false, failures + 1
        if failures >= 2 then
          for _, t in ipairs(TEMPERATURES) do kopplo.update(t[2], nil) end
          kopplo.update("mode", nil)
          kopplo.status("The ventilation unit does not answer: %s", res.error)
        end
        return
      end
      kopplo.after(0.06, function() step(i + 1, 1) end)
    end)
  end
  step(1, 1)
end
kopplo.after(2, poll)
kopplo.every(kopplo.setting("interval"), poll)
