--@use web
local host = "http://" .. trim(kopplo.setting("address"))
local COMMON = {
  ["0x02"] = {"temperature", "Temperature", "°C", "temperature"}, ["0x03"] = {"dew_point", "Dew point", "°C", "temperature"}, ["3"] = {"feels_like", "Feels like", "°C", "temperature"}, ["0x07"] = {"humidity", "Humidity", "%", "humidity"},
  ["0x0B"] = {"wind", "Wind", "m/s", "wind_speed"}, ["0x0C"] = {"gust", "Gusts", "m/s", "wind_speed"}, ["0x19"] = {"gust_today", "Strongest gust today", "m/s", "wind_speed"}, ["0x0A"] = {"wind_direction", "Wind direction", "°", "wind_direction"},
  ["0x15"] = {"sun", "Sunshine", "W/m²", "irradiance"}, ["0x17"] = {"uv", "UV index"}, ["0x0D"] = {"rain_event", "Rain, this time", "mm", "precipitation"}, ["0x0E"] = {"rain_rate", "Rain now", "mm/h", "precipitation_intensity"},
  ["0x10"] = {"rain_today", "Rain today", "mm", "precipitation"}, ["0x11"] = {"rain_week", "Rain this week", "mm", "precipitation"}, ["0x12"] = {"rain_month", "Rain this month", "mm", "precipitation"}, ["0x13"] = {"rain_year", "Rain this year", "mm", "precipitation"},
}
-- "5.4 m/s", "56%", or a number with the unit beside it, in whatever unit the owner has chosen on the gateway.
local function read(text, unit)
  local x, u = tostring(text or ""):match("^%s*(-?[%d.]+)%s*(.-)%s*$")
  x = tonumber(x)
  if not x then return nil end
  u = u ~= "" and u or unit or ""
  if u == "F" then x = (x - 32) / 1.8 elseif u == "km/h" then x = x / 3.6 elseif u == "mph" then x = x * 0.44704 elseif u == "knots" then x = x * 0.514444
  elseif u:find("^in/Hr") or u == "in" then x = x * 25.4 elseif u == "inHg" then x = x * 33.8639 elseif u == "mmHg" then x = x * 1.33322 elseif u == "Klux" then x = x * 7.9 elseif u == "Kfc" then x = x * 85 elseif u == "mi" then x = x * 1.60934 end
  return tonumber(string.format("%.1f", x))
end
poll{who = "The gateway", url = host .. "/get_livedata_info", use = function(d)
  if type(d.common_list) ~= "table" and type(d.wh25) ~= "table" then return "not understood" end
  for _, part in ipairs{"common_list", "piezoRain", "rain"} do
    for _, x in ipairs(type(d[part]) == "table" and d[part] or {}) do
      local c = COMMON[x.id]
      if c then show(c[1], read(x.val, x.unit), {name = c[2], unit = c[3], class = c[4]}) end
    end
  end
  local inside = pick(d, "wh25.1")
  if inside then
    show("indoor", read(inside.intemp, inside.unit), {name = "Temperature inside", unit = "°C", class = "temperature"})
    show("indoor_humidity", read(inside.inhumi), {name = "Humidity inside", unit = "%", class = "humidity"})
    show("pressure", read(inside.rel), {name = "Air pressure", unit = "hPa", class = "atmospheric_pressure"})
  end
  local co2 = pick(d, "co2.1")
  if co2 then show("co2", read(co2.CO2), {name = "Carbon dioxide", unit = "ppm", class = "carbon_dioxide"}) end
  local flash = pick(d, "lightning.1")
  if flash then
    show("lightning", read(flash.count), {name = "Lightning today"})
    show("lightning_distance", read(flash.distance), {name = "Distance of the last lightning", unit = "km", class = "distance"})
  end
  -- Extra sensors, by channel.
  for part, kind in pairs{ch_aisle = "Sensor", ch_soil = "Soil", ch_temp = "Temperature sensor", ch_leaf = "Leaf", ch_pm25 = "Air", ch_leak = "Leak"} do
    for _, x in ipairs(type(d[part]) == "table" and d[part] or {}) do
      if x.channel then
        local k = part:sub(4) .. "_" .. key_of("c" .. x.channel)
        local about = {id = k, name = x.name and x.name ~= "" and x.name or kind .. " " .. x.channel}
        show(k .. "_temperature", read(x.temp, x.unit), {name = "Temperature", unit = "°C", class = "temperature", device = about})
        show(k .. "_humidity", read(x.humidity), {name = part == "ch_soil" and "Soil moisture" or part == "ch_leaf" and "Leaf wetness" or "Humidity", unit = "%", class = part == "ch_soil" and "moisture" or "humidity", device = about})
        show(k .. "_pm25", read(x.PM25), {name = "Particles PM2.5", unit = "µg/m³", class = "pm25", device = about})
        if part == "ch_leak" and x.status then show(k .. "_leak", x.status ~= "Normal", {name = "Leak", type = "binary_sensor", class = "moisture", device = about}) end
      end
    end
  end
end}
