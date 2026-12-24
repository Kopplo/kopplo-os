--@use registers
registers{who = "The pool control", input = true, values = {
  {"temperature", "Water temperature", "°C", "temperature", 262, "i16", 0.1},
  {"ph", "pH", nil, "ph", 258, "u16", 0.01},
  {"redox", "Redox", "mV", "voltage", 259, "u16", 1},
  {"chlorine", "Chlorine", "ppm", nil, 260, "u16", 0.01},
  {"conductivity", "Conductivity", "%", nil, 261, "u16", 1},
  {"electrolysis", "Electrolysis", "%", nil, 257, "u16", 0.1},
  {"cell_voltage", "Voltage of the cell", "V", "voltage", 273, "u16", 0.1},
  {"cell_hours", "Hours of the cell", "h", "duration", 518, "u32l", 0.0002777777777777778, slow = true},
  {"mode", "Mode of the filtration", nil, nil, 1041, "u16", 1, map = {[0] = "By hand", [1] = "Automatic", [2] = "Heating", [3] = "Smart", [4] = "Intelligent", [13] = "Backwash"}},
  {"by_hand", "Filtration, by hand", nil, nil, 1043, "u16", 1, on = 1, off = 0, write = true, alive = {757, 1}},
  {"filtration", "Filtration runs", nil, "running", 1057, "u16", 1, on = 1, off = 0},
}}
