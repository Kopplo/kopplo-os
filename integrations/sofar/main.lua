--@use registers
registers{who = "The inverter", values = {
  {"grid", "Power from the grid", "W", "power", 1160, "i16", -10},
  {"solar_1", "Solar power, string 1", "W", "power", 1414, "u16", 10},
  {"solar_2", "Solar power, string 2", "W", "power", 1417, "u16", 10},
  {"battery_power", "Power from the battery", "W", "power", 1542, "i16", -10},
  {"battery", "Battery", "%", "battery", 1544, "u16", 1},
  {"solar_total", "Solar energy in total", "kWh", "energy", 1670, "u32", 0.1},
  {"bought", "Energy bought", "kWh", "energy", 1678, "u32", 0.1},
  {"sold", "Energy sold", "kWh", "energy", 1682, "u32", 0.1},
  {"inverter", "Power from the inverter", "W", "power", 1157, "i16", 10},
}, after = function(v)
  if v.solar_1 then show("solar", (v.solar_1 or 0) + (v.solar_2 or 0), {name = "Solar power", unit = "W", class = "power"}) end
end}
