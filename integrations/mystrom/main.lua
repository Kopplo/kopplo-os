--@use web
local host = "http://" .. trim(kopplo.setting("address"))

local again
again = poll{who = "The switch", url = host .. "/report", use = function(d)
  if type(d.relay) ~= "boolean" then return "not understood" end
  show_all(d, {
    {"relay", "on", "On", type = "switch", on_set = function(v) order({url = host .. "/relay?state=" .. (v and 1 or 0)}, "On", again) end},
    {"power", "power", "Power", "W", "power"}, {"temperature", "temperature", "Temperature", "°C", "temperature"},
    {"energy_since_boot", "energy", "Energy since it was plugged in", "kWh", "energy", 1 / 3600000},
  })
end}
