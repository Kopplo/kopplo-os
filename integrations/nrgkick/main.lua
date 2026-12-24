--@use web
local host = "http://" .. trim(kopplo.setting("address"))
local headers = option("user") and {Authorization = "Basic " .. kopplo.base64(kopplo.setting("user") .. ":" .. (option("password") or ""))} or nil
local STATUS = {[0] = "Unknown", "No car", "Waiting", "Charging", [6] = "Error", [7] = "Started by the charger"}
local top, again = 32, nil
poll{who = "The NRGkick", denied = "The NRGkick refuses the login", url = host .. "/info", headers = headers, every = 3600, keys = {}, use = function(d) top = tonumber(pick(d, "general.rated_current")) or top end}
poll{who = "The NRGkick", denied = "The NRGkick refuses the login", url = host .. "/values?raw=1", headers = headers, first = 2, use = function(d)
  local s = tonumber(pick(d, "general.status"))
  if not s then return "not understood" end
  show("status", STATUS[s] or "Unknown", {name = "State", type = "sensor"})
  show_all(d, {{"powerflow.total_active_power", "power", "Power", "W", "power"}, {"energy.charged_energy", "session", "Energy this time", "kWh", "energy", 0.001}, {"energy.total_charged_energy", "energy", "Energy in total", "kWh", "energy", 0.001}, {"powerflow.charging_current", "current", "Current", "A", "current"},
    {"powerflow.l1.current", "current_1", "Current L1", "A", "current"}, {"powerflow.l2.current", "current_2", "Current L2", "A", "current"}, {"powerflow.l3.current", "current_3", "Current L3", "A", "current"}, {"powerflow.l1.voltage", "voltage_1", "Voltage L1", "V", "voltage"}, {"powerflow.l2.voltage", "voltage_2", "Voltage L2", "V", "voltage"}, {"powerflow.l3.voltage", "voltage_3", "Voltage L3", "V", "voltage"},
    {"temperatures.housing", "temperature", "Temperature of the box", "°C", "temperature"}})
end}
again = poll{who = "The NRGkick", denied = "The NRGkick refuses the login", url = host .. "/control", headers = headers, first = 4, keys = {limit = true, charge = true, energy_limit = true, phases = true}, use = function(d)
  if tonumber(d.current_set) == nil then return tostring(d.Response or "not understood") end
  local function set(q, name) order({url = host .. "/control?" .. q, headers = headers}, name, again) end
  show("limit", d.current_set, {name = "Charge with at most", unit = "A", class = "current", type = "number", min = 6, max = top, step = 1, on_set = function(v) set("current_set=" .. v // 1, "Charge with at most") end})
  show("charge", tonumber(d.charge_pause) == 0, {name = "Charge", type = "switch", on_set = function(v) set("charge_pause=" .. (v and 0 or 1), "Charge") end})
  show("energy_limit", tonumber(d.energy_limit) and d.energy_limit / 1000, {name = "Stop after, 0 is never", unit = "kWh", class = "energy", type = "number", min = 0, max = 100, step = 1, on_set = function(v) set("energy_limit=" .. (v * 1000) // 1, "Stop after") end})
  show("phases", tostring(tonumber(d.phase_count) or 0):match("^%d"), {name = "Phases", type = "select", options = {"1", "2", "3"}, on_set = function(v) set("phase_count=" .. v, "Phases") end})
end}
