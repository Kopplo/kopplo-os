--@use registers
registers{who = "The inverter", port = 1502, values = {
  {"dc", "Power from the solar strings", "W", "power", 100, "f32l", 1},
  {"house_solar", "House, from the sun", "W", "power", 116, "f32l", 1},
  {"house_battery", "House, from the battery", "W", "power", 106, "f32l", 1},
  {"house_grid", "House, from the grid", "W", "power", 108, "f32l", 1},
  {"grid", "Power from the grid", "W", "power", 252, "f32l", 1},
  {"inverter", "Power from the inverter", "W", "power", 172, "f32l", 1},
  {"battery_power", "Power from the battery", "W", "power", 582, "i16", 1},
  {"battery", "Battery", "%", "battery", 514, "u16", 1},
  {"solar_total", "Solar energy in total", "kWh", "energy", 320, "f32l", 0.001},
  {"solar_today", "Solar energy today", "kWh", "energy", 322, "f32l", 0.001},
}}
