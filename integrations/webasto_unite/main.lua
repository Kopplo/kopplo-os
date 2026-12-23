--@use registers
registers{who = "The charger", input = true, values = {
  {"status", "Status", nil, nil, 1000, "u16", 1, map = {[0] = "Available", [1] = "Preparing", [2] = "Charging", [3] = "Paused by the charger", [4] = "Paused by the car", [5] = "Finishing", [6] = "Reserved", [7] = "Unavailable", [8] = "Fault"}},
  {"connected", "Car connected", nil, nil, 1004, "u16", 1, scale = function(x) return x >= 2 end, type = "binary_sensor"},
  {"current_1", "Current, phase 1", "A", "current", 1008, "u16", 0.001},
  {"current_2", "Current, phase 2", "A", "current", 1010, "u16", 0.001},
  {"current_3", "Current, phase 3", "A", "current", 1012, "u16", 0.001},
  {"voltage_1", "Voltage, phase 1", "V", "voltage", 1014, "u16", 1},
  {"voltage_2", "Voltage, phase 2", "V", "voltage", 1016, "u16", 1},
  {"voltage_3", "Voltage, phase 3", "V", "voltage", 1018, "u16", 1},
  {"power", "Charging power", "W", "power", 1020, "u32", 1},
  {"energy", "Energy in total", "kWh", "energy", 1036, "u32", 0.1},
  {"session", "Energy this time", "kWh", "energy", 1502, "u32", 0.001},
  {"limit", "Highest current", "A", "current", 5004, "u16", 1, min = 0, max = 32, step = 1, least = 6, input = false, again = 15, alive = {6000, 1}},
}}
