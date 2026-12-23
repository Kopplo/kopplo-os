--@use contact
local host = trim(kopplo.setting("address"))
local line, link, heard, metered = contact(), nil, 0, true
local function tell(method, params) return link and kopplo.send(link, kopplo.json_encode{method = method, params = params}, 0) end
local function set(params) tell("setPilot", params) kopplo.after(1, function() tell("getPilot", {wizard = 1}) end) end
local function hear(d)
  local r = d.result
  if type(r) ~= "table" then
    if d.method == "getPower" then metered = false end
    return
  end
  if d.method == "getPower" then return show("power", tonumber(r.power) and r.power / 1000, {name = "Power", unit = "W", class = "power"}) end
  if d.method ~= "getPilot" then return end
  heard = kopplo.now() or 0
  if type(r.state) == "boolean" then show("on", r.state, {name = "On", type = "switch", on_set = function(v) set{state = v} end}) end
  show("brightness", tonumber(r.dimming), {name = "Brightness", unit = "%", type = "number", min = 10, max = 100, step = 1, on_set = function(v) set{state = true, dimming = math.floor(v)} end})
  show("colour", tonumber(r.temp), {name = "Colour temperature", unit = "K", type = "number", min = 2200, max = 6500, step = 100, on_set = function(v) set{state = true, temp = math.floor(v)} end})
  show("signal", tonumber(r.rssi), {name = "Wi-Fi signal", unit = "dBm", class = "signal_strength"})
  line.ok()
end
local missed = 0
local function open()
  local mine
  mine = kopplo.connect({host = host, port = 38899, udp = true}, function(event, data)
    if event == "data" then
      missed = 0
      local d = kopplo.json_decode(data)
      if type(d) == "table" then hear(d) end
    elseif event == "closed" and link == mine then link = nil end
  end)
  link = mine
end
local function poll()
  if missed >= 2 then line.failed("The light does not answer: %s", "no answer") end
  missed = missed + 1
  if not link then open() end
  kopplo.after(0.2, function() tell("getPilot", {wizard = 1}) if metered then tell("getPower", {wizard = 1}) end end)
end
kopplo.after(1, poll)
kopplo.every(option("interval") or 20, poll)
