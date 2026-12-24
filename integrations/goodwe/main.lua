--@use registers
registers{who = "The inverter", values = {
  {"solar_1", "Solar power, string 1", "W", "power", 35105, "u32", 1, none = 0xFFFFFFFF},
  {"solar_2", "Solar power, string 2", "W", "power", 35109, "u32", 1, none = 0xFFFFFFFF},
  {"solar_3", "Solar power, string 3", "W", "power", 35113, "u32", 1, none = 0xFFFFFFFF},
  {"solar_4", "Solar power, string 4", "W", "power", 35117, "u32", 1, none = 0xFFFFFFFF},
  {"house", "Power to the house", "W", "power", 35172, "u16", 1},
  {"battery_power", "Power from the battery", "W", "power", 35182, "i32", 1},
  {"grid", "Power from the grid", "W", "power", 36025, "i32", -1},
  {"battery", "Battery", "%", "battery", 37007, "u16", 1},
  {"solar_total", "Solar energy in total", "kWh", "energy", 35191, "u32", 0.1},
  {"solar_today", "Solar energy today", "kWh", "energy", 35193, "u32", 0.1},
  {"sold", "Energy sold", "kWh", "energy", 35195, "u32", 0.1},
  {"bought", "Energy bought", "kWh", "energy", 35200, "u32", 0.1},
  {"charged", "Charged in total", "kWh", "energy", 35206, "u32", 0.1},
  {"discharged", "Discharged in total", "kWh", "energy", 35209, "u32", 0.1},
}, after = function(v)
  if v.solar_1 then show("solar", (v.solar_1 or 0) + (v.solar_2 or 0) + (v.solar_3 or 0) + (v.solar_4 or 0), {name = "Solar power", unit = "W", class = "power"}) end
end}
