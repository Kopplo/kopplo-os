--@use registers
registers{who = "The charger", shift = 1000 * (option("connector") - 1), values = {
  {"voltage_1", "Voltage, phase 1", "V", "voltage", 1232, "i32", 0.001},
  {"voltage_2", "Voltage, phase 2", "V", "voltage", 1234, "i32", 0.001},
  {"voltage_3", "Voltage, phase 3", "V", "voltage", 1236, "i32", 0.001},
  {"current_1", "Current, phase 1", "A", "current", 1238, "i32", 0.001},
  {"current_2", "Current, phase 2", "A", "current", 1240, "i32", 0.001},
  {"current_3", "Current, phase 3", "A", "current", 1242, "i32", 0.001},
  {"power", "Charging power", "W", "power", 1244, "i32", 0.001},
  {"energy", "Energy in total", "kWh", "energy", 1250, "u64", 0.001},
  {"session", "Energy this time", "kWh", "energy", 1289, "u32", 0.001},
  {"status", "Status", nil, nil, 1299, "s1", 1},
  {"charge", "Charging allowed", nil, nil, 1300, "u16", 1, on = 1, off = 0, write = true},
  {"limit", "Charging current", "A", "current", 1301, "u16", 1, min = 6, max = 32, step = 1, many = true},
}}
