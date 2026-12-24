--@use registers
registers{who = "The sauna", values = {
  {"session", "Session", nil, nil, 0, "u16", 1, write = option("allow_start"), on = 1, off = 0},
  {"target", "Wanted temperature", "°C", "temperature", 4, "u16", 1, min = 40, max = 100, step = 1},
  {"duration", "Length of the session", "min", "duration", 2, "u16", 1, min = 60, max = 1080, step = 10},
  {"fan_duration", "The fan runs for", "min", "duration", 3, "u16", 1, min = 0, max = 20, step = 1},
  {"fan", "Fan", nil, nil, 5, "u16", 1, map = {[0] = "Off", [1] = "Low", [2] = "Medium", [3] = "High"}, write = true},
  {"light", "Lamp", nil, "light", 6, "u16", 1, write = true, on = 1, off = 0},
  {"temperature", "Temperature", "°C", "temperature", 100, "i16", 1},
  {"hours", "Time in use", "s", "duration", 101, "u32", 1},
  {"heaters", "Heater elements on", nil, nil, 103, "u16", 1},
  {"door", "Door", nil, "door", 104, "u16", 1, on = 1, off = 0},
  {"alarm_door", "Alarm: door open", nil, "problem", 200, "u16", 1, on = 1, off = 0},
  {"alarm_sensor", "Alarm: door sensor", nil, "problem", 201, "u16", 1, on = 1, off = 0},
  {"alarm_cutoff", "Alarm: overheating guard", nil, "problem", 202, "u16", 1, on = 1, off = 0},
  {"alarm_inside", "Alarm: control unit too hot", nil, "problem", 203, "u16", 1, on = 1, off = 0},
  {"alarm_short", "Alarm: temperature sensor shorted", nil, "problem", 204, "u16", 1, on = 1, off = 0},
  {"alarm_open", "Alarm: temperature sensor missing", nil, "problem", 205, "u16", 1, on = 1, off = 0},
}}
