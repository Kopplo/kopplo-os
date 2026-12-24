--@use web
--@use time
local id = kopplo.setting("station"):match("%x+$") or kopplo.setting("station"):match("%x%x%x%x%x%x%x%x+") or ""
local CLASS = {["°C"] = "temperature", hPa = "atmospheric_pressure", ["m/s"] = "wind_speed", lx = "illuminance", ppm = "carbon_dioxide"}
poll{who = "openSenseMap", url = "https://api.opensensemap.org/boxes/" .. id, use = function(d)
  if type(d.sensors) ~= "table" then return "not understood" end
  local newest = 0
  for i, s in ipairs(d.sensors) do
    if i > 30 then break end
    local unit = s.unit and s.unit:gsub("^Pa$", "hPa"):gsub("^ºC$", "°C") or nil
    local title, v = tostring(s.title or "Value " .. i):sub(1, 40), tonumber(pick(s, "lastMeasurement.value"))
    if v and s.unit == "Pa" then v = v / 100 end
    local low = title:lower()
    local class = low:find("pm2.5", 1, true) and "pm25" or low:find("pm10", 1, true) and "pm10" or unit == "%" and (low:find("humid", 1, true) or low:find("feucht", 1, true)) and "humidity" or CLASS[unit or ""]
    show("s_" .. tostring(s._id or i):lower():gsub("[^%w]", "_"):sub(-24), v, {name = title, unit = unit, class = class})
    local t = epoch(pick(s, "lastMeasurement.createdAt") or "")
    if t and t > newest then newest = t end
  end
  show("measured", newest > 0 and newest or nil, {name = "Measured", class = "timestamp"})
end}
