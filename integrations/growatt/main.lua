--@use registers
registers{who = "The inverter", input = true, values = {
  {"solar", "Solar power", "W", "power", 3001, "u32", 0.1},
  {"inverter", "Power from the inverter", "W", "power", 3023, "u32", 0.1},
  {"grid_in", "Power bought", "W", "power", 3041, "u32", 0.1},
  {"grid_out", "Power sold", "W", "power", 3043, "u32", 0.1},
  {"house", "Power to the house", "W", "power", 3045, "u32", 0.1},
  {"solar_today", "Solar energy today", "kWh", "energy", 3049, "u32", 0.1},
  {"solar_total", "Solar energy in total", "kWh", "energy", 3053, "u32", 0.1},
  {"bought", "Energy bought", "kWh", "energy", 3069, "u32", 0.1},
  {"sold", "Energy sold", "kWh", "energy", 3073, "u32", 0.1},
  {"battery", "Battery", "%", "battery", 3171, "u16", 1},
  {"discharge", "Battery gives", "W", "power", 3178, "u32", 0.1},
  {"charge", "Battery takes", "W", "power", 3180, "u32", 0.1},
  {"discharged", "Discharged in total", "kWh", "energy", 3127, "u32", 0.1},
  {"charged", "Charged in total", "kWh", "energy", 3131, "u32", 0.1},
  {"temperature", "Inverter temperature", "°C", "temperature", 3093, "u16", 0.1},
}, after = function(v)
  if v.grid_in and v.grid_out then show("grid", v.grid_in - v.grid_out, {name = "Power from the grid", unit = "W", class = "power"}) end
end}
