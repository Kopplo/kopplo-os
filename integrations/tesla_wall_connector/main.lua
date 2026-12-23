--@use web
local host = "http://" .. trim(kopplo.setting("address"))

local STATE = {[0] = "Starting", [1] = "No car", [2] = "Connected", [4] = "Ready", [6] = "Negotiating", [7] = "Fault", [8] = "Finished", [9] = "Waiting for the car", [10] = "Charging at reduced power", [11] = "Charging"}
poll{who = "The Wall Connector", url = host .. "/api/1/vitals", use = function(d)
  if type(d.evse_state) ~= "number" then return "not understood" end
  show_all(d, {
    {"evse_state", "status", "Status", nil, nil, STATE},
    {"vehicle_connected", "connected", "Car connected", nil, "plug", type = "binary_sensor"},
    {"contactor_closed", "charging", "Charging", nil, "power", type = "binary_sensor"},
    {"session_energy_wh", "session", "Energy this time", "kWh", "energy", 0.001},
    {"vehicle_current_a", "current", "Charging current", "A", "current"},
    {"grid_v", "voltage", "Mains voltage", "V", "voltage"},
    {"grid_hz", "frequency", "Mains frequency", "Hz", "frequency"},
    {"handle_temp_c", "handle_temperature", "Temperature of the handle", "°C", "temperature"},
    {"pcba_temp_c", "board_temperature", "Temperature of the circuit board", "°C", "temperature"},
  })
  -- Newer firmware tells the power. Otherwise it is the sum of the phases.
  local p = d.total_power_w
  if not p and d.currentA_a then
    p = 0
    for _, x in ipairs{"A", "B", "C"} do p = p + (d["current" .. x .. "_a"] or 0) * (d["voltage" .. x .. "_v"] or 0) end
    p = math.floor(p + 0.5)
  end
  show("power", p, {name = "Charging power", unit = "W", class = "power"})
end}
poll{who = "The Wall Connector", every = 600, first = 3, url = host .. "/api/1/lifetime", keys = {energy = true}, use = function(d)
  show_all(d, {{"energy_wh", "energy", "Energy in total", "kWh", "energy", 0.001}, {"charge_starts", "starts", "Times charged"}})
end}
