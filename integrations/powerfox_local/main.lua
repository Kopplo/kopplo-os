--@use web
local host = "http://" .. trim(kopplo.setting("address"))
poll{who = "The poweropti", denied = "The poweropti refuses the key", url = host .. "/value", headers = {["X-API-KEY"] = trim(kopplo.setting("key")), Accept = "application/json"}, use = function(d)
  if type(d.values) ~= "table" then return "not understood" end
  local v = {}
  for _, x in ipairs(d.values) do v[x.obis] = tonumber(x.value) end
  local function put(code, key, name, unit, class, f) if v[code] then show(key, v[code] * f, {name = name, unit = unit, class = class}) end end
  put("1.7.0", "power", "Power from the grid", "W", "power", 1)
  put("16.7.0", "power", "Power, plus is buying", "W", "power", 1)
  put("2.7.0", "power_out", "Power to the grid", "W", "power", 1)
  put("1.8.0", "energy", "Energy from the grid", "kWh", "energy", 0.001)
  put("1.8.1", "energy_1", "Energy, high tariff", "kWh", "energy", 0.001)
  put("1.8.2", "energy_2", "Energy, low tariff", "kWh", "energy", 0.001)
  put("2.8.0", "energy_out", "Energy to the grid", "kWh", "energy", 0.001)
end}
