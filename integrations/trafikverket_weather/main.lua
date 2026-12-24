--@use web
local function esc(s) return (tostring(s):gsub("[&<>'\"]", {["&"] = "&amp;", ["<"] = "&lt;", [">"] = "&gt;", ["'"] = "&apos;", ['"'] = "&quot;"})) end
local RAIN = {no = "None", rain = "Rain", freezing_rain = "Freezing rain", snow = "Snow", sleet = "Sleet", yes = "Yes"}
poll{who = "Trafikverket", denied = "Trafikverket refuses the key", request = function()
  return {url = "https://api.trafikinfo.trafikverket.se/v2/data.json", method = "POST", headers = {["Content-Type"] = "text/xml"}, body = "<REQUEST><LOGIN authenticationkey='" .. esc(trim(kopplo.setting("key"))) .. "'/><QUERY objecttype='WeatherMeasurepoint' namespace='road.weatherinfo' schemaversion='2.1' limit='1'><FILTER><EQ name='Name' value='" .. esc(trim(kopplo.setting("station"))) .. "'/></FILTER><INCLUDE>Name</INCLUDE><INCLUDE>Observation</INCLUDE></QUERY></REQUEST>"}
end, use = function(d)
  local r = pick(d, "RESPONSE.RESULT.1")
  if type(r) ~= "table" then return "not understood" end
  if r.ERROR then return tostring(pick(r, "ERROR.MESSAGE") or "not understood") end
  local o = pick(r, "WeatherMeasurepoint.1.Observation")
  if type(o) ~= "table" then return "no station with that name" end
  show_all(o, {{"Air.Temperature.Value", "temperature", "Temperature", "°C", "temperature"}, {"Air.RelativeHumidity.Value", "humidity", "Humidity", "%", "humidity"}, {"Air.Dewpoint.Value", "dew_point", "Dew point", "°C", "temperature"}, {"Air.VisibleDistance.Value", "visibility", "Visibility", "m", "distance"},
    {"Wind.1.Speed.Value", "wind", "Wind", "m/s", "wind_speed"}, {"Wind.1.Direction.Value", "wind_direction", "Wind direction", "°", "wind_direction"}, {"Aggregated30minutes.Wind.SpeedMax.Value", "gust", "Gusts, last half hour", "m/s", "wind_speed"},
    {"Weather.Precipitation", "precipitation", "Falling now", nil, nil, function(x) return RAIN[x] or tostring(x) end}, {"Aggregated30minutes.Precipitation.TotalWaterEquivalent.Value", "amount", "Rain and snow, last half hour", "mm", "precipitation"},
    {"Surface.Temperature.Value", "road_temperature", "Temperature of the road", "°C", "temperature"}, {"Surface.Ice", "ice", "Ice on the road", type = "binary_sensor"}, {"Surface.Snow", "snow", "Snow on the road", type = "binary_sensor"}, {"Surface.Water", "water", "Water on the road", type = "binary_sensor"}, {"Surface.IceDepth.Value", "ice_depth", "Ice, depth", "mm", "distance"}, {"Surface.SnowDepth.Solid.Value", "snow_depth", "Snow, depth", "mm", "distance"}, {"Surface.WaterDepth.Value", "water_depth", "Water, depth", "mm", "distance"}})
end}
