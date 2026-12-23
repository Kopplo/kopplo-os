--@use registers
registers{who = "The meter", input = true, values = {
  {"power", "Power", "W", "power", 40, "i32l", 0.1},
  {"voltage_1", "Voltage, phase 1", "V", "voltage", 0, "i32l", 0.1},
  {"voltage_2", "Voltage, phase 2", "V", "voltage", 2, "i32l", 0.1},
  {"voltage_3", "Voltage, phase 3", "V", "voltage", 4, "i32l", 0.1},
  {"current_1", "Current, phase 1", "A", "current", 12, "i32l", 0.001},
  {"current_2", "Current, phase 2", "A", "current", 14, "i32l", 0.001},
  {"current_3", "Current, phase 3", "A", "current", 16, "i32l", 0.001},
  {"power_1", "Power, phase 1", "W", "power", 18, "i32l", 0.1},
  {"power_2", "Power, phase 2", "W", "power", 20, "i32l", 0.1},
  {"power_3", "Power, phase 3", "W", "power", 22, "i32l", 0.1},
  {"imported", "Energy bought", "kWh", "energy", 52, "i32l", 0.1, model = "EM330, EM340 and ET340"},
  {"exported", "Energy sold", "kWh", "energy", 78, "i32l", 0.1, model = "EM330, EM340 and ET340"},
  {"imported", "Energy bought", "kWh", "energy", 66, "i32l", 0.1, model = "EM24"},
  {"exported", "Energy sold", "kWh", "energy", 92, "i32l", 0.1, model = "EM24"},
}}
