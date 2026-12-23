--@use registers
registers{who = "The charger", values = {
  {"status", "Status", nil, nil, 16396, "u32", 1, scale = function(x) return ({[0] = "No car", "Connected, waiting for approval", "Connected", "Car is ready", "Charging", "Stopped"})[x >> 8 & 0x7F] end},
  {"current_1", "Current, phase 1", "A", "current", 16400, "u32", 0.001},
  {"current_2", "Current, phase 2", "A", "current", 16402, "u32", 0.001},
  {"current_3", "Current, phase 3", "A", "current", 16404, "u32", 0.001},
  {"voltage_1", "Voltage, phase 1", "V", "voltage", 16406, "u32", 0.1},
  {"voltage_2", "Voltage, phase 2", "V", "voltage", 16408, "u32", 0.1},
  {"voltage_3", "Voltage, phase 3", "V", "voltage", 16410, "u32", 0.1},
  {"power", "Charging power", "W", "power", 16412, "u32", 1},
  {"session", "Energy this time", "kWh", "energy", 16414, "u32", 0.001},
  {"limit", "Highest current", "A", "current", 16418, "u32", 0.001, min = 0, max = 32, step = 1, least = 6, to = 0x4100, again = 30},
  {"fallback", "Current without contact", "A", "current", 16420, "u16", 1},
}}
