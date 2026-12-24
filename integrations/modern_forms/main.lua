--@use web
local url, again = "http://" .. trim(kopplo.setting("address")) .. "/mf", nil
again = poll{who = "The fan", request = function() return {url = url, method = "POST", json = {queryDynamicShadowData = 1}} end, use = function(d)
  if d.fanOn == nil then return "not understood" end
  local function put(field, key, name, about, to)
    if d[field] == nil then return end
    about.name = name
    about.on_set = function(v) if to then v = to(v) end order({url = url, json = {[field] = v}}, name, again) end
    show(key, about.from and about.from(d[field]) or d[field], about)
  end
  put("fanOn", "fan", "Fan", {type = "switch"})
  put("fanSpeed", "speed", "Speed", {type = "number", min = 1, max = 6, step = 1}, math.floor)
  show("reverse", d.fanDirection == "reverse", {name = "Turn the other way", type = "switch", on_set = function(v) order({url = url, json = {fanDirection = v and "reverse" or "forward"}}, "Turn the other way", again) end})
  put("lightOn", "light", "Light", {type = "switch", class = "light"})
  put("lightBrightness", "brightness", "Brightness", {type = "number", unit = "%", min = 1, max = 100, step = 1}, math.floor)
  put("wind", "breeze", "Breeze", {type = "switch"})
  put("windSpeed", "breeze_speed", "Breeze speed", {type = "number", min = 1, max = 3, step = 1}, math.floor)
  put("awayModeEnabled", "away", "Away mode", {type = "switch"})
  put("adaptiveLearning", "learning", "Learns your habits", {type = "switch"})
end}
