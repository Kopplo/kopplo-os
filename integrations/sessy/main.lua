--@use web
local host = "http://" .. trim(kopplo.setting("address"))
local headers = {Authorization = "Basic " .. kopplo.base64(trim(kopplo.setting("user")) .. ":" .. trim(kopplo.setting("password")))}
local STATE = {RUNNING_SAFE = "Running", STANDBY = "Standby", WAITING_FOR_SAFE_SITUATION = "Waiting", WAITING_IN_SAFE_SITUATION = "Waiting", WAIT_FOR_PERIPHERALS = "Waiting", ERROR = "Fault", INIT = "Starting", BATTERY_FULL = "Full", BATTERY_EMPTY = "Empty", DISCONNECT = "Disconnecting", RECONNECT = "Connecting",
  OVERRIDE_OVERFREQUENCY = "Grid frequency too high", OVERRIDE_UNDERFREQUENCY = "Grid frequency too low", OVERRIDE_BATTERY_UNDERVOLTAGE = "Battery too low"}
local HOW = {POWER_STRATEGY_NOM = "Follow the house", POWER_STRATEGY_ROI = "Follow the prices", POWER_STRATEGY_API = "Setpoint", POWER_STRATEGY_IDLE = "Rest", POWER_STRATEGY_ECO = "Eco"}
local again, how
again = poll{who = "The battery", url = host .. "/api/v1/power/status", headers = headers, use = function(d)
  if type(pick(d, "sessy.state_of_charge")) ~= "number" then return "not understood" end
  show_all(d, {
    {"sessy.state_of_charge", "battery", "Battery", "%", "battery", 100},
    {"sessy.power", "battery_power", "Power from the battery", "W", "power"},
    {"sessy.system_state", "status", "Status", nil, nil, function(x) x = tostring(x):gsub("^SYSTEM_STATE_", "") return STATE[x] or x end},
    {"sessy.power_setpoint", "setpoint", "Setpoint", "W", "power", type = "number", min = -2200, max = 1700, step = 50, on_set = function(x) order({url = host .. "/api/v1/power/setpoint", headers = headers, json = {setpoint = math.floor(x)}}, "Setpoint", again) end},
    {"renewable_energy_phase1.power", "solar_1", "Solar power, phase 1", "W", "power"}, {"renewable_energy_phase2.power", "solar_2", "Solar power, phase 2", "W", "power"}, {"renewable_energy_phase3.power", "solar_3", "Solar power, phase 3", "W", "power"},
  })
end}
how = poll{who = "The battery", url = host .. "/api/v1/power/active_strategy", headers = headers, every = 60, first = 3, keys = {strategy = true}, use = function(d)
  if not d.strategy then return "not understood" end
  show("strategy", HOW[d.strategy] or d.strategy, {name = "Strategy", type = "select", options = {"Follow the house", "Follow the prices", "Eco", "Setpoint", "Rest"}, on_set = function(x)
    for k, v in pairs(HOW) do if v == x then order({url = host .. "/api/v1/power/active_strategy", headers = headers, json = {strategy = k}}, "Strategy", how) end end
  end})
end}
