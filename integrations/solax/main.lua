--@use registers
registers{who = "The inverter", values = {
  {"solar_1", "Solar power, string 1", "W", "power", 10, "u16", 1, input = true},
  {"solar_2", "Solar power, string 2", "W", "power", 11, "u16", 1, input = true},
  {"battery_power", "Power from the battery", "W", "power", 22, "i16", -1, input = true},
  {"battery_temperature", "Battery temperature", "°C", "temperature", 24, "i16", 1, input = true},
  {"battery", "Battery", "%", "battery", 28, "u16", 1, input = true},
  {"grid", "Power from the grid", "W", "power", 70, "i32l", -1, input = true},
  {"solar_total", "Solar energy in total", "kWh", "energy", 148, "u32l", 0.1, input = true},
}, after = function(v)
  if v.solar_1 then show("solar", (v.solar_1 or 0) + (v.solar_2 or 0), {name = "Solar power", unit = "W", class = "power"}) end
end}
