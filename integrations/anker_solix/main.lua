--@use registers
registers{who = "The battery", input = true, values = {
  {"battery_power", "Power from the battery", "W", "power", 10008, "i32", 1, model = "Solarbank Max"},
  {"grid", "Power from the grid", "W", "power", 10012, "i32", 1, model = "Solarbank Max"},
  {"battery", "Battery", "%", "battery", 10014, "u16", 1},
  {"solar_own", "Solar power, own panels", "W", "power", 10002, "i32", 1, model = "Solarbank Max"},
  {"solar_other", "Solar power, other inverters", "W", "power", 10004, "i32", 1, model = "Solarbank Max"},
  {"solar_total", "Solar energy in total", "kWh", "energy", 10018, "u32", 0.1, model = "Solarbank Max"},
  {"charged", "Charged in total", "kWh", "energy", 10262, "u32", 0.1, model = "Solarbank Max"},
  {"discharged", "Discharged in total", "kWh", "energy", 10264, "u32", 0.1, model = "Solarbank Max"},
  {"battery_power", "Power from the battery", "W", "power", 10008, "i32l", 1, model = "X1"},
  {"grid", "Power from the grid", "W", "power", 10644, "i32l", 1, model = "X1"},
  {"solar", "Solar power", "W", "power", 10183, "i32l", 1, model = "X1"},
}, after = function(v) if option("model") ~= "X1" then show("solar", (v.solar_own or 0) + (v.solar_other or 0), {name = "Solar power", unit = "W", class = "power"}) end end}
