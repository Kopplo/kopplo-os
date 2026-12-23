--@use registers
registers{who = "The storage system", values = {
  {"grid", "Power from the grid", "W", "power", 33, "i32", 1},
  {"bought", "Energy bought", "kWh", "energy", 18, "u32", 0.01},
  {"sold", "Energy sold", "kWh", "energy", 16, "u32", 0.01},
  {"solar_1", "Solar power, string 1", "W", "power", 1055, "u32", 1},
  {"solar_2", "Solar power, string 2", "W", "power", 1059, "u32", 1},
  {"solar_total", "Solar energy in total", "kWh", "energy", 1086, "u32", 0.1},
  {"battery_power", "Power from the battery", "W", "power", 294, "i16", 1},
  {"battery", "Battery", "%", "battery", 258, "u16", 0.1},
  {"charged", "Charged in total", "kWh", "energy", 288, "u32", 0.1},
  {"discharged", "Discharged in total", "kWh", "energy", 290, "u32", 0.1},
}, after = function(v)
  if v.solar_1 then show("solar", (v.solar_1 or 0) + (v.solar_2 or 0), {name = "Solar power", unit = "W", class = "power"}) end
end}
