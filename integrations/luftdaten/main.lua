--@use web
local KINDS = {P1 = {"pm10", "Particles PM10", "µg/m³", "pm10"}, P2 = {"pm25", "Particles PM2.5", "µg/m³", "pm25"}, P0 = {"pm1", "Particles PM1", "µg/m³", "pm1"}, temperature = {"temperature", "Temperature", "°C", "temperature"}, humidity = {"humidity", "Humidity", "%", "humidity"},
  pressure_at_sealevel = {"pressure", "Air pressure", "hPa", "atmospheric_pressure", 0.01}, noise_LAeq = {"noise", "Noise", "dBA", "sound_pressure"}}
local n = 0
for id in kopplo.setting("sensors"):gmatch("%d+") do
  n = n + 1
  local keys = {}
  poll{who = "Sensor.Community", url = "https://data.sensor.community/airrohr/v1/sensor/" .. id .. "/", first = n * 2, keys = keys, use = function(d)
    -- The answers of the last five minutes; the newest is the last one.
    local x = d[#d]
    if type(x) ~= "table" or type(x.sensordatavalues) ~= "table" then return "nothing in the last five minutes" end
    for _, v in ipairs(x.sensordatavalues) do
      local k, y = KINDS[v.value_type], tonumber(v.value)
      if k and y then
        local key = "n" .. id .. "_" .. k[1]
        keys[key] = true
        show(key, tonumber(string.format("%.1f", y * (k[5] or 1))), {name = k[2], unit = k[3], class = k[4], device = {id = "n" .. id, name = "Sensor " .. id, model = pick(x, "sensor.sensor_type.name")}})
      end
    end
  end}
end
