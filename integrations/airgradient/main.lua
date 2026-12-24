--@use web
local host = "http://" .. trim(kopplo.setting("address"))
poll{who = "The sensor", url = host .. "/measures/current", use = function(d)
  if not d.serialno and not d.wifi then return "not understood" end
  -- A model for outdoors has one or two sensors in channels, and shows what is between them.
  if type(d.channels) == "table" then
    local a, b = d.channels["1"], d.channels["2"]
    if type(a) ~= "table" then a, b = b, nil end
    for k, v in pairs(type(a) == "table" and a or {}) do
      if d[k] == nil then d[k] = type(b) == "table" and tonumber(b[k]) and tonumber(v) and (v + b[k]) / 2 or v end
    end
  end
  show_all(d, {{"rco2", "co2", "Carbon dioxide", "ppm", "carbon_dioxide"}, {"pm01", "pm1", "Particles PM1", "µg/m³", "pm1"}, {"pm02", "pm25", "Particles PM2.5", "µg/m³", "pm25"}, {"pm10", "pm10", "Particles PM10", "µg/m³", "pm10"},
    {"tvocIndex", "voc", "VOC index"}, {"noxIndex", "nox", "NOx index"}, {"wifi", "signal", "Signal", "dBm", "signal_strength"}})
  show("temperature", d.atmpCompensated or d.atmp, {name = "Temperature", unit = "°C", class = "temperature"})
  show("humidity", d.rhumCompensated or d.rhum, {name = "Humidity", unit = "%", class = "humidity"})
end}
local again
local function set(field, name) return function(v) order({url = host .. "/config", method = "PUT", json = {[field] = v}}, name, again) end end
again = poll{who = "The sensor", url = host .. "/config", every = 600, first = 3, keys = {display = true, led = true, mode = true}, use = function(d)
  if not d.configurationControl then return "not understood" end
  show_all(d, {{"displayBrightness", "display", "Brightness of the display", "%", type = "number", min = 0, max = 100, step = 1, on_set = set("displayBrightness", "Brightness of the display")},
    {"ledBarBrightness", "led", "Brightness of the light", "%", type = "number", min = 0, max = 100, step = 1, on_set = set("ledBarBrightness", "Brightness of the light")},
    {"ledBarMode", "mode", "The light shows", type = "select", options = {"off", "co2", "pm"}, on_set = set("ledBarMode", "The light shows")}})
end}
