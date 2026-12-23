--@use registers
registers{who = "The power station", values = {
  {"solar", "Solar power", "W", "power", 40067, "i32l", 1},
  {"battery_power", "Power from the battery", "W", "power", 40069, "i32l", -1},
  {"house", "Power to the house", "W", "power", 40071, "i32l", 1},
  {"grid", "Power from the grid", "W", "power", 40073, "i32l", 1},
  {"solar_other", "Solar power, other inverters", "W", "power", 40075, "i32l", -1},
  {"battery", "Battery", "%", "battery", 40082, "u16", 1},
}}
