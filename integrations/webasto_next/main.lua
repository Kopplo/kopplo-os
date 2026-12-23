--@use registers
registers{who = "The charger", values = {
  {"status", "Status", nil, nil, 1000, "u16", 1, map = {[0] = "No car", [1] = "Connected", [3] = "Charging", [4] = "Paused", [7] = "Fault", [8] = "Unavailable"}},
  {"current_1", "Current, phase 1", "A", "current", 1008, "u16", 0.001},
  {"current_2", "Current, phase 2", "A", "current", 1010, "u16", 0.001},
  {"current_3", "Current, phase 3", "A", "current", 1012, "u16", 0.001},
  {"power", "Charging power", "W", "power", 1020, "u32", 1},
  {"energy", "Energy in total", "kWh", "energy", 1036, "u32", 0.001},
  {"session_time", "Charging time", "s", "duration", 1508, "u32", 1},
  {"limit", "Highest current", "A", "current", 5004, "u16", 1, min = 0, max = 32, step = 1, least = 6, again = 15, alive = {6000, 1}, many = true},
}}
