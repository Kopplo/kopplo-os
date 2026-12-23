--@use registers
registers{who = "The meter", input = true, values = {
  {"power", "Power", "W", "power", 52, "f32", 1},
  {"voltage_1", "Voltage, phase 1", "V", "voltage", 0, "f32", 1},
  {"voltage_2", "Voltage, phase 2", "V", "voltage", 2, "f32", 1},
  {"voltage_3", "Voltage, phase 3", "V", "voltage", 4, "f32", 1},
  {"current_1", "Current, phase 1", "A", "current", 6, "f32", 1},
  {"current_2", "Current, phase 2", "A", "current", 8, "f32", 1},
  {"current_3", "Current, phase 3", "A", "current", 10, "f32", 1},
  {"power_1", "Power, phase 1", "W", "power", 12, "f32", 1},
  {"power_2", "Power, phase 2", "W", "power", 14, "f32", 1},
  {"power_3", "Power, phase 3", "W", "power", 16, "f32", 1},
  {"imported", "Energy bought", "kWh", "energy", 72, "f32", 1},
  {"exported", "Energy sold", "kWh", "energy", 74, "f32", 1},
  {"frequency", "Frequency", "Hz", "frequency", 70, "f32", 1},
}}
