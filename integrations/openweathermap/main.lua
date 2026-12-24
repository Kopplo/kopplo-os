--@use web
local place = string.format("?lat=%.4f&lon=%.4f&units=metric&appid=%s", kopplo.setting("latitude"), kopplo.setting("longitude"), trim(kopplo.setting("key")))
poll{who = "OpenWeather", denied = "OpenWeather refuses the key", url = "https://api.openweathermap.org/data/2.5/weather" .. place, use = function(d)
  if type(d.main) ~= "table" then return "not understood" end
  show_all(d, {{"main.temp", "temperature", "Temperature", "°C", "temperature"}, {"main.feels_like", "feels_like", "Feels like", "°C", "temperature"}, {"main.humidity", "humidity", "Humidity", "%", "humidity"}, {"main.pressure", "pressure", "Air pressure", "hPa", "atmospheric_pressure"},
    {"wind.speed", "wind", "Wind", "m/s", "wind_speed"}, {"wind.gust", "gust", "Gusts", "m/s", "wind_speed"}, {"wind.deg", "wind_direction", "Wind direction", "°", "wind_direction"}, {"clouds.all", "clouds", "Clouds", "%"}, {"visibility", "visibility", "Visibility", "km", "distance", 0.001},
    {"weather.1.description", "condition", "Weather", nil, nil, function(s) return (s:gsub("^%l", string.upper)) end}})
  show("rain", tonumber(pick(d, "rain.1h")) or 0, {name = "Rain, last hour", unit = "mm", class = "precipitation"})
  show("snow", tonumber(pick(d, "snow.1h")) or 0, {name = "Snow, last hour", unit = "mm", class = "precipitation"})
end}
poll{who = "OpenWeather", denied = "OpenWeather refuses the key", url = "https://api.openweathermap.org/data/2.5/air_pollution" .. place, first = 3, every = 1800, keys = {air = true, pm25 = true, pm10 = true, ozone = true, no2 = true}, use = function(d)
  local a = pick(d, "list.1")
  if type(a) ~= "table" then return "not understood" end
  show("air", ({"Good", "Fair", "Moderate", "Poor", "Very poor"})[tonumber(pick(a, "main.aqi"))], {name = "Quality of the air", type = "sensor"})
  show_all(a, {{"components.pm2_5", "pm25", "Particles PM2.5", "µg/m³", "pm25"}, {"components.pm10", "pm10", "Particles PM10", "µg/m³", "pm10"}, {"components.o3", "ozone", "Ozone", "µg/m³", "ozone"}, {"components.no2", "no2", "Nitrogen dioxide", "µg/m³", "nitrogen_dioxide"}})
end}
