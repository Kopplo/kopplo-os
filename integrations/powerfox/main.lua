--@use web
local headers = {Authorization = "Basic " .. kopplo.base64(trim(kopplo.setting("user")) .. ":" .. kopplo.setting("password"))}
local base, known = "https://backend.powerfox.energy/api/2.0/my/", {}
local function meter(x, n)
  local k = key_of("p" .. tostring(x.DeviceId):sub(-6)) .. "_"
  local about = {id = k:sub(1, -2), name = x.Name or "poweropti"}
  poll{who = "Powerfox", denied = "Powerfox refuses the login", first = 2 + n * 2, url = base .. x.DeviceId .. "/current?unit=kwh", headers = headers, use = function(d)
    if d.Outdated == nil and d.Watt == nil then return "not understood" end
    show(k .. "contact", d.Outdated ~= true, {name = "In contact", type = "binary_sensor", class = "connectivity", device = about})
    show_all(d, {{"Watt", "power", "Power, plus is buying", "W", "power"}, {"A_Plus", "energy", "Energy from the grid", "kWh", "energy"}, {"A_Plus_HT", "energy_1", "Energy, high tariff", "kWh", "energy"}, {"A_Plus_NT", "energy_2", "Energy, low tariff", "kWh", "energy"}, {"A_Minus", "energy_out", "Energy to the grid", "kWh", "energy"},
      {"CubicMeter", "water", "Water", "m³", "water"}, {"CubicMeterWarm", "water_warm", "Warm water", "m³", "water"}, {"CubicMeterCold", "water_cold", "Cold water", "m³", "water"}, {"KiloWattHour", "heat", "Heat", "kWh", "energy"}}, k, about)
  end}
end
poll{who = "Powerfox", denied = "Powerfox refuses the login", every = 3600, keys = {}, url = base .. "all/devices", headers = headers, use = function(d)
  local n = 0
  for _, x in ipairs(d) do if type(x) == "table" and x.DeviceId and not known[x.DeviceId] then known[x.DeviceId], n = true, n + 1 meter(x, n) end end
end}
