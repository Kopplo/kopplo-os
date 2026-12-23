--@use registers
registers{who = "The ventilation unit", many = true, values = {
  {"status", "Status", nil, nil, 472, "u32l", 1, map = {[0] = "Standby", [1] = "Manual", [2] = "Automatic", [3] = "Week program", [5] = "Away", [6] = "Summer", [9] = "Fireplace", [16] = "Night"}},
  {"mode", "Mode", nil, nil, 168, "u32l", 1, write = true, map = {[2] = "Automatic", [4] = "Manual", [8] = "Week program"}},
  {"step", "Fan step", nil, nil, 324, "u32l", 1, min = 0, max = 4, step = 1},
  {"outdoor", "Outdoor air", "°C", "temperature", 132, "f32l", 1},
  {"supply", "Supply air", "°C", "temperature", 134, "f32l", 1},
  {"extract", "Extract air", "°C", "temperature", 136, "f32l", 1},
  {"exhaust", "Exhaust air", "°C", "temperature", 138, "f32l", 1},
  {"room", "Room", "°C", "temperature", 140, "f32l", 1},
  {"humidity", "Humidity", "%", "humidity", 196, "u32l", 1, none = 0},
  {"air_quality", "VOC", "ppm", "volatile_organic_compounds", 430, "u32l", 1, none = 0},
  {"supply_fan", "Supply fan", "rpm", nil, 100, "f32l", 1},
  {"extract_fan", "Extract fan", "rpm", nil, 102, "f32l", 1},
  {"filter_days", "Days to a new filter", "d", nil, 554, "u32l", 1},
  {"alarm", "Alarm number", nil, nil, 516, "u32l", 1},
  {"bypass", "Bypass", nil, nil, 198, "u32l", 1, map = {[0] = "Closed", [1] = "In progress", [32] = "Closing", [64] = "Opening", [255] = "Open"}},
}}
