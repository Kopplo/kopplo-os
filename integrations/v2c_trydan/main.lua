--@use web
local host = "http://" .. trim(kopplo.setting("address"))

local again
local function set(key, name) return function(v)
  if type(v) == "boolean" then v = v and 1 or 0 end
  order({url = host .. "/write/" .. key .. "=" .. math.floor(v)}, name, again)
end end
local function yes(x) return x == 1 end
local function switch(path, key, name) return {path, key, name, nil, nil, yes, type = "switch", on_set = set(path, name)} end
local function amps(path, key, name) return {path, key, name, "A", "current", type = "number", min = 6, max = 32, step = 1, on_set = set(path, name)} end
again = poll{who = "The charger", url = host .. "/RealTimeData", use = function(d)
  if type(d.ChargeState) ~= "number" then return "not understood" end
  show_all(d, {
    {"ChargeState", "status", "Status", nil, nil, {[0] = "No car", "Connected", "Charging", "Fault", "Fault", "Fault", "Ventilation needed"}},
    {"ChargePower", "power", "Charging power", "W", "power"},
    {"ChargeEnergy", "session", "Energy this time", "kWh", "energy"},
    {"ChargeTime", "session_time", "Charging time", "s", "duration"},
    {"HousePower", "house", "Power to the house", "W", "power"},
    {"FVPower", "solar", "Solar power", "W", "power"},
    {"BatteryPower", "battery_power", "Battery power", "W", "power"},
    amps("Intensity", "current", "Charging current"),
    amps("MinIntensity", "current_min", "Lowest current"),
    amps("MaxIntensity", "current_max", "Highest current"),
    switch("Paused", "paused", "Pause"), switch("Locked", "locked", "Lock"), switch("Timer", "timer", "Follow the timer"),
    switch("Dynamic", "dynamic", "Follow the house"), switch("PauseDynamic", "dynamic_paused", "Pause following the house"),
  })
end}
