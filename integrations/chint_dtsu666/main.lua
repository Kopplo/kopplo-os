--@use registers
registers{who = "The meter", values = {
  {"power", "Power", "W", "power", 8210, "f32", 0.1},
  {"voltage_1", "Voltage, phase 1", "V", "voltage", 8198, "f32", 0.1},
  {"voltage_2", "Voltage, phase 2", "V", "voltage", 8200, "f32", 0.1},
  {"voltage_3", "Voltage, phase 3", "V", "voltage", 8202, "f32", 0.1},
  {"current_1", "Current, phase 1", "A", "current", 8204, "f32", 0.001},
  {"current_2", "Current, phase 2", "A", "current", 8206, "f32", 0.001},
  {"current_3", "Current, phase 3", "A", "current", 8208, "f32", 0.001},
  {"power_1", "Power, phase 1", "W", "power", 8212, "f32", 0.1},
  {"power_2", "Power, phase 2", "W", "power", 8214, "f32", 0.1},
  {"power_3", "Power, phase 3", "W", "power", 8216, "f32", 0.1},
  {"imported", "Energy bought", "kWh", "energy", 4126, "f32", 1},
  {"exported", "Energy sold", "kWh", "energy", 4136, "f32", 1},
  {"frequency", "Frequency", "Hz", "frequency", 8260, "f32", 0.01},
}}
