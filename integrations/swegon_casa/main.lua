--@use registers
registers{who = "The ventilation unit", input = true, shift = -1, values = {
  {"mode", "Mode", nil, nil, 5001, "u16", 1, input = false, write = true, map = {[0] = "Stopped", [1] = "Away", [2] = "Home", [3] = "Boost", [4] = "Travelling"}},
  {"temperature", "Temperature", "°C", "temperature", 5101, "u16", 1, min = 13, max = 25, step = 1, input = false},
  {"fireplace", "Fireplace", nil, nil, 6335, "u16", 1, on = 1, off = 0, write = true, to = 5001},
  {"travel", "Travelling mode", nil, nil, 5004, "u16", 1, on = 1, off = 0, write = true, input = false},
  {"status", "Status", nil, nil, 6301, "u16", 1, map = {[0] = "Stopped from outside", [1] = "Stopped", [2] = "Starting", [3] = "Running", [4] = "Commissioning"}},
  {"outdoor", "Outdoor air", "°C", "temperature", 6201, "i16", 0.1, none = -9999},
  {"supply", "Supply air", "°C", "temperature", 6203, "i16", 0.1},
  {"extract", "Extract air", "°C", "temperature", 6204, "i16", 0.1},
  {"exhaust", "Exhaust air", "°C", "temperature", 6205, "i16", 0.1},
  {"room", "Room", "°C", "temperature", 6206, "i16", 0.1},
  {"co2", "CO2", "ppm", "carbon_dioxide", 6213, "u16", 1, none = 0},
  {"humidity", "Humidity", "%", "humidity", 6214, "u16", 1, none = 0},
  {"supply_fan", "Supply fan", "%", nil, 6303, "u16", 1},
  {"extract_fan", "Extract fan", "%", nil, 6304, "u16", 1},
  {"alarm", "Alarm", nil, nil, 6132, "u16", 1, on = 1},
  {"filter", "Change the filter", nil, nil, 6130, "u16", 1, on = 1},
}}
