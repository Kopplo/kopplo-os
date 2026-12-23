--@use registers
registers{who = "The system", gap = 0, values = {
  {"grid", "Power from the grid", "W", "power", 30005, "i32", 1, unit = 247},
  {"battery", "Battery", "%", "battery", 30014, "u16", 0.1, unit = 247},
  {"solar", "Solar power", "W", "power", 30035, "i32", 1, unit = 247},
  {"battery_power", "Power from the battery", "W", "power", 30037, "i32", -1, unit = 247},
  {"house", "Power to the house", "W", "power", 30284, "i32", 1, unit = 247},
  {"bought", "Energy bought", "kWh", "energy", 30216, "u64", 0.01, unit = 247},
  {"sold", "Energy sold", "kWh", "energy", 30220, "u64", 0.01, unit = 247},
}}
