--@use registers
registers{who = "The GX device", values = {
  {"grid_1", "Power from the grid, phase 1", "W", "power", 820, "i16", 1},
  {"grid_2", "Power from the grid, phase 2", "W", "power", 821, "i16", 1},
  {"grid_3", "Power from the grid, phase 3", "W", "power", 822, "i16", 1},
  {"house_1", "House, phase 1", "W", "power", 817, "u16", 1},
  {"house_2", "House, phase 2", "W", "power", 818, "u16", 1},
  {"house_3", "House, phase 3", "W", "power", 819, "u16", 1},
  {"battery_power", "Power from the battery", "W", "power", 842, "i16", -1},
  {"battery", "Battery", "%", "battery", 843, "u16", 1},
  {"battery_volts", "Battery voltage", "V", "voltage", 840, "u16", 0.1},
  {"solar_dc", "Solar power from the chargers", "W", "power", 850, "u16", 1},
  {"pv_1", "Solar power, phase 1", "W", "power", 808, "u16", 1},
  {"pv_2", "Solar power, phase 2", "W", "power", 809, "u16", 1},
  {"pv_3", "Solar power, phase 3", "W", "power", 810, "u16", 1},
  {"pv_4", "Solar power on the grid side, phase 1", "W", "power", 811, "u16", 1},
  {"pv_5", "Solar power on the grid side, phase 2", "W", "power", 812, "u16", 1},
  {"pv_6", "Solar power on the grid side, phase 3", "W", "power", 813, "u16", 1},
  {"grid_target", "Power to keep from the grid", "W", "power", 2700, "i16", 1, min = -10000, max = 10000, step = 10},
  {"battery_least", "Keep in the battery", "%", nil, 2901, "u16", 0.1, min = 0, max = 100, step = 5},
}, after = function(v)
  local function sum(key, name, ...)
    local n, any = 0, false
    for _, k in ipairs{...} do if v[k] then n, any = n + v[k], true end end
    if any then show(key, n, {name = name, unit = "W", class = "power"}) end
  end
  sum("grid", "Power from the grid", "grid_1", "grid_2", "grid_3")
  sum("house", "Power to the house", "house_1", "house_2", "house_3")
  sum("solar", "Solar power", "solar_dc", "pv_1", "pv_2", "pv_3", "pv_4", "pv_5", "pv_6")
end}
