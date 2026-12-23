--@use registers
registers{who = "The charger", values = {
  {"status", "Status", nil, nil, 1, "u16", 1, map = {[0] = "Unavailable", [1] = "No car", [2] = "No car", [3] = "Connected", [4] = "Connected", [5] = "Connected", [6] = "Unavailable", [7] = "Connected", [8] = "Charging", [9] = "Charging"}},
  {"current_1", "Current, phase 1", "A", "current", 2999, "f32l", 1},
  {"current_2", "Current, phase 2", "A", "current", 3001, "f32l", 1},
  {"current_3", "Current, phase 3", "A", "current", 3003, "f32l", 1},
  {"voltage_1", "Voltage, phase 1", "V", "voltage", 3027, "f32l", 1},
  {"voltage_2", "Voltage, phase 2", "V", "voltage", 3029, "f32l", 1},
  {"voltage_3", "Voltage, phase 3", "V", "voltage", 3031, "f32l", 1},
  {"power", "Charging power", "W", "power", 3059, "f32l", 1000},
  {"energy", "Energy in total", "kWh", "energy", 3203, "u64l", 0.001},
  {"limit", "Highest current", "A", "current", 4004, "u16", 1, min = 0, max = 32, step = 1, least = 6, again = 15, alive = {4000, 1}, scale = function(x) return math.min(x, 32) end},
}}
