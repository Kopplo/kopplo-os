--@use web
local host = "http://" .. trim(kopplo.setting("address"))
local headers
if trim(option("user")) ~= "" then headers = {Authorization = "Basic " .. kopplo.base64(trim(option("user")) .. ":" .. (option("password") or ""))} end
local KINDS = {temperature = {"Temperature", "°C", "temperature"}, humidity = {"Humidity", "%", "humidity"}, pressure = {"Air pressure", "hPa", "atmospheric_pressure", 0.01}, P0 = {"Particles PM1", "µg/m³", "pm1"}, P1 = {"Particles PM10", "µg/m³", "pm10"}, P2 = {"Particles PM2.5", "µg/m³", "pm25"},
  P4 = {"Particles PM4", "µg/m³", "pm4"}, ambient_light = {"Light", "lx", "illuminance"}, dioxide = {"Carbon dioxide", "ppm", "carbon_dioxide"}}
poll{who = "The sensor", url = host .. "/data.json", headers = headers, use = function(d)
  if type(d.sensordatavalues) ~= "table" then return "not understood" end
  for _, x in ipairs(d.sensordatavalues) do
    local chip, what = tostring(x.value_type):match("^(.-)_?([^_]+)$")
    if tostring(x.value_type):find("ambient_light") then chip, what = "BH1750", "ambient_light" end
    local k, v = KINDS[what], tonumber(x.value)
    if k and v then
      if chip == "" then chip = what:find("^P") and "SDS011" or "DHT22" end
      show(key_of(chip .. "_" .. what), tonumber(string.format("%.2f", v * (k[4] or 1))), {name = k[1] .. " (" .. chip:gsub("^conc_co2_ppm.*", "CO2"):gsub("_.*", "") .. ")", unit = k[2], class = k[3]})
    elseif x.value_type == "signal" and v then show("signal", v, {name = "Signal", unit = "dBm", class = "signal_strength"}) end
  end
end}
