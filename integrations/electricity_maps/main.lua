--@use web
local headers = {["auth-token"] = trim(kopplo.setting("key"))}
local where = string.format("?lat=%.3f&lon=%.3f", kopplo.setting("latitude"), kopplo.setting("longitude"))
poll{who = "Electricity Maps", denied = "Electricity Maps refuses the key", url = "https://api.electricitymaps.com/v3/carbon-intensity/latest" .. where, headers = headers, keys = {carbon = true, zone = true}, use = function(d)
  if not tonumber(d.carbonIntensity) then return tostring(d.error or d.message or "not understood") end
  show("carbon", d.carbonIntensity, {name = "Carbon dioxide", unit = "gCO₂eq/kWh"})
  show("zone", tostring(d.zone), {name = "Area", type = "sensor"})
end}
poll{who = "Electricity Maps", denied = "Electricity Maps refuses the key", first = 4, url = "https://api.electricitymaps.com/v3/power-breakdown/latest" .. where, headers = headers, keys = {fossil_free = true, renewable = true}, use = function(d)
  if not tonumber(d.fossilFreePercentage) then return end          -- not in every subscription
  show("fossil_free", d.fossilFreePercentage, {name = "Without fossil fuel", unit = "%"})
  show("renewable", tonumber(d.renewablePercentage), {name = "Renewable", unit = "%"})
end}
