--@use registers
registers{who = "The charger", values = {
  {"mode", "Mode", nil, nil, 5009, "u16", 1, write = true, map = {[0] = "Manual", [1] = "Automatic", [2] = "Scheduled"}},
  {"charge", "Charge", nil, nil, 5010, "u16", 1, on = 1, off = 0, write = true},
  {"power_1", "Power, phase 1", "W", "power", 5011, "u16", 1},
  {"power_2", "Power, phase 2", "W", "power", 5012, "u16", 1},
  {"power_3", "Power, phase 3", "W", "power", 5013, "u16", 1},
  {"power", "Charging power", "W", "power", 5014, "u16", 1},
  {"status", "Status", nil, nil, 5015, "u16", 1, map = {[0] = "No car", [1] = "Connected", [2] = "Charging", [3] = "Charged", [4] = "Waiting for the sun", [5] = "Waiting for RFID", [6] = "Waiting for start", [7] = "Low battery", [8] = "Ground fault", [9] = "Welded contacts", [10] = "Input fault", [11] = "Leakage", [21] = "Waiting to charge", [22] = "Starting", [23] = "Switching to three phases", [24] = "Switching to one phase"}},
  {"limit", "Charging current", "A", "current", 5016, "u16", 1, min = 6, max = 32, step = 1},
}}
