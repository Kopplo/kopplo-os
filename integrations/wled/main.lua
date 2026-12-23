--@use web
local host = "http://" .. trim(kopplo.setting("address"))
local function percent(x) return type(x) == "number" and math.floor(x / 2.55 + 0.5) or nil end

local again
local function set(name, make) return function(v) order({url = host .. "/json/state", json = make(v)}, name, again) end end
again = poll{who = "The light", url = host .. "/json/si", use = function(d)
  if type(d.state) ~= "table" then return "not understood" end
  show_all(d, {
    {"state.on", "on", "Light", type = "switch", on_set = set("Light", function(v) return {on = v} end)},
    {"state.bri", "brightness", "Brightness", "%", nil, percent, type = "number", min = 1, max = 100, step = 1, on_set = set("Brightness", function(v) return {on = true, bri = math.max(1, math.floor(v * 2.55 + 0.5))} end)},
    {"state.ps", "preset", "Preset", nil, nil, function(x) return x > 0 and x or 0 end, type = "number", min = 0, max = 250, step = 1, on_set = set("Preset", function(v) return {ps = math.floor(v)} end)},
    {"info.leds.pwr", "current", "Estimated current", "A", "current", 0.001},
    {"info.wifi.signal", "signal", "Wi-Fi signal", "%"},
  })
end}
