--@use registers
registers{who = "The inverter", values = {
  {"battery", "Battery", "%", "battery", 588, "u16", 1},
  {"battery_power", "Power from the battery", "W", "power", 590, "i16", 1},
  {"battery_temperature", "Battery temperature", "°C", "temperature", 586, "u16", 0.1, scale = function(x) return (x - 1000) / 10 end},
  {"grid", "Power from the grid", "W", "power", 625, "i16", 1},
  {"inverter", "Power from the inverter", "W", "power", 636, "i16", 1},
  {"house", "Power to the house", "W", "power", 653, "i16", 1},
  {"solar_1", "Solar power, string 1", "W", "power", 672, "u16", 1},
  {"solar_2", "Solar power, string 2", "W", "power", 673, "u16", 1},
  {"bought", "Energy bought", "kWh", "energy", 522, "u32l", 0.1},
  {"sold", "Energy sold", "kWh", "energy", 524, "u32l", 0.1},
  {"solar_total", "Solar energy in total", "kWh", "energy", 534, "u32l", 0.1},
  {"charged", "Charged in total", "kWh", "energy", 516, "u32l", 0.1},
  {"discharged", "Discharged in total", "kWh", "energy", 518, "u32l", 0.1},
  {"time_of_use", "Follow the timetable", nil, nil, 146, "u16", 1, on = 1, bits = 1},
}, after = function(v)
  if v.solar_1 then show("solar", (v.solar_1 or 0) + (v.solar_2 or 0), {name = "Solar power", unit = "W", class = "power"}) end
end}
