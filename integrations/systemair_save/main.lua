local host, unit = kopplo.setting("address"):gsub("%s", ""), math.tointeger(kopplo.setting("unit"))
local function sensor(key, name, unit_, class) kopplo.entity{key = key, name = name, unit = unit_, class = class} end
sensor("outdoor", "Outdoor air", "°C", "temperature")
sensor("supply", "Supply air", "°C", "temperature")
sensor("extract", "Extract air", "°C", "temperature")
sensor("setpoint", "Set temperature", "°C", "temperature")
sensor("humidity", "Humidity in the extract air", "%", "humidity")
sensor("mode", "Mode")
sensor("supply_fan", "Supply fan", "%")
sensor("extract_fan", "Extract fan", "%")
sensor("recovery", "Heat recovery", "%")
sensor("filter_days", "Days until the filter change", "d", "duration")
kopplo.entity{key = "alarm", name = "Alarm", type = "binary_sensor", class = "problem"}
local MODE = {[0] = "Automatic", "Manual", "Crowded", "Refresh", "Fireplace", "Away", "Holiday", "Cooker hood", "Vacuum cleaner", "Input 1", "Input 2", "Input 3", "Pressure guard"}
local function int(d, i) return (string.unpack(">I2", d, (i or 0) * 2 + 1)) end
local function degrees(d, i) return string.unpack(">i2", d, (i or 0) * 2 + 1) / 10 end

-- Numbers from Systemair's list; the address on the wire is one less. A unit that lacks one
-- of them refuses only that question, and then it is not asked again.
local STEPS = {
  {12102, 2, function(d) kopplo.update("outdoor", degrees(d)) kopplo.update("supply", degrees(d, 1)) end},
  {12544, 1, function(d) kopplo.update("extract", degrees(d)) end},
  {12136, 1, function(d) kopplo.update("humidity", int(d)) end},
  {1161, 1, function(d) kopplo.update("mode", MODE[int(d)]) end},
  {14001, 2, function(d) kopplo.update("supply_fan", int(d)) kopplo.update("extract_fan", int(d, 1)) end},
  {14103, 1, function(d) kopplo.update("recovery", int(d)) end},
  {7005, 2, function(d) kopplo.update("filter_days", (int(d) + int(d, 1) * 65536) // 86400) end},
  {15901, 3, function(d) kopplo.update("alarm", int(d) + int(d, 1) + int(d, 2) > 0) end},
  {2001, 1, function(d) kopplo.update("setpoint", degrees(d)) end, holding = true},
}
local ALL = {"outdoor", "supply", "extract", "setpoint", "humidity", "mode", "supply_fan", "extract_fan", "recovery", "filter_days", "alarm"}
local busy, fails = false, 0

local function step(i, answered)
  local s = STEPS[i]
  local function failed(why)
    busy, fails = false, fails + 1
    if fails < 3 then return end
    kopplo.status("No contact with the ventilation unit: %s", why)
    for _, k in ipairs(ALL) do kopplo.update(k, nil) end
  end
  if not s then
    if not answered then return failed("no values") end
    busy, fails = false, 0
    return kopplo.status()
  end
  if s.missing then return step(i + 1, answered) end
  kopplo.modbus({host = host, unit = unit, start = s[1] - 1, count = s[2], input = not s.holding, timeout = 8}, function(res)
    if not res.data and not res.exception then return failed(res.error) end
    if res.data then s[3](res.data) end
    s.missing = res.exception == 2 or res.exception == 3      -- the others pass by themselves
    step(i + 1, answered or res.data)
  end)
end
local function poll()
  if busy then return end
  busy = true
  step(1)
end
kopplo.after(1, poll)
kopplo.every(kopplo.setting("interval"), poll)
