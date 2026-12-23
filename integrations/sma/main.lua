--@use registers
registers{who = "The inverter", values = {
  {"inverter", "Power from the inverter", "W", "power", 30775, "i32", 1, none = -0x80000000},
  {"solar_1", "Solar power, string 1", "W", "power", 30773, "i32", 1, none = -0x80000000},
  {"solar_2", "Solar power, string 2", "W", "power", 30961, "i32", 1, none = -0x80000000},
  {"grid_in", "Power bought", "W", "power", 30865, "i32", 1, none = -0x80000000},
  {"grid_out", "Power sold", "W", "power", 30867, "i32", 1, none = -0x80000000},
  {"solar_total", "Solar energy in total", "kWh", "energy", 30513, "u64", 0.001, none = -1},
  {"solar_today", "Solar energy today", "kWh", "energy", 30517, "u64", 0.001, none = -1},
  {"battery", "Battery", "%", "battery", 30845, "u32", 1, none = 0xFFFFFFFF},
  {"battery_amps", "Battery current", "A", "current", 30843, "i32", 0.001, none = -0x80000000},
  {"battery_volts", "Battery voltage", "V", "voltage", 30851, "u32", 0.01, none = 0xFFFFFFFF},
  {"temperature", "Inverter temperature", "°C", "temperature", 30953, "i32", 0.1, none = -0x80000000},
  {"problem", "Problem", nil, "problem", 30201, "u32", 1, on = 35, none = 0xFFFFFF},
}, after = function(v)
  if v.solar_1 then show("solar", (v.solar_1 or 0) + (v.solar_2 or 0), {name = "Solar power", unit = "W", class = "power"}) end
  if v.grid_in and v.grid_out then show("grid", v.grid_in - v.grid_out, {name = "Power from the grid", unit = "W", class = "power"}) end
  if v.battery_amps and v.battery_volts then show("battery_power", math.floor(v.battery_amps * v.battery_volts + 0.5), {name = "Power from the battery", unit = "W", class = "power"}) end
end}
