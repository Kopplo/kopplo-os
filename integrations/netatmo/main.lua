--@use oauth
local cloud = oauth{who = "Netatmo", url = "https://api.netatmo.com/oauth2/token", id = trim(kopplo.setting("id")), secret = trim(kopplo.setting("secret")), refresh = kopplo.setting("refresh")}
local VALUES = {
  {"dashboard_data.Temperature", "temperature", "Temperature", "°C", "temperature"}, {"dashboard_data.Humidity", "humidity", "Humidity", "%", "humidity"}, {"dashboard_data.CO2", "co2", "Carbon dioxide", "ppm", "carbon_dioxide"}, {"dashboard_data.Noise", "noise", "Noise", "dB", "sound_pressure"},
  {"dashboard_data.Pressure", "pressure", "Air pressure", "hPa", "atmospheric_pressure"}, {"dashboard_data.Rain", "rain", "Rain now", "mm", "precipitation"}, {"dashboard_data.sum_rain_1", "rain_hour", "Rain, last hour", "mm", "precipitation"}, {"dashboard_data.sum_rain_24", "rain_today", "Rain today", "mm", "precipitation"},
  {"dashboard_data.WindStrength", "wind", "Wind", "km/h", "wind_speed"}, {"dashboard_data.GustStrength", "gust", "Gusts", "km/h", "wind_speed"}, {"dashboard_data.WindAngle", "wind_direction", "Wind direction", "°", "wind_direction"}, {"battery_percent", "battery", "Battery", "%", "battery"},
}
local MODELS = {NAMain = "Indoor station", NAModule1 = "Outdoor module", NAModule2 = "Wind gauge", NAModule3 = "Rain gauge", NAModule4 = "Indoor module", NHC = "Indoor air monitor"}
local function device(x, keys, place)
  local k = key_of(tostring(x._id):gsub(":", "")) .. "_"
  local about = {id = k:sub(1, -2), name = x.module_name or x.station_name or place or "Netatmo", model = MODELS[x.type]}
  for _, v in ipairs(VALUES) do keys[k .. v[2]] = true end
  if x.reachable == false then for _, v in ipairs(VALUES) do show(k .. v[2], nil) end
  else show_all(x, VALUES, k, about) end
end
for i, path in ipairs{"getstationsdata", "gethomecoachsdata"} do
  local keys = {}
  poll{who = "Netatmo", ask = cloud, url = "https://api.netatmo.com/api/" .. path, first = 1 + (i - 1) * 4, keys = keys, max_body = 131072, use = function(d)
    if type(pick(d, "body.devices")) ~= "table" then return "not understood" end
    for _, x in ipairs(d.body.devices) do
      device(x, keys)
      for _, m in ipairs(type(x.modules) == "table" and x.modules or {}) do device(m, keys, x.station_name) end
    end
  end,
  -- An account without that kind of device answers 403 or an empty list.
  }
end
