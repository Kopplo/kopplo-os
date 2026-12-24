--@use web
local station = trim(option("station"))
local place = station ~= "" and station or string.format("geo:%.4f;%.4f", kopplo.setting("latitude"), kopplo.setting("longitude"))
poll{who = "The service", denied = "The service refuses the token", url = "https://api.waqi.info/feed/" .. place .. "/?token=" .. trim(kopplo.setting("token")), use = function(d)
  if type(d.data) ~= "table" then return tostring(d.data or "not understood") end
  local a = d.data
  show("index", tonumber(a.aqi), {name = "Air quality index", class = "aqi"})
  if tonumber(a.aqi) then show("level", a.aqi <= 50 and "Good" or a.aqi <= 100 and "Moderate" or a.aqi <= 150 and "Unhealthy for sensitive people" or a.aqi <= 200 and "Unhealthy" or a.aqi <= 300 and "Very unhealthy" or "Hazardous", {name = "Quality of the air", type = "sensor"}) end
  show_all(a, {{"city.name", "station", "Station"}, {"iaqi.pm25.v", "pm25", "Index of PM2.5"}, {"iaqi.pm10.v", "pm10", "Index of PM10"}, {"iaqi.o3.v", "ozone", "Index of ozone"}, {"iaqi.no2.v", "no2", "Index of nitrogen dioxide"}, {"iaqi.so2.v", "so2", "Index of sulphur dioxide"}, {"iaqi.co.v", "co", "Index of carbon monoxide"},
    {"iaqi.t.v", "temperature", "Temperature", "°C", "temperature"}, {"iaqi.h.v", "humidity", "Humidity", "%", "humidity"}, {"iaqi.p.v", "pressure", "Air pressure", "hPa", "atmospheric_pressure"}})
end}
