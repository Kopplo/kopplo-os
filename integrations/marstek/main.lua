--@use registers
registers{who = "The battery", values = {
  {"battery_power", "Power from the battery", "W", "power", 32202, "i32", 1, model = "Venus E, version 1 and 2"},
  {"battery", "Battery", "%", "battery", 32104, "u16", 1, model = "Venus E, version 1 and 2"},
  {"charged", "Charged in total", "kWh", "energy", 33000, "u32", 0.01},
  {"discharged", "Discharged in total", "kWh", "energy", 33002, "u32", 0.01},
  {"battery_power", "Power from the battery", "W", "power", 30006, "i16", 1, model = "Venus E, version 3"},
  {"battery", "Battery", "%", "battery", 34002, "u16", 0.1, model = "Venus E, version 3"},
  {"inverter", "Power from the inverter", "W", "power", 30006, "i16", 1, model = "Venus A"},
  {"battery", "Battery", "%", "battery", 32104, "u16", 1, model = "Venus A"},
  {"solar_1", "Solar power, string 1", "W", "power", 30037, "u16", 0.1, model = "Venus A"},
  {"solar_2", "Solar power, string 2", "W", "power", 30038, "u16", 0.1, model = "Venus A"},
  {"solar_3", "Solar power, string 3", "W", "power", 30039, "u16", 0.1, model = "Venus A"},
  {"solar_4", "Solar power, string 4", "W", "power", 30040, "u16", 0.1, model = "Venus A"},
}, after = function(v)
  if v.solar_1 and v.inverter then
    local solar = v.solar_1 + (v.solar_2 or 0) + (v.solar_3 or 0) + (v.solar_4 or 0)
    show("solar", solar, {name = "Solar power", unit = "W", class = "power"})
    show("battery_power", v.inverter - solar, {name = "Power from the battery", unit = "W", class = "power"})
  end
end}
