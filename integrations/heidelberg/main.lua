--@use registers
registers{who = "The charger", input = true, values = {
  {"status", "Status", nil, nil, 5, "u16", 1, map = {[2] = "No car, charging not allowed", [3] = "No car", [4] = "Connected, charging not allowed", [5] = "Connected", [6] = "Car is ready, charging not allowed", [7] = "Charging", [8] = "Reduced", [9] = "Fault E", [10] = "Locked", [11] = "Fault"}},
  {"current_1", "Current, phase 1", "A", "current", 6, "u16", 0.1},
  {"current_2", "Current, phase 2", "A", "current", 7, "u16", 0.1},
  {"current_3", "Current, phase 3", "A", "current", 8, "u16", 0.1},
  {"temperature", "Temperature of the electronics", "°C", "temperature", 9, "i16", 0.1},
  {"voltage_1", "Voltage, phase 1", "V", "voltage", 10, "u16", 1},
  {"voltage_2", "Voltage, phase 2", "V", "voltage", 11, "u16", 1},
  {"voltage_3", "Voltage, phase 3", "V", "voltage", 12, "u16", 1},
  {"power", "Charging power", "W", "power", 14, "u16", 1},
  {"energy", "Energy in total", "kWh", "energy", 17, "u32", 0.001},
  {"limit", "Highest current", "A", "current", 261, "u16", 0.1, min = 0, max = 16, step = 1, least = 6, input = false, many = true},
}}
