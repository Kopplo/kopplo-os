--@use web
local V = {signal = {"wifi", "Wi-Fi", "dBm", "signal_strength"}, SDS_P1 = {"pm10", "Dust, PM10", "µg/m³", "pm10"}, SDS_P2 = {"pm25", "Fine dust, PM2.5", "µg/m³", "pm25"}, PCBA_noiseMax = {"noise_max", "Noise, highest", "dB", "sound_pressure"}, PCBA_noiseAvg = {"noise", "Noise", "dB", "sound_pressure"}, GC = {"radiation", "Radiation", "µR/h"}, CCS_CO2 = {"co2", "Carbon dioxide", "ppm", "carbon_dioxide"}, SCD4x_co2 = {"co2", "Carbon dioxide", "ppm", "carbon_dioxide"}, CCS_TVOC = {"tvoc", "Vapours", "ppb"}}
poll{who = "The sensor", url = "http://" .. trim(kopplo.setting("address")) .. "/data.json", use = function(d)
  if type(d.sensordatavalues) ~= "table" then return "not understood" end
  for _, x in ipairs(d.sensordatavalues) do
    local n, v = tostring(x.value_type), tonumber(x.value)
    local a = V[n]
    if a then show(a[1], v, {name = a[2], unit = a[3], class = a[4]})
    elseif n:find("temperature$") then show("temperature", v, {name = "Temperature", unit = "°C", class = "temperature"})
    elseif n:find("humidity$") then show("humidity", v, {name = "Humidity", unit = "%", class = "humidity"})
    elseif n:find("pressure$") then show("pressure", v and v / 100, {name = "Pressure", unit = "hPa", class = "pressure"}) end
  end
end}
