--@use web
local host = "http://" .. trim(kopplo.setting("address"))
local pin, again, F = trim(kopplo.setting("pin") or ""), nil, false
local function to_c(t) return t and (F and math.floor((t - 32) / 1.8 * 10 + 0.5) / 10 or t) end
local function from_c(t) return F and math.floor(t * 1.8 + 32.5) or t end
local function num(t) return string.format("%g", t) end
local function send(path, body, name)
  order({url = host .. path, headers = {["Content-Type"] = "application/x-www-form-urlencoded"}, body = body .. (pin ~= "" and "&pin=" .. pin or "")}, name, again)
end
local MODES, STATES = {[0] = "Off", "Heat", "Cool", "Automatic"}, {[0] = "Idle", "Heating", "Cooling", "Waiting", "Fault"}
again = poll{who = "The thermostat", url = host .. "/query/info", use = function(d)
  if d.spacetemp == nil then return "not understood" end
  F = d.tempunits == 0
  show("temperature", to_c(d.spacetemp), {name = "Temperature", unit = "°C", class = "temperature"})
  show("humidity", d.hum, {name = "Humidity", unit = "%", class = "humidity"})
  show("state", STATES[d.state], {name = "State"})
  show("mode", MODES[d.mode], {name = "Mode", type = "select", options = {"Off", "Heat", "Cool", "Automatic"}, on_set = function(v) for i, n in pairs(MODES) do if n == v then send("/control", "mode=" .. i .. "&heattemp=" .. num(d.heattemp) .. "&cooltemp=" .. num(d.cooltemp), "Mode") end end end})
  -- Both temperatures are always sent, and must stand apart from each other.
  local gap = d.setpointdelta or 2
  show("heat_to", to_c(d.heattemp), {name = "Heat to", unit = "°C", class = "temperature", type = "number", min = to_c(d.heattempmin) or 2, max = to_c(d.heattempmax) or 37, step = 0.5, on_set = function(v) local t = from_c(v) send("/control", "heattemp=" .. num(t) .. "&cooltemp=" .. num(math.max(d.cooltemp, t + gap)), "Heat to") end})
  show("cool_to", to_c(d.cooltemp), {name = "Cool to", unit = "°C", class = "temperature", type = "number", min = to_c(d.cooltempmin) or 2, max = to_c(d.cooltempmax) or 37, step = 0.5, on_set = function(v) local t = from_c(v) send("/control", "heattemp=" .. num(math.min(d.heattemp, t - gap)) .. "&cooltemp=" .. num(t), "Cool to") end})
  show("fan", d.fan == 1, {name = "Fan always on", type = "switch", on_set = function(v) send("/control", "fan=" .. (v and 1 or 0), "Fan") end})
  show("fan_running", d.fanstate == 1, {name = "Fan running", type = "binary_sensor", class = "running"})
  if d.away then show("away", d.away == 1, {name = "Away", type = "switch", on_set = function(v) send("/settings", "away=" .. (v and 1 or 0), "Away") end}) end
  if d.schedule then show("schedule", d.schedule == 1, {name = "Schedule", type = "switch", on_set = function(v) send("/settings", "schedule=" .. (v and 1 or 0), "Schedule") end}) end
end}
poll{who = "The thermostat", url = host .. "/query/sensors", every = 120, keys = {"outside"}, use = function(d)
  for _, x in ipairs(type(d.sensors) == "table" and d.sensors or {}) do
    if x.name == "Outdoor" or x.type == "Outdoor" then show("outside", to_c(x.temp), {name = "Temperature outside", unit = "°C", class = "temperature"}) end
  end
end}
poll{who = "The thermostat", url = host .. "/query/alerts", every = 600, keys = {"filter"}, use = function(d)
  for _, x in ipairs(type(d.alerts) == "table" and d.alerts or {}) do
    if x.name == "Air Filter" then show("filter", x.active == true, {name = "Change the air filter", type = "binary_sensor", class = "problem"}) end
  end
end}
