--@use departures
local site, stop = trim(kopplo.setting("stop")):match("^%d+$"), nil
local ask
ask = poll{who = "SL", every = 60, max_body = 262144, request = function()
  if site then return {url = "https://transport.integration.sl.se/v1/sites/" .. site .. "/departures?forecast=90", max_body = 262144} end
  return {url = "https://journeyplanner.integration.sl.se/v2/stop-finder?type_sf=any&any_obj_filter_sf=2&name_sf=" .. (trim(kopplo.setting("stop")):gsub("[^%w%-_.]", function(c) return string.format("%%%02X", c:byte()) end)), max_body = 131072}
end, use = function(d)
  if not site then
    local best
    for _, l in ipairs(type(d.locations) == "table" and d.locations or {}) do
      if tostring(l.id):match("^90910010000%d+$") and (not best or (tonumber(l.matchQuality) or 0) > (tonumber(best.matchQuality) or 0)) then best = l end
    end
    if not best then return "no stop with that name" end
    site, stop = tostring(tonumber(best.id:sub(-7)) // 1), best.disassembledName or best.name
    kopplo.after(1, ask)
    return
  end
  if type(d.departures) ~= "table" then return "not understood" end
  local list = {}
  for _, x in ipairs(d.departures) do
    stop = stop or pick(x, "stop_area.name")
    list[#list + 1] = {at = wall(x.expected or x.scheduled), planned = wall(x.scheduled), line = pick(x, "line.designation"), to = x.destination, platform = pick(x, "stop_point.designation"), cancelled = x.state == "CANCELLED"}
  end
  board(list, stop or trim(kopplo.setting("stop")))
end}
