--@use registers
registers{who = "The logger", input = true, values = {
  {"solar", "Solar power", "W", "power", 3502, "u32l", 1},
  {"house", "Power to the house", "W", "power", 3518, "u32l", 1},
  {"solar_total", "Solar energy in total", "kWh", "energy", 3516, "u32l", 0.001},
}, after = function(v)
  if v.solar and v.house then show("grid", v.house - v.solar, {name = "Power from the grid", unit = "W", class = "power"}) end
end}
