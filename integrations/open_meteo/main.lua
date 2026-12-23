local INTERVAL = 30 * 60
local fails = 0

kopplo.entity{key = "temperature", name = "Outdoor temperature", unit = "°C", class = "temperature"}
kopplo.entity{key = "wind_speed", name = "Wind speed", unit = "m/s", class = "wind_speed"}
kopplo.entity{key = "condition", name = "Weather"}
kopplo.entity{key = "temperature_forecast", name = "Temperature forecast", unit = "°C", class = "temperature"}
kopplo.entity{key = "solar_forecast", name = "Solar radiation forecast", unit = "W/m²", class = "irradiance"}

-- WMO weather codes in words
local WEATHER = {[0] = "Clear sky", "Mostly clear", "Partly cloudy", "Overcast", [45] = "Fog", [48] = "Freezing fog", [51] = "Light drizzle", [53] = "Drizzle", [55] = "Heavy drizzle",
  [56] = "Freezing drizzle", [57] = "Freezing drizzle", [61] = "Light rain", [63] = "Rain", [65] = "Heavy rain", [66] = "Freezing rain", [67] = "Freezing rain", [71] = "Light snowfall",
  [73] = "Snowfall", [75] = "Heavy snowfall", [77] = "Snow grains", [80] = "Light rain showers", [81] = "Rain showers", [82] = "Heavy rain showers", [85] = "Snow showers",
  [86] = "Heavy snow showers", [95] = "Thunderstorm", [96] = "Thunderstorm with hail", [99] = "Thunderstorm with hail"}

local url = string.format(
  "https://api.open-meteo.com/v1/forecast?latitude=%.4f&longitude=%.4f"
  .. "&current=temperature_2m,weather_code,wind_speed_10m&hourly=temperature_2m,shortwave_radiation"
  .. "&forecast_hours=48&wind_speed_unit=ms&timeformat=unixtime",
  kopplo.setting("latitude"), kopplo.setting("longitude"))

local function series(times, values)
  local out = {}
  for i, t in ipairs(times) do
    if values[i] then out[#out + 1] = {t, t + 3600, values[i]} end
  end
  return out
end

local fetch

local function failed(why)
  fails = fails + 1
  kopplo.status("No weather data: %s", why)
  if fails == 4 then                      -- old weather is worse than none
    for _, k in ipairs{"temperature", "wind_speed", "condition"} do kopplo.update(k, nil) end
  end
  kopplo.after(math.min(60 * 2 ^ fails, INTERVAL), fetch)
end

function fetch()
  kopplo.http({url = url}, function(res)
    if res.status ~= 200 then return failed(res.error or res.status) end
    local d = kopplo.json_decode(res.body)
    if type(d) ~= "table" or not d.current or not d.hourly then return failed("unexpected answer") end
    kopplo.update("temperature", d.current.temperature_2m)
    kopplo.update("wind_speed", d.current.wind_speed_10m)
    kopplo.update("condition", WEATHER[math.tointeger(d.current.weather_code)])
    kopplo.series("temperature_forecast", series(d.hourly.time, d.hourly.temperature_2m))
    kopplo.series("solar_forecast", series(d.hourly.time, d.hourly.shortwave_radiation))
    kopplo.update("temperature_forecast", d.hourly.temperature_2m[1])
    kopplo.update("solar_forecast", d.hourly.shortwave_radiation[1])
    fails = 0
    kopplo.status()
    kopplo.after(INTERVAL, fetch)
  end)
end

kopplo.after(1, fetch)
