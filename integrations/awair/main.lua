--@use web
local host = "http://" .. trim(kopplo.setting("address"))
poll{who = "The Awair", url = host .. "/air-data/latest", use = function(d)
  if not tonumber(d.score) then return "not understood" end
  show_all(d, {{"score", "score", "Awair score", "%"}, {"temp", "temperature", "Temperature", "°C", "temperature"}, {"humid", "humidity", "Humidity", "%", "humidity"}, {"co2", "co2", "Carbon dioxide", "ppm", "carbon_dioxide"},
    {"voc", "voc", "VOC", "ppb", "volatile_organic_compounds_parts"}, {"pm25", "pm25", "Particles PM2.5", "µg/m³", "pm25"}, {"pm10_est", "pm10", "Particles PM10, estimated", "µg/m³", "pm10"},
    {"dew_point", "dew_point", "Dew point", "°C", "temperature"}, {"lux", "light", "Light", "lx", "illuminance"}, {"spl_a", "noise", "Noise", "dBA", "sound_pressure"}})
end}
