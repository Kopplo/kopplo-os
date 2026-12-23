--@use registers
registers{who = "The charger", input = true, values = {
  {"energy", "Energy in total", "kWh", "energy", 30000, "u64", 0.001},
  {"power_1", "Power, phase 1", "W", "power", 30008, "u32", 1},
  {"power_2", "Power, phase 2", "W", "power", 30010, "u32", 1},
  {"power_3", "Power, phase 3", "W", "power", 30012, "u32", 1},
  {"power", "Charging power", "W", "power", 30014, "u32", 1},
  {"voltage_1", "Voltage, phase 1", "V", "voltage", 30016, "u32", 1},
  {"voltage_2", "Voltage, phase 2", "V", "voltage", 30018, "u32", 1},
  {"voltage_3", "Voltage, phase 3", "V", "voltage", 30020, "u32", 1},
  {"current_1", "Current, phase 1", "A", "current", 30022, "u32", 0.001},
  {"current_2", "Current, phase 2", "A", "current", 30024, "u32", 0.001},
  {"current_3", "Current, phase 3", "A", "current", 30026, "u32", 0.001},
  {"status", "Status", nil, nil, 30110, "u16", 1, map = {[65] = "No car", [66] = "Connected", [67] = "Charging", [68] = "Charging with ventilation", [69] = "Fault", [70] = "Fault"}},
  {"limit", "Highest current", "A", "current", 40000, "u32", 0.001, min = 0, max = 32, step = 1, least = 6, input = false},
}}
