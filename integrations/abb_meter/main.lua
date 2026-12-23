--@use registers
registers{who = "The meter", values = {
  {"power", "Power", "W", "power", 23316, "i32", 0.01},
  {"voltage_1", "Voltage, phase 1", "V", "voltage", 23296, "u32", 0.1},
  {"voltage_2", "Voltage, phase 2", "V", "voltage", 23298, "u32", 0.1},
  {"voltage_3", "Voltage, phase 3", "V", "voltage", 23300, "u32", 0.1},
  {"current_1", "Current, phase 1", "A", "current", 23308, "u32", 0.01},
  {"current_2", "Current, phase 2", "A", "current", 23310, "u32", 0.01},
  {"current_3", "Current, phase 3", "A", "current", 23312, "u32", 0.01},
  {"power_1", "Power, phase 1", "W", "power", 23318, "i32", 0.01},
  {"power_2", "Power, phase 2", "W", "power", 23320, "i32", 0.01},
  {"power_3", "Power, phase 3", "W", "power", 23322, "i32", 0.01},
  {"imported", "Energy bought", "kWh", "energy", 20480, "u64", 0.01},
  {"exported", "Energy sold", "kWh", "energy", 20484, "u64", 0.01},
  {"frequency", "Frequency", "Hz", "frequency", 23340, "u16", 0.01},
}}
