--@use web
local url = "http://" .. trim(kopplo.setting("address")):gsub(":%d+$", "") .. ":9123/elgato/lights"
local again
local function set(name, make) return function(v) order({url = url, method = "PUT", json = {numberOfLights = 1, lights = {make(v)}}}, name, again) end end
again = poll{who = "The light", url = url, use = function(d)
  if type(pick(d, "lights.1.on")) ~= "number" then return "not understood" end
  show_all(d.lights[1], {
    {"on", "on", "Light", nil, nil, function(x) return x == 1 end, type = "switch", on_set = set("Light", function(v) return {on = v and 1 or 0} end)},
    {"brightness", "brightness", "Brightness", "%", type = "number", min = 3, max = 100, step = 1, on_set = set("Brightness", function(v) return {on = 1, brightness = math.floor(v)} end)},
    {"temperature", "colour", "Colour temperature", "K", nil, function(x) return x > 0 and math.floor(10000 / x + 0.5) * 100 or nil end, type = "number", min = 2900, max = 7000, step = 100,
      on_set = set("Colour temperature", function(v) return {temperature = math.min(344, math.max(143, math.floor(1000000 / v + 0.5)))} end)},
  })
end}
