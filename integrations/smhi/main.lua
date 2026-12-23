local INTERVAL, fails = 30 * 60, 0
local function sensor(key, name, unit, class) kopplo.entity{key = key, name = name, unit = unit, class = class} end
sensor("temperature", "Outdoor temperature", "°C", "temperature")
sensor("condition", "Weather")
sensor("rain", "Rain or snow", "mm/h", "precipitation_intensity")
sensor("wind", "Wind speed", "m/s", "wind_speed")
sensor("gust", "Wind gusts", "m/s", "wind_speed")
sensor("humidity", "Outdoor humidity", "%", "humidity")
sensor("temperature_forecast", "Temperature forecast", "°C", "temperature")
sensor("rain_forecast", "Rain forecast", "mm/h", "precipitation_intensity")
local NOW = {"temperature", "condition", "rain", "wind", "gust", "humidity"}

local SYMBOL = {"Clear sky", "Nearly clear sky", "Variable cloudiness", "Half clear sky", "Cloudy", "Overcast", "Fog",
  "Light rain showers", "Rain showers", "Heavy rain showers", "Thunderstorm", "Light sleet showers", "Sleet showers", "Heavy sleet showers",
  "Light snow showers", "Snow showers", "Heavy snow showers", "Light rain", "Rain", "Heavy rain", "Thunder", "Light sleet", "Sleet", "Heavy sleet",
  "Light snowfall", "Snowfall", "Heavy snowfall"}

local url = string.format("https://opendata-download-metfcst.smhi.se/api/category/snow1g/version/1/geotype/point/lon/%.4f/lat/%.4f/data.json",
  kopplo.setting("longitude"), kopplo.setting("latitude"))

-- "2026-12-23T07:00:00Z" as seconds since 1970
local function epoch(s)
  local y, m, d, h = s:match("^(%d+)-(%d+)-(%d+)T(%d+):")
  if not y then return end
  y, m, d = tonumber(y), tonumber(m), tonumber(d)
  if m <= 2 then y, m = y - 1, m + 12 end
  return (365 * y + y // 4 - y // 100 + y // 400 + (153 * (m - 3) + 2) // 5 + d - 719469) * 86400 + tonumber(h) * 3600
end
local function real(v) return type(v) == "number" and v ~= 9999 and v or nil end

local fetch
local function failed(why)
  fails = fails + 1
  kopplo.status("No weather data: %s", why)
  if fails == 4 then for _, k in ipairs(NOW) do kopplo.update(k, nil) end end
  kopplo.after(math.min(60 * 2 ^ fails, INTERVAL), fetch)
end

function fetch()
  kopplo.http({url = url, timeout = 20, max_body = 200000}, function(res)
    if res.status == 404 then return failed("SMHI has no forecast for this place") end
    if res.status ~= 200 then return failed(res.error or res.status) end
    local now, temp, rain, current = kopplo.now(), {}, {}
    -- One hour at a time, so that ten days of forecast never lie in memory as tables.
    for time, data in res.body:gmatch('"time"%s*:%s*"([^"]+)".-"data"%s*:%s*(%b{})') do
      local at = epoch(time)
      if not at or #temp >= 48 or (#temp > 0 and at ~= temp[#temp][2]) then break end
      if not now or at + 3600 > now then
        local d = kopplo.json_decode(data)
        if not d then break end
        current = current or d
        local t, r = real(d.air_temperature), real(d.precipitation_amount_median)
        if not t then break end
        temp[#temp + 1] = {at, at + 3600, t}
        if r then rain[#rain + 1] = {at - 3600, at, r} end      -- the amount is for the hour before
      end
    end
    if not current then return failed("unexpected answer") end
    kopplo.update("temperature", real(current.air_temperature))
    kopplo.update("condition", SYMBOL[current.symbol_code])
    kopplo.update("rain", real(current.precipitation_amount_median))
    kopplo.update("wind", real(current.wind_speed))
    kopplo.update("gust", real(current.wind_speed_of_gust))
    kopplo.update("humidity", real(current.relative_humidity))
    kopplo.series("temperature_forecast", temp)
    kopplo.series("rain_forecast", rain)
    kopplo.update("temperature_forecast", temp[1][3])
    kopplo.update("rain_forecast", rain[1] and rain[1][3])
    fails = 0
    kopplo.status()
    kopplo.after(INTERVAL, fetch)
  end)
end
kopplo.after(1, fetch)
