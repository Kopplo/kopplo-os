--@use web
poll{who = "WeatherFlow", denied = "WeatherFlow refuses the token", request = function()
  return {url = "https://swd.weatherflow.com/swd/rest/observations/station/" .. trim(kopplo.setting("station")) .. "?token=" .. trim(kopplo.setting("token"))}
end, use = function(d)
  local o = pick(d, "obs.1")
  if type(o) ~= "table" then return "not understood" end
  show_all(o, {{"air_temperature", "temperature", "Temperature", "°C", "temperature"}, {"feels_like", "feels_like", "Feels like", "°C", "temperature"}, {"dew_point", "dew_point", "Dew point", "°C", "temperature"}, {"relative_humidity", "humidity", "Humidity", "%", "humidity"},
    {"wind_avg", "wind", "Wind", "m/s", "wind_speed"}, {"wind_gust", "gust", "Gusts", "m/s", "wind_speed"}, {"wind_direction", "wind_direction", "Wind direction", "°", "wind_direction"},
    {"precip_accum_last_1hr", "rain_hour", "Rain, last hour", "mm", "precipitation"}, {"precip_accum_local_day", "rain_today", "Rain today", "mm", "precipitation"},
    {"sea_level_pressure", "pressure", "Air pressure", "hPa", "atmospheric_pressure"}, {"pressure_trend", "pressure_trend", "Trend of the air pressure"}, {"solar_radiation", "sun", "Sunshine", "W/m²", "irradiance"}, {"uv", "uv", "UV index"}, {"brightness", "light", "Light", "lx", "illuminance"},
    {"lightning_strike_count_last_1hr", "lightning", "Lightning, last hour"}, {"lightning_strike_last_distance", "lightning_distance", "Distance of the last lightning", "km", "distance"}})
end}
