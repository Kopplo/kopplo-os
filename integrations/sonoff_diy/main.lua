--@use web
local host = trim(kopplo.setting("address"))
if not host:find(":%d+$") then host = host .. ":8081" end
host = "http://" .. host .. "/zeroconf/"
local again
local function send(what, data, name)
  request({url = host .. what, json = {deviceid = "", data = data}}, function(d, res)
    if not d or (tonumber(d.error) or 0) ~= 0 then kopplo.log("The device did not accept the change", name, res.error or d and d.error or "HTTP " .. res.status) end
    kopplo.after(1, again)
  end)
end
local function word(on) return on and "on" or "off" end
again = poll{who = "The Sonoff", request = function() return {url = host .. "info", json = {deviceid = "", data = {n = 0}}} end, use = function(d)
  local x = d.data
  if type(x) == "string" then x = kopplo.json_decode(x) end
  if (tonumber(d.error) or 0) ~= 0 or type(x) ~= "table" then return "not understood" end
  if type(x.switch) == "string" then
    show("on", x.switch == "on", {name = "On", type = "switch", on_set = function(v) send("switch", {switch = word(v)}, "On") end})
  end
  for _, s in ipairs(type(x.switches) == "table" and x.switches or {}) do
    local n = math.tointeger(s.outlet)
    if n then show("on" .. n + 1, s.switch == "on", {name = "Outlet " .. n + 1, type = "switch", on_set = function(v) send("switches", {switches = {{switch = word(v), outlet = n}}}, "Outlet " .. n + 1) end}) end
  end
  show("signal", tonumber(x.signalStrength), {name = "Wi-Fi signal", unit = "dBm", class = "signal_strength"})
end}
