--@use registers
registers{who = "The inverter", values = {
  {"grid", "Power from the grid", "W", "power", 16557, "i16", 1},
  {"solar", "Solar power", "W", "power", 16549, "i16", 1},
  {"battery_power", "Power from the battery", "W", "power", 16550, "i16", 1},
  {"battery", "Battery", "%", "battery", 40972, "u16", 0.01},
  {"solar_total", "Solar energy in total", "kWh", "energy", 16581, "u32", 0.01},
  {"discharged", "Discharged in total", "kWh", "energy", 16597, "u32", 0.01},
}}
