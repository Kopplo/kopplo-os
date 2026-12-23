--@use registers
registers{who = "The charger", values = {
  {"status", "Status", nil, nil, 1201, "s5", 1},
  {"voltage_1", "Voltage, phase 1", "V", "voltage", 306, "f32", 1},
  {"voltage_2", "Voltage, phase 2", "V", "voltage", 308, "f32", 1},
  {"voltage_3", "Voltage, phase 3", "V", "voltage", 310, "f32", 1},
  {"current_1", "Current, phase 1", "A", "current", 320, "f32", 1},
  {"current_2", "Current, phase 2", "A", "current", 322, "f32", 1},
  {"current_3", "Current, phase 3", "A", "current", 324, "f32", 1},
  {"power", "Charging power", "W", "power", 344, "f32", 1},
  {"energy", "Energy in total", "kWh", "energy", 374, "f64", 0.001},
  {"limit", "Highest current", "A", "current", 1210, "f32", 1, min = 0, max = 32, step = 1, least = 6, again = 25},
}}
