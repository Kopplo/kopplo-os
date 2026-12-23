--@use registers
registers{who = "The ventilation unit", input = true, values = {
  {"temperature", "Temperature", "°C", "temperature", 8, "i16", 0.1, min = 10, max = 30, step = 0.5, input = false},
  {"fan", "Fan speed", nil, nil, 17, "u16", 1, input = false, write = true, map = {[0] = "Off", [1] = "Low", [2] = "Medium", [3] = "High"}},
  {"supply", "Supply air", "°C", "temperature", 9, "i16", 0.1},
  {"outdoor", "Outdoor air", "°C", "temperature", 11, "i16", 0.1},
  {"filter_hours", "Filter used", "h", "duration", 8, "u16", 1},
  {"recovery", "Heat recovery", "%", nil, 14, "u16", 1},
  {"heating", "Heating", "%", nil, 15, "u16", 1},
  {"cooling", "Cooling", "%", nil, 13, "u16", 1},
  {"filter", "Change the filter", nil, nil, 27, "u16", 1, on = 1},
  {"heater", "Heater allowed", nil, nil, 28, "u16", 1, on = 1},
  {"fan_now", "Fan speed now", nil, nil, 48, "u16", 1},
}}
