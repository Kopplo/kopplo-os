--@use several
local base = "http://" .. trim(kopplo.setting("address")) .. ":" .. math.floor(kopplo.setting("port")) .. "/api/v1/"
local PHASES = {[74] = {"power_1", "Power, phase 1", "kW", "power"}, [75] = {"power_2", "Power, phase 2", "kW", "power"}, [76] = {"power_3", "Power, phase 3", "kW", "power"}, [77] = {"sold_1", "Sold now, phase 1", "kW", "power"}, [78] = {"sold_2", "Sold now, phase 2", "kW", "power"}, [79] = {"sold_3", "Sold now, phase 3", "kW", "power"},
  [100] = {"current_1", "Current 1", "A", "current"}, [101] = {"current_2", "Current 2", "A", "current"}, [102] = {"current_3", "Current 3", "A", "current"}, [103] = {"voltage_1", "Voltage 1", "V", "voltage"}, [104] = {"voltage_2", "Voltage 2", "V", "voltage"}, [105] = {"voltage_3", "Voltage 3", "V", "voltage"}}
poll{who = "P1 Monitor", ask = several(request), request = function() return {list = {{url = base .. "smartmeter?limit=1&json=object"}, {url = base .. "status?json=object"}, {url = "" .. base:gsub("v1/$", "v2/") .. "watermeter/day?limit=1&json=object"}}} end, use = function(d)
  local m = d[1][1]
  if type(m) ~= "table" or not m.CONSUMPTION_W then return "not understood" end
  show("grid", m.CONSUMPTION_W - (m.PRODUCTION_W or 0), {name = "Power from the grid", unit = "W", class = "power"})
  show("bought", (m.CONSUMPTION_KWH_LOW or 0) + (m.CONSUMPTION_KWH_HIGH or 0), {name = "Bought in total", unit = "kWh", class = "energy"})
  show("sold", (m.PRODUCTION_KWH_LOW or 0) + (m.PRODUCTION_KWH_HIGH or 0), {name = "Sold in total", unit = "kWh", class = "energy"})
  show("tariff", m.TARIFCODE == "P" and "High" or "Low", {name = "Tariff now"})
  if m.CONSUMPTION_GAS_M3 and m.CONSUMPTION_GAS_M3 > 0 then show("gas", m.CONSUMPTION_GAS_M3, {name = "Gas", unit = "m³", class = "gas"}) end
  for _, x in ipairs(d[2]) do
    local p = PHASES[x.STATUS_ID]
    if p then show(p[1], tonumber(x.STATUS), {name = p[2], unit = p[3], class = p[4]}) end
  end
  local w = d[3][1]
  if type(w) == "table" and w.WATERMETER_CONSUMPTION_TOTAL_M3 then
    show("water", w.WATERMETER_CONSUMPTION_TOTAL_M3, {name = "Water in total", unit = "m³", class = "water"})
    show("water_today", w.WATERMETER_CONSUMPTION_LITER, {name = "Water today", unit = "L", class = "water"})
  end
end}
