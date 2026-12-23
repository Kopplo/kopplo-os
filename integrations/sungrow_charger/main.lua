--@use registers
registers{who = "The charger", input = true, values = {
  {"energy", "Energy in total", "kWh", "energy", 21299, "u32l", 0.001},
  {"voltage_1", "Voltage, phase 1", "V", "voltage", 21301, "u16", 0.1},
  {"current_1", "Current, phase 1", "A", "current", 21302, "u16", 0.1},
  {"voltage_2", "Voltage, phase 2", "V", "voltage", 21303, "u16", 0.1},
  {"current_2", "Current, phase 2", "A", "current", 21304, "u16", 0.1},
  {"voltage_3", "Voltage, phase 3", "V", "voltage", 21305, "u16", 0.1},
  {"current_3", "Current, phase 3", "A", "current", 21306, "u16", 0.1},
  {"power", "Charging power", "W", "power", 21307, "u32l", 1},
  {"session", "Energy this time", "kWh", "energy", 21309, "u32l", 0.001},
  {"status", "Status", nil, nil, 21316, "u16", 1, map = {[1] = "No car", [2] = "Standby", [3] = "Charging", [4] = "Paused by the charger", [5] = "Paused by the car", [6] = "Finished", [7] = "Reserved", [8] = "Unavailable", [9] = "Fault"}},
  {"limit", "Charging current", "A", "current", 21202, "u16", 0.01, min = 6, max = 32, step = 1, input = false},
  {"charge", "Charge", nil, nil, 21211, "u16", 1, input = false, on = 0, off = 1, write = true},
}}
