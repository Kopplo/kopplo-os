--@use web
local lat, lon = kopplo.setting("latitude"), kopplo.setting("longitude")
local NAMES = {PM1 = {"PM1", "µg/m³", "pm1"}, PM25 = {"PM2.5", "µg/m³", "pm25"}, PM10 = {"PM10", "µg/m³", "pm10"}, HUMIDITY = {"Humidity", "%", "humidity"}, PRESSURE = {"Pressure", "hPa", "atmospheric_pressure"},
  TEMPERATURE = {"Temperature", "°C", "temperature"}, CO = {"Carbon monoxide", "µg/m³"}, NO2 = {"Nitrogen dioxide", "µg/m³", "nitrogen_dioxide"}, O3 = {"Ozone", "µg/m³", "ozone"}, SO2 = {"Sulphur dioxide", "µg/m³", "sulphur_dioxide"}}
poll{who = "Airly", denied = "Airly refuses the key", max_body = 262144, url = ("https://airapi.airly.eu/v2/measurements/point?lat=%s&lng=%s"):format(lat, lon), headers = {apikey = trim(kopplo.setting("key")), Accept = "application/json", ["Accept-Language"] = "en"}, use = function(d)
  local values = pick(d, "current.values")
  if type(values) ~= "table" then return "not understood" end
  if not values[1] then return "no sensor near this place" end
  for _, v in ipairs(values) do
    local n = NAMES[v.name]
    if n then show(v.name:lower(), v.value, {name = n[1], unit = n[2], class = n[3]}) end
  end
  show("index", pick(d, "current.indexes.1.value"), {name = "Air quality index (CAQI)", class = "aqi"})
  local level = pick(d, "current.indexes.1.level")
  show("level", level and level:sub(1, 1) .. level:sub(2):lower():gsub("_", " "), {name = "Pollution"})
  show("advice", pick(d, "current.indexes.1.advice"), {name = "Advice"})
end}
