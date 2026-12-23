--@use registers
registers{who = "The charger", port = 4701, values = {
  {"energy", "Energy in total", "kWh", "energy", 8058, "u64", 0.001},
  {"power", "Charging power", "W", "power", 8062, "u32", 1},
  {"current_1", "Current, phase 1", "A", "current", 8064, "u32", 0.1},
  {"current_2", "Current, phase 2", "A", "current", 8066, "u32", 0.1},
  {"current_3", "Current, phase 3", "A", "current", 8068, "u32", 0.1},
  {"status", "Status", nil, nil, 8092, "u16", 1, bits = 0xFF, map = {[0] = "No car", "Connected", "Charging", "Charging with ventilation", "No power", "Fault"}},
  {"limit", "Charging current", "A", "current", 8093, "u16", 0.1, min = 6, max = 32, step = 1},
  {"charge", "Charging allowed", nil, nil, 8094, "u16", 1, on = 1, off = 0, write = true},
}}
