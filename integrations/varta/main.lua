--@use registers
registers{who = "The battery", values = {
  {"battery_power", "Power from the battery", "W", "power", 1066, "i16", -1},
  {"battery", "Battery", "%", "battery", 1068, "i16", 1},
  {"grid", "Power from the grid", "W", "power", 1078, "i16", -1},
  {"solar", "Solar power", "W", "power", 1102, "u16", 1},
  {"status", "Status", nil, nil, 1065, "u16", 1, map = {[0] = "Busy", "Running", "Charging", "Discharging", "Standby", "Fault", "Service", "Island"}},
}}
