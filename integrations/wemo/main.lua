--@use xml
local host = "http://" .. trim(kopplo.setting("address")) .. ":" .. math.floor(option("port") or 49153) .. "/upnp/control/"
local insight, again = kopplo.setting("kind") ~= "Plug or switch", nil
local function call(service, action, inner)
  return {url = host .. (service == "insight" and "insight1" or "basicevent1"), method = "POST", headers = {["Content-Type"] = "text/xml", SOAPACTION = '"urn:Belkin:service:' .. service .. ":1#" .. action .. '"'},
    body = '<?xml version="1.0" encoding="utf-8"?><s:Envelope xmlns:s="http://schemas.xmlsoap.org/soap/envelope/" s:encodingStyle="http://schemas.xmlsoap.org/soap/encoding/"><s:Body><u:' .. action .. ' xmlns:u="urn:Belkin:service:' .. service .. ':1">' .. (inner or "") .. "</u:" .. action .. "></s:Body></s:Envelope>"}
end
again = poll{who = "The Wemo", ask = plain, request = function() return call("basicevent", "GetBinaryState", "<BinaryState>1</BinaryState>") end, use = function(d)
  local state = tag(d.s, "BinaryState")
  local on = state and state:match("^%d+")
  if not on then return "not understood" end
  -- An Insight says 8 when it is on but what is plugged in rests.
  show("on", on ~= "0", {name = "On", type = "switch", on_set = function(v) order(call("basicevent", "SetBinaryState", "<BinaryState>" .. (v and 1 or 0) .. "</BinaryState>"), "On", again, plain) end})
  local level = tonumber(tag(d.s, "brightness"))
  if level then show("brightness", level, {name = "Brightness", unit = "%", type = "number", min = 1, max = 100, step = 1, on_set = function(v) order(call("basicevent", "SetBinaryState", "<BinaryState>1</BinaryState><brightness>" .. math.floor(v) .. "</brightness>"), "Brightness", again, plain) end}) end
end}
if insight then
  poll{who = "The Wemo", ask = plain, keys = {"power", "energy_today", "energy", "on_today"}, request = function() return call("insight", "GetInsightParams") end, use = function(d)
    local list = {}
    for x in (tag(d.s, "InsightParams") or ""):gmatch("[^|]+") do list[#list + 1] = tonumber(x) or 0 end
    if #list < 10 then return "not understood" end
    show("power", list[8] / 1000, {name = "Power", unit = "W", class = "power"})
    -- Energy comes in thousandths of a watt during a minute.
    show("energy_today", math.floor(list[9] / 60000 + 0.5) / 1000, {name = "Energy today", unit = "kWh", class = "energy"})
    show("energy", math.floor(list[10] / 60000 + 0.5) / 1000, {name = "Energy", unit = "kWh", class = "energy"})
    show("on_today", math.floor(list[4] / 60), {name = "On today", unit = "min", class = "duration"})
  end}
end
