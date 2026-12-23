--@use contact
--@use time
-- https://api.met.no asks for a name that tells who is asking, at most four decimals, and not more often than needed.
local url = string.format("https://api.met.no/weatherapi/locationforecast/2.0/compact?lat=%.4f&lon=%.4f", kopplo.setting("latitude"), kopplo.setting("longitude"))
local WORDS = {clearsky = "Clear sky", fair = "Mostly clear", partlycloudy = "Partly cloudy", cloudy = "Overcast", fog = "Fog", lightrain = "Light rain", rain = "Rain", heavyrain = "Heavy rain",
  lightsleet = "Light sleet", sleet = "Sleet", heavysleet = "Heavy sleet", lightsnow = "Light snowfall", snow = "Snowfall", heavysnow = "Heavy snowfall"}
local function word(code)
  code = (code or ""):gsub("_%a+$", "")
  local thunder = code:find("andthunder", 1, true)
  code = code:gsub("andthunder", ""):gsub("showers", "")
  return thunder and "Thunderstorm" or WORDS[code]
end
local line, fetch = contact(), nil
local function again(seconds) kopplo.after(seconds + kopplo.random(1):byte(), fetch) end
fetch = function()
  kopplo.http({url = url, max_body = 131072, headers = {["User-Agent"] = "KopploOS github.com/Kopplo/kopplo-os"}}, function(res)
    if res.status ~= 200 then
      line.failed("No weather data: %s", res.error or "HTTP " .. res.status)
      return again(math.min(120 * 2 ^ math.min(line.count(), 4), 1800))
    end
    -- The answer is long, so it is read as a text, hour by hour.
    local now, temperature, rain, first = kopplo.now(), {}, {}, nil
    local at = res.body:find('{"time":', 1, true)
    while at do
      local next_at = res.body:find('{"time":', at + 8, true)
      local hour = res.body:sub(at, (next_at or #res.body + 1) - 1)
      local from = epoch(hour:match('"time":%s*"([^"]+)"'))
      local function number(key) return tonumber(hour:match('"' .. key .. '":%s*(%-?[%d.]+)') or "") end
      local t, one = number("air_temperature"), hour:match('"next_1_hours":(.*)')
      if from and t and one and (not now or from + 3600 > now) and #temperature < 60 then
        first = first or {temperature = t, humidity = number("relative_humidity"), wind = number("wind_speed"), pressure = number("air_pressure_at_sea_level"), clouds = number("cloud_area_fraction"), word = word(one:match('"symbol_code":%s*"([^"]+)"'))}
        temperature[#temperature + 1] = {from, from + 3600, t}
        local mm = tonumber(one:match('"precipitation_amount":%s*([%d.]+)') or "")
        if mm then rain[#rain + 1] = {from, from + 3600, mm} end
      end
      at = next_at
    end
    if not first then
      line.failed("No weather data: %s", "not understood")
      return again(math.min(120 * 2 ^ math.min(line.count(), 4), 1800))
    end
    show("temperature", first.temperature, {name = "Outdoor temperature", unit = "°C", class = "temperature"})
    show("condition", first.word, {name = "Weather"})
    show("humidity", first.humidity, {name = "Humidity", unit = "%", class = "humidity"})
    show("wind_speed", first.wind, {name = "Wind speed", unit = "m/s", class = "wind_speed"})
    show("pressure", first.pressure, {name = "Air pressure", unit = "hPa", class = "pressure"})
    show("clouds", first.clouds, {name = "Clouds", unit = "%"})
    show("temperature_forecast", first.temperature, {name = "Temperature forecast", unit = "°C", class = "temperature"})
    kopplo.series("temperature_forecast", temperature)
    if #rain > 0 then
      show("rain_forecast", rain[1][3], {name = "Rain forecast", unit = "mm", class = "precipitation"})
      kopplo.series("rain_forecast", rain)
    end
    line.ok()
    again(1800)
  end)
end
kopplo.after(1, fetch)
