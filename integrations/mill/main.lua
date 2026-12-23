--@use web
local host = "http://" .. trim(kopplo.setting("address"))

local MODES = {["Control individually"] = "On", ["Weekly program"] = "Weekly program", ["Independent device"] = "The heater's own", Off = "Off"}
local again
again = poll{who = "The heater", url = host .. "/control-status", use = function(d)
  if type(d.ambient_temperature) ~= "number" then return "not understood" end
  show_all(d, {
    {"ambient_temperature", "temperature", "Temperature", "°C", "temperature"},
    {"set_temperature", "wanted", "Wanted temperature", "°C", "temperature", type = "number", min = 5, max = 35, step = 0.5,
      on_set = function(v) order({url = host .. "/set-temperature", json = {type = "Normal", value = v}}, "Wanted temperature", again) end},
    {"operation_mode", "mode", "Mode", nil, nil, MODES, type = "select", options = {"On", "Weekly program", "The heater's own", "Off"},
      on_set = function(v) for k, text in pairs(MODES) do if text == v then order({url = host .. "/operation-mode", json = {mode = k}}, "Mode", again) end end end},
    {"current_power", "power", "Power", "W", "power"},
    {"control_signal", "heating", "Heats at", "%"},
  })
end}
