--@use web
local lat, lon = kopplo.setting("latitude"), kopplo.setting("longitude")
poll{who = "Buienradar", url = "https://data.buienradar.nl/2.0/feed/json", max_body = 200000, use = function(d)
  local best, near
  for _, s in ipairs(pick(d, "actual.stationmeasurements") or {}) do
    if tonumber(s.lat) and tonumber(s.lon) and tonumber(s.temperature) then
      local x = (s.lat - lat) ^ 2 + ((s.lon - lon) * 0.6) ^ 2
      if not near or x < near then best, near = s, x end
    end
  end
  if not best then return "not understood" end
  show("station", (best.stationname or ""):gsub("^Meetstation ", ""), {name = "Station", type = "sensor"})
  show_all(best, {{"temperature", "temperature", "Temperature", "°C", "temperature"}, {"feeltemperature", "feels_like", "Feels like", "°C", "temperature"}, {"groundtemperature", "ground", "Temperature at the ground", "°C", "temperature"}, {"humidity", "humidity", "Humidity", "%", "humidity"},
    {"windspeed", "wind", "Wind", "m/s", "wind_speed"}, {"windspeedBft", "wind_force", "Wind force", "Beaufort"}, {"windgusts", "gust", "Gusts", "m/s", "wind_speed"}, {"winddirectiondegrees", "wind_direction", "Wind direction", "°", "wind_direction"}, {"airpressure", "pressure", "Air pressure", "hPa", "atmospheric_pressure"},
    {"visibility", "visibility", "Visibility", "km", "distance", 0.001}, {"sunpower", "sun", "Sunshine", "W/m²", "irradiance"}, {"rainFallLastHour", "rain_hour", "Rain, last hour", "mm", "precipitation"}, {"rainFallLast24Hour", "rain_day", "Rain, 24 hours", "mm", "precipitation"}})
end}
