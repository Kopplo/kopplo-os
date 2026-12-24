--@use web
poll{who = "The SmartBridge", url = "http://" .. trim(kopplo.setting("address")) .. "/meter/now", use = function(d)
  local e = d.elec
  if type(e) ~= "table" or not pick(e, "power.now.value") then return "not understood" end
  show("grid", e.power.now.value, {name = "Power from the grid", unit = "W", class = "power"})
  local bought, sold = pick(e, "import.now.value"), pick(e, "export.now.value")
  show("bought", bought and bought / 1000, {name = "Bought in total", unit = "kWh", class = "energy"})
  show("sold", sold and sold / 1000, {name = "Sold in total", unit = "kWh", class = "energy"})
end}
