--@use registers
registers{who = "The EnergyHub", input = true, gap = 4, values = {
  {"grid", "Power from the grid", "W", "power", 3100, "f32l", 1000},
  {"current_1", "Current from the grid, phase 1", "A", "current", 3112, "f32l", 1},
  {"current_2", "Current from the grid, phase 2", "A", "current", 3116, "f32l", 1},
  {"current_3", "Current from the grid, phase 3", "A", "current", 3120, "f32l", 1},
  {"voltage_1", "Voltage, phase 1", "V", "voltage", 2032, "f32l", 1},
  {"voltage_2", "Voltage, phase 2", "V", "voltage", 2036, "f32l", 1},
  {"voltage_3", "Voltage, phase 3", "V", "voltage", 2040, "f32l", 1},
  {"bought", "Energy bought", "kWh", "energy", 3068, "f32l", 1},
  {"sold", "Energy sold", "kWh", "energy", 3064, "f32l", 1},
  {"solar", "Solar power", "W", "power", 5100, "f32l", 1000},
  {"solar_total", "Solar energy in total", "kWh", "energy", 5064, "f32l", 1},
  {"battery_power", "Power from the battery", "W", "power", 6100, "f32l", 1000},
  {"battery", "Battery", "%", "battery", 6016, "f32l", 1},
  {"discharged", "Discharged in total", "kWh", "energy", 6068, "f32l", 1},
  {"charged", "Charged in total", "kWh", "energy", 6064, "f32l", 1},
}}
