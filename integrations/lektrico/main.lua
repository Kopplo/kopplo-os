--@use web
local host = "http://" .. trim(kopplo.setting("address"))

local STATE = {A = "No car", B = "Connected", B_AUTH = "Waiting for approval", B_PAUSE = "Paused", B_SCHEDULER = "Paused by the timetable", C = "Charging", D = "Charging", E = "Fault", F = "Fault", OTA = "Updating", LOCKED = "Locked"}
local again, id = nil, 1
again = poll{who = "The charger", url = host .. "/rpc/charger_info.get", use = function(d)
  if not d.charger_state then return "not understood" end
  show("status", STATE[d.extended_charger_state] or STATE[d.charger_state] or d.charger_state, {name = "Status"})
  show_all(d, {
    {"instant_power", "power", "Charging power", "W", "power"},
    {"session_energy", "session", "Energy this time", "kWh", "energy", 0.001},
    {"total_charged_energy", "energy", "Energy in total", "kWh", "energy"},
    {"temperature", "temperature", "Temperature", "°C", "temperature"},
    {"currents.1", "current_1", "Current, phase 1", "A", "current"}, {"currents.2", "current_2", "Current, phase 2", "A", "current"}, {"currents.3", "current_3", "Current, phase 3", "A", "current"},
    {"voltages.1", "voltage_1", "Voltage, phase 1", "V", "voltage"}, {"voltages.2", "voltage_2", "Voltage, phase 2", "V", "voltage"}, {"voltages.3", "voltage_3", "Voltage, phase 3", "V", "voltage"},
    {"dynamic_current", "limit", "Highest current", "A", "current", type = "number", min = 0, max = d.install_current or 32, step = 1, on_set = function(x)
      id = id + 1
      order({url = host .. "/rpc", json = {src = "Kopplo", id = id, method = "dynamic_current.set", params = {dynamic_current = x < 6 and 0 or math.floor(x)}}}, "Highest current", again)
    end},
  })
end}
