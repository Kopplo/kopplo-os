--@use web
local host = "http://" .. trim(kopplo.setting("address"))

poll{who = "The YouLess", url = host .. "/e", use = function(d)
  local e = type(d[1]) == "table" and d[1] or d                  -- the LS110 has only /a, which newer firmware also gives here
  if type(e.pwr) ~= "number" then return "not understood" end
  show_all(e, {
    {"pwr", "power", "Power from the grid", "W", "power"},
    {"p1", "bought_1", "Energy bought, low tariff", "kWh", "energy"}, {"p2", "bought_2", "Energy bought, normal tariff", "kWh", "energy"},
    {"n1", "sold_1", "Energy sold, low tariff", "kWh", "energy"}, {"n2", "sold_2", "Energy sold, normal tariff", "kWh", "energy"},
    {"gas", "gas", "Gas in total", "m³", "gas"}, {"wtr", "water", "Water in total", "m³", "water"},
    {"ps0", "extra_power", "Power, extra meter", "W", "power"}, {"cs0", "extra_energy", "Energy, extra meter", "kWh", "energy"},
  })
  if e.p1 and e.p2 then show("bought", tonumber(string.format("%.3f", e.p1 + e.p2)), {name = "Energy bought", unit = "kWh", class = "energy"}) end
  if e.n1 and e.n2 then show("sold", tonumber(string.format("%.3f", e.n1 + e.n2)), {name = "Energy sold", unit = "kWh", class = "energy"}) end
end}
-- Only the LS120 with newer firmware tells the phases.
kopplo.every(30, function() request({url = host .. "/f", timeout = 5}, function(d)
  if not d then return end
  for i = 1, 3 do show_all(d, {{"l" .. i, "power_" .. i, "Power, phase " .. i, "W", "power"}, {"v" .. i, "voltage_" .. i, "Voltage, phase " .. i, "V", "voltage"}, {"i" .. i, "current_" .. i, "Current, phase " .. i, "A", "current"}}) end
end) end)
