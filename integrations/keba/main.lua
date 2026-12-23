--@use registers
registers{who = "The charger", most = 2, gap = 0, pause = 200, values = {
  {"status", "Status", nil, nil, 1000, "u32", 1, map = {[0] = "Starting", [1] = "Not ready", [2] = "Ready, waiting for the car", [3] = "Charging", [4] = "Fault", [5] = "Paused"}},
  {"cable", "Cable", nil, nil, 1004, "u32", 1, map = {[0] = "No cable", [1] = "Cable in the charger", [3] = "Cable locked in the charger", [5] = "Connected to the car", [7] = "Connected and locked"}},
  {"current_1", "Current, phase 1", "A", "current", 1008, "u32", 0.001},
  {"current_2", "Current, phase 2", "A", "current", 1010, "u32", 0.001},
  {"current_3", "Current, phase 3", "A", "current", 1012, "u32", 0.001},
  {"power", "Charging power", "W", "power", 1020, "u32", 0.001},
  {"energy", "Energy in total", "kWh", "energy", 1036, "u32", 0.001},
  {"voltage_1", "Voltage, phase 1", "V", "voltage", 1040, "u32", 1},
  {"voltage_2", "Voltage, phase 2", "V", "voltage", 1042, "u32", 1},
  {"voltage_3", "Voltage, phase 3", "V", "voltage", 1044, "u32", 1},
  {"session", "Energy this time", "kWh", "energy", 1502, "u32", 0.001},
  {"limit", "Highest current", "A", "current", 1100, "u32", 0.001, min = 0, max = 32, step = 1, least = 6, to = 5004, single = true},
}}
