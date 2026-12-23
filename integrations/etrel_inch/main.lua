--@use registers
registers{who = "The charger", input = true, values = {
  {"status", "Status", nil, nil, 0, "u16", 1, map = {[0] = "Unknown", [1] = "No car", [2] = "Connecting", [3] = "Connected", [4] = "Charging", [5] = "Paused by the car", [6] = "Paused by the charger", [7] = "Finished", [8] = "Fault", [9] = "Waiting"}},
  {"current_1", "Current, phase 1", "A", "current", 14, "f32", 1},
  {"current_2", "Current, phase 2", "A", "current", 16, "f32", 1},
  {"current_3", "Current, phase 3", "A", "current", 18, "f32", 1},
  {"power", "Charging power", "W", "power", 26, "f32", 1000},
  {"limit", "Highest current", "A", "current", 4, "f32", 1, min = 0, max = 32, step = 1, least = 6, to = 8},
}}
