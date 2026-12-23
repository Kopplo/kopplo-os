--@use web
local host = "http://" .. trim(kopplo.setting("address"))
local pw = option("password")
local headers = pw and pw ~= "" and {Authorization = "Basic " .. kopplo.base64("admin:" .. pw)} or nil
poll{who = "The OpenDTU", url = host .. "/api/livedata/status", headers = headers, use = function(d)
  if type(d.total) ~= "table" then return "not understood" end
  show_all(d.total, {{"Power.v", "solar", "Solar power", "W", "power"}, {"YieldDay.v", "solar_today", "Solar energy today", "kWh", "energy", 0.001}, {"YieldTotal.v", "solar_total", "Solar energy in total", "kWh", "energy"}})
  for _, i in ipairs(type(d.inverters) == "table" and d.inverters or {}) do
    if i.serial then
      local k = key_of(i.serial)
      show_all(i, {{"reachable", k .. "_reachable", "In contact", nil, "connectivity", type = "binary_sensor"}, {"producing", k .. "_producing", "Producing", nil, "power", type = "binary_sensor"}, {"limit_relative", k .. "_limit", "Limit", "%"}}, "", {id = k, name = i.name or "Inverter"})
    end
  end
end}
