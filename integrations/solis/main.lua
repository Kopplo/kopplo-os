--@use registers
registers{who = "The inverter", input = true, values = {
  {"solar", "Solar power", "W", "power", 33057, "u32", 1},
  {"inverter", "Power from the inverter", "W", "power", 33079, "i32", 1},
  {"grid", "Power from the grid", "W", "power", 33263, "i32", -1},
  {"house", "Power to the house", "W", "power", 33147, "u16", 1},
  {"battery", "Battery", "%", "battery", 33139, "u16", 1},
  {"battery_size", "Battery power, without direction", "W", "power", 33149, "i32", 1},
  {"battery_gives", "Battery is discharging", nil, nil, 33135, "u16", 1, on = 1},
  {"solar_today", "Solar energy today", "kWh", "energy", 33035, "u16", 0.1},
  {"solar_total", "Solar energy in total", "kWh", "energy", 33029, "u32", 1},
  {"bought", "Energy bought", "kWh", "energy", 33283, "u32", 0.01},
  {"sold", "Energy sold", "kWh", "energy", 33285, "u32", 0.01},
  {"charged", "Charged in total", "kWh", "energy", 33161, "u32", 1},
  {"discharged", "Discharged in total", "kWh", "energy", 33165, "u32", 1},
  {"temperature", "Inverter temperature", "°C", "temperature", 33093, "u16", 0.1},
}, after = function(v)
  if v.battery_size then show("battery_power", math.abs(v.battery_size) * (v.battery_gives and 1 or -1), {name = "Power from the battery", unit = "W", class = "power"}) end
end}
