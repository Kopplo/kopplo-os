--@use registers
registers{who = "The battery", values = {
  {"battery_power", "Power from the battery", "W", "power", 32202, "i32", 1},
  {"battery", "Battery", "%", "battery", 32104, "u16", 1},
  {"charged", "Charged in total", "kWh", "energy", 33000, "u32", 0.01},
  {"discharged", "Discharged in total", "kWh", "energy", 33002, "u32", 0.01},
}}
