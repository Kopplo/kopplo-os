--@use web
local host = "http://" .. trim(kopplo.setting("address"))

poll{who = "The EcoTracker", url = host .. "/v1/json", use = function(d)
  if type(d.power) ~= "number" then return "not understood" end
  show_all(d, {
    {"power", "power", "Power from the grid", "W", "power"}, {"powerAvg", "power_average", "Power from the grid, average", "W", "power"},
    {"powerPhase1", "power_1", "Power, phase 1", "W", "power"}, {"powerPhase2", "power_2", "Power, phase 2", "W", "power"}, {"powerPhase3", "power_3", "Power, phase 3", "W", "power"},
    {"energyCounterIn", "bought", "Energy bought", "kWh", "energy", 0.001}, {"energyCounterOut", "sold", "Energy sold", "kWh", "energy", 0.001},
  })
end}
