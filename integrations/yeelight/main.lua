--@use contact
local host = trim(kopplo.setting("address"))
local line, link, rest, wait, n, missed = contact(), nil, "", 5, 0, 0
local PROPS = {"power", "bright", "ct", "color_mode"}
local function tell(method, params)
  n = n + 1
  return link and kopplo.send(link, kopplo.json_encode{id = n, method = method, params = params} .. "\r\n", 0)
end
local function use(v)
  if v.power then show("on", v.power == "on", {name = "On", type = "switch", on_set = function(on) tell("set_power", {on and "on" or "off", "smooth", 500}) end}) end
  if tonumber(v.bright) then show("brightness", tonumber(v.bright), {name = "Brightness", unit = "%", type = "number", min = 1, max = 100, step = 1, on_set = function(x) tell("set_bright", {math.floor(x), "smooth", 500}) end}) end
  if (tonumber(v.ct) or 0) > 0 then show("colour", tonumber(v.ct), {name = "Colour temperature", unit = "K", type = "number", min = 1700, max = 6500, step = 100, on_set = function(x) tell("set_ct_abx", {math.floor(x), "smooth", 500}) end}) end
end
local function hear(d)
  missed, wait = 0, 5
  if d.method == "props" and type(d.params) == "table" then use(d.params) line.ok()
  elseif type(d.result) == "table" and #d.result == #PROPS then
    local v = {}
    for i, k in ipairs(PROPS) do v[k] = d.result[i] end
    use(v) line.ok()
  elseif type(d.error) == "table" then kopplo.log("The device did not accept the change", tostring(d.error.message)) end
end
local open
local function lost(why)
  link = nil
  line.failed("The light does not answer: %s", why)
  kopplo.after(wait, function() if not link then open() end end)
  wait = math.min(wait * 2, 300)
end
open = function()
  rest, missed = "", 0
  local mine
  mine = kopplo.connect({host = host, port = 55443}, function(event, data)
    if link ~= mine then return end
    if event == "open" then tell("get_prop", PROPS)
    elseif event == "data" then
      rest = rest .. data
      if #rest > 4096 then rest = "" end
      for row in rest:gmatch("([^\r\n]+)\r\n") do
        local d = kopplo.json_decode(row)
        if type(d) == "table" then hear(d) end
      end
      rest = rest:match("[^\n]*$")
    elseif event == "closed" then lost(data or "closed") end
  end)
  link = mine
end
kopplo.after(1, open)
kopplo.every(option("interval") or 60, function()
  if not link then return end
  missed = missed + 1
  if missed > 2 then
    local old = link
    lost("no answer")
    return kopplo.disconnect(old)
  end
  tell("get_prop", PROPS)
end)
