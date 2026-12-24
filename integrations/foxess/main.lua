--@use registers
registers{who = "The inverter", values = {
  {"solar_1", "Solar power, string 1", "W", "power", 31002, "i16", 1},
  {"solar_2", "Solar power, string 2", "W", "power", 31005, "i16", 1},
  {"grid_1", "Power from the grid, phase 1", "W", "power", 31026, "i16", -1, model = "H3"},
  {"grid_2", "Power from the grid, phase 2", "W", "power", 31027, "i16", -1, model = "H3"},
  {"grid_3", "Power from the grid, phase 3", "W", "power", 31028, "i16", -1, model = "H3"},
  {"battery_power", "Power from the battery", "W", "power", 31036, "i16", 1, model = "H3"},
  {"battery", "Battery", "%", "battery", 31038, "i16", 1, model = "H3"},
  {"bought", "Energy bought", "kWh", "energy", 32012, "u32", 0.1, model = "H3"},
  {"mode", "Mode", nil, nil, 41000, "u16", 1, write = true, map = {[0] = "Self use", "Feed-in first", "Back-up"}, model = "H3"},
  {"battery_least", "Keep in the battery", "%", nil, 41011, "u16", 1, min = 10, max = 100, model = "H3"},
  {"battery_power", "Power from the battery", "W", "power", 31022, "i16", 1, model = "H1"},
  {"battery", "Battery", "%", "battery", 31024, "i16", 1, model = "H1"},
}, after = function(v)
  if v.solar_1 then show("solar", (v.solar_1 or 0) + (v.solar_2 or 0), {name = "Solar power", unit = "W", class = "power"}) end
  if v.grid_1 then show("grid", v.grid_1 + v.grid_2 + v.grid_3, {name = "Power from the grid", unit = "W", class = "power"}) end
end}
