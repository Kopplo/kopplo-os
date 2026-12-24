--@use web
local key = kopplo.setting("password")
key = (key .. ("0"):rep(32)):sub(1, 32)                                       -- the password filled up with zeros is the key
local V = {{"health", "Health index", "%", nil, 0.1}, {"performance", "Performance index", "%", nil, 0.1}, {"co2", "Carbon dioxide", "ppm", "carbon_dioxide"}, {"temperature", "Temperature", "°C", "temperature"}, {"humidity", "Humidity", "%", "humidity"}, {"humidity_abs", "Water in the air", "g/m³"}, {"dewpt", "Dew point", "°C", "temperature"}, {"pressure", "Pressure", "hPa", "pressure"}, {"tvoc", "Vapours", "ppb"}, {"pm1", "Dust, PM1", "µg/m³", "pm1"}, {"pm2_5", "Fine dust, PM2.5", "µg/m³", "pm25"}, {"pm10", "Dust, PM10", "µg/m³", "pm10"}, {"co", "Carbon monoxide", "mg/m³"}, {"no2", "Nitrogen dioxide", "µg/m³", "nitrogen_dioxide"}, {"o3", "Ozone", "µg/m³", "ozone"}, {"so2", "Sulphur dioxide", "µg/m³", "sulphur_dioxide"}, {"h2s", "Hydrogen sulphide", "µg/m³"}, {"oxygen", "Oxygen", "%"}, {"radon", "Radon", "Bq/m³"}, {"sound", "Noise", "dB", "sound_pressure"}, {"sound_max", "Noise, highest", "dB", "sound_pressure"}, {"virus", "Free of viruses index", "%"}, {"mold", "Free of mould index", "%"}}
poll{who = "The air-Q", url = "http://" .. trim(kopplo.setting("address")) .. "/data", use = function(d)
  local raw = type(d.content) == "string" and kopplo.base64(d.content, true)
  if not raw or #raw < 32 then return "not understood" end
  local s = kopplo.aes({mode = "cbc", key = key, iv = raw:sub(1, 16), open = true}, raw:sub(17, 16 + (#raw - 16) // 16 * 16))
  local x = s and kopplo.json_decode(s:match("^.*}") or "")
  if type(x) ~= "table" then return "the password is wrong" end
  for _, a in ipairs(V) do
    local v = x[a[1]]
    if type(v) == "table" then v = v[1] end                                   -- a value and how sure it is
    if a[5] and type(v) == "number" then v = v >= 0 and v * a[5] or nil end   -- below zero stands for an alarm
    if a[1] == "co2" or type(v) == "number" then show(a[1], v, {name = a[2], unit = a[3], class = a[4]}) end
  end
  local note = x.Status
  if type(note) == "table" then local t = {} for k, v in pairs(note) do t[#t + 1] = k .. ": " .. tostring(v) end table.sort(t) note = table.concat(t, ", ") end
  show("status", tostring(note or "OK"):sub(1, 120), {name = "Status"})
end}
