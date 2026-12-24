--@use web
local host = "http://" .. trim(kopplo.setting("address"))
poll{who = "The sensor", url = host .. "/json?live=false", use = function(d)
  if not d.SensorId then return "not understood" end
  -- Two counters in most models: the middle of both.
  local function both(k) local a, b = tonumber(d[k]), tonumber(d[k .. "_b"]) return a and tonumber(string.format("%.1f", b and (a + b) / 2 or a)) end
  show("pm1", both("pm1_0_atm"), {name = "Particles PM1", unit = "µg/m³", class = "pm1"})
  show("pm25", both("pm2_5_atm"), {name = "Particles PM2.5", unit = "µg/m³", class = "pm25"})
  show("pm10", both("pm10_0_atm"), {name = "Particles PM10", unit = "µg/m³", class = "pm10"})
  show("index", both("pm2.5_aqi"), {name = "Air quality index (US)", class = "aqi"})
  local function celsius(f) return tonumber(string.format("%.1f", (f - 32) / 1.8)) end
  show_all(d, {{"current_temp_f", "temperature", "Temperature", "°C", "temperature", celsius}, {"current_humidity", "humidity", "Humidity", "%", "humidity"}, {"current_dewpoint_f", "dew_point", "Dew point", "°C", "temperature", celsius}, {"pressure", "pressure", "Air pressure", "hPa", "atmospheric_pressure"}, {"rssi", "signal", "Signal", "dBm", "signal_strength"}})
end}
