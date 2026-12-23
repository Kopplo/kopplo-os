--@use web
local host = "http://" .. trim(kopplo.setting("address"))
if not host:match(":%d+$") then host = host .. ":8080/servlet" end          -- before version 1.3: address:2222
local base = host .. "/rest/chargebox/"
local CONNECTOR = {NOT_CONNECTED = "No car", CONNECTED = "Connected", CHARGING = "Charging", CHARGING_PAUSED = "Paused", CHARGING_FINISHED = "Finished", CHARGING_CANCELLED = "Stopped", CHANGING = "Changing", DISABLED = "Off",
  SEARCH_COMM = "Starting", INITIALIZATION = "Starting", REMOTE_DISABLED = "Stopped from outside", RCD_FAULT = "Fault: leakage", OVERHEAT = "Too hot", CRITICAL_TEMPERATURE = "Too hot", CABLE_FAULT = "Fault: cable", LOCK_FAULT = "Fault: lock",
  CONTACTOR_FAULT = "Fault: contactor", VENT_FAULT = "Fault: ventilation", DC_ERROR = "Fault: direct current", UNAVAILABLE = "Unavailable", UNKNOWN = "Unknown"}
local MODE = {ALWAYS_ON = "On", ALWAYS_OFF = "Off", SCHEMA = "Timetable"}
local again
-- The limit belongs to the wallbox's own timetable: all day, every day. The rest of its settings goes back as it came.
local function limit(x)
  request({url = base .. "config"}, function(d, res)
    if not d then return kopplo.log("The device did not accept the change", "Highest current", res.error or "HTTP " .. res.status) end
    d.reducedIntervalsEnabled = true
    d.reducedCurrentIntervals = {{chargeLimit = math.floor(x), schemaId = 1, start = "00:00:00", stop = "24:00:00", weekday = 8}}
    order({url = base .. "currentlimit", json = d}, "Highest current", again)
  end)
end
local function charger(d, p, n)
  show_all(d, {
    {"connector", p .. "status", n .. "Status", nil, nil, CONNECTOR},
    {"currentChargingPower", p .. "power", n .. "Charging power", "W", "power"},
    {"currentChargingCurrent", p .. "current", n .. "Charging current", "A", "current", function(x) return x >= 100 and x / 1000 or x end},
    {"accSessionEnergy", p .. "session", n .. "Energy this time", "kWh", "energy", 0.001},
    {"latestReading", p .. "energy", n .. "Energy in total", "kWh", "energy", 0.001},
    {"currentTemperature", p .. "temperature", n .. "Temperature", "°C", "temperature"},
  })
end
again = poll{who = "The wallbox", url = base .. "status", use = function(d)
  if not d.connector and not d.mainCharger then return "not understood" end
  charger(d.connector and d or d.mainCharger, "", "")
  if type(d.twinCharger) == "table" and d.twinCharger.connector then charger(d.twinCharger, "twin_", "Second outlet: ") end
  show("mode", MODE[d.mode], {name = "Mode", type = "select", options = {"On", "Off", "Timetable"}, on_set = function(x)
    for k, v in pairs(MODE) do if v == x then order({url = base .. "mode/" .. k, method = "POST"}, "Mode", again) end end
  end})
  show("limit", d.currentLimit, {name = "Highest current", unit = "A", class = "current", type = "number", min = 6, max = d.factoryCurrentLimit or 32, step = 1, on_set = limit})
end}
