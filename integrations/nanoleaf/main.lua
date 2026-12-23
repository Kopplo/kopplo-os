--@use web
local base = "http://" .. trim(kopplo.setting("address")):gsub(":%d+$", "") .. ":16021/api/v1/"
local token = kopplo.kept("token")
local again
local function set(name, path, make) return function(v) order({url = base .. token .. path, method = "PUT", json = make(v)}, name, again) end end
again = poll{who = "The Nanoleaf", denied = "Hold the power button for 5 to 7 seconds, until the lights blink", request = function()
  if token then return {url = base .. token .. "/"} end
  return {url = base .. "new", method = "POST"}
end, refused = function() if token then token = nil kopplo.keep("token", nil) end end, use = function(d)
  if not token then
    local new = type(d.auth_token) == "string" and d.auth_token:gsub("%W", "")
    if not new or new == "" then return "not understood" end
    token = new
    kopplo.keep("token", token)
    kopplo.after(1, again)
    return
  end
  if type(d.state) ~= "table" then return "not understood" end
  local effects = {}
  for _, e in ipairs(pick(d, "effects.effectsList") or {}) do if type(e) == "string" and #effects < 60 then effects[#effects + 1] = e end end
  show_all(d, {
    {"state.on.value", "on", "Light", type = "switch", on_set = set("Light", "/state", function(v) return {on = {value = v}} end)},
    {"state.brightness.value", "brightness", "Brightness", "%", type = "number", min = 0, max = 100, step = 1, on_set = set("Brightness", "/state", function(v) return {brightness = {value = math.floor(v)}} end)},
    {"state.ct.value", "colour", "Colour temperature", "K", type = "number", min = 1200, max = 6500, step = 100, on_set = set("Colour temperature", "/state", function(v) return {ct = {value = math.floor(v)}} end)},
  })
  if #effects > 0 then
    local now
    for _, e in ipairs(effects) do if e == pick(d, "effects.select") then now = e end end
    show("effect", now, {name = "Effect", type = "select", options = effects, on_set = set("Effect", "/effects", function(v) return {select = v} end)})
  end
end}
