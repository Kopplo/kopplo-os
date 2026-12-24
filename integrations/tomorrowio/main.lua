--@use web
local lat, lon = kopplo.setting("latitude"), kopplo.setting("longitude")
poll{who = "Tomorrow.io", denied = "Tomorrow.io refuses the key", url = ("https://api.tomorrow.io/v4/weather/realtime?location=%s,%s&units=metric&apikey=%s"):format(lat, lon, trim(kopplo.setting("key"))), use = function(d)
  local v = pick(d, "data.values")
  if type(v) ~= "table" then return "not understood" end
  show_all(v, {
    {"temperature", "temperature", "Temperature", "°C", "temperature"}, {"temperatureApparent", "feels", "Feels like", "°C", "temperature"}, {"dewPoint", "dew", "Dew point", "°C", "temperature"},
    {"humidity", "humidity", "Humidity", "%", "humidity"}, {"windSpeed", "wind", "Wind", "m/s", "wind_speed"}, {"windGust", "gust", "Gusts", "m/s", "wind_speed"}, {"windDirection", "direction", "Wind direction", "°"},
    {"rainIntensity", "rain", "Rain", "mm/h", "precipitation_intensity"}, {"snowIntensity", "snow", "Snow", "mm/h", "precipitation_intensity"}, {"precipitationProbability", "chance", "Chance of rain or snow", "%"},
    {"cloudCover", "clouds", "Clouds", "%"}, {"visibility", "sight", "Sight", "km", "distance"}, {"uvIndex", "uv", "UV index"}, {"pressureSurfaceLevel", "pressure", "Pressure", "hPa", "atmospheric_pressure"}})
end}
