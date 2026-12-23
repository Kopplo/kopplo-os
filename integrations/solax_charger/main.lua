--@use registers
registers{who = "The charger", input = true, values = {
  {"voltage_1", "Voltage, phase 1", "V", "voltage", 0, "u16", 0.01},
  {"voltage_2", "Voltage, phase 2", "V", "voltage", 1, "u16", 0.01},
  {"voltage_3", "Voltage, phase 3", "V", "voltage", 2, "u16", 0.01},
  {"current_1", "Current, phase 1", "A", "current", 4, "u16", 0.01},
  {"current_2", "Current, phase 2", "A", "current", 5, "u16", 0.01},
  {"current_3", "Current, phase 3", "A", "current", 6, "u16", 0.01},
  {"power", "Charging power", "W", "power", 11, "u16", 1},
  {"energy", "Energy in total", "kWh", "energy", 16, "u32", 0.1},
  {"status", "Status", nil, nil, 29, "u16", 1, map = {[0] = "No car", [1] = "Preparing", [2] = "Charging", [3] = "Finishing", [4] = "Fault", [5] = "Unavailable", [6] = "Reserved", [7] = "Paused by the car", [8] = "Paused by the charger", [11] = "Starts later", [12] = "Paused", [13] = "Stopping", [17] = "Switching phases"}},
  {"mode", "Mode", nil, nil, 1549, "u16", 1, input = false, write = true, map = {[0] = "Stop", [1] = "Fast", [2] = "Eco", [3] = "Green"}},
  {"limit", "Charging current", "A", "current", 1576, "u16", 0.01, min = 6, max = 32, step = 1, input = false},
}}
