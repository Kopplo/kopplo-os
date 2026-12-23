--@use registers
registers{who = "The meter", values = {
  {"power", "Power", "W", "power", 3059, "f32", 1000},
  {"voltage_1", "Voltage, phase 1", "V", "voltage", 3027, "f32", 1},
  {"voltage_2", "Voltage, phase 2", "V", "voltage", 3029, "f32", 1},
  {"voltage_3", "Voltage, phase 3", "V", "voltage", 3031, "f32", 1},
  {"current_1", "Current, phase 1", "A", "current", 2999, "f32", 1},
  {"current_2", "Current, phase 2", "A", "current", 3001, "f32", 1},
  {"current_3", "Current, phase 3", "A", "current", 3003, "f32", 1},
  {"power_1", "Power, phase 1", "W", "power", 3053, "f32", 1000},
  {"power_2", "Power, phase 2", "W", "power", 3055, "f32", 1000},
  {"power_3", "Power, phase 3", "W", "power", 3057, "f32", 1000},
  {"imported", "Energy bought", "kWh", "energy", 3203, "u64", 0.001},
  {"exported", "Energy sold", "kWh", "energy", 3207, "u64", 0.001},
  {"frequency", "Frequency", "Hz", "frequency", 3109, "f32", 1},
}}
