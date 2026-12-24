--@use departures
local base, key = "https://www.rejseplanen.dk/api/", "&format=json&accessId=" .. trim(kopplo.setting("key"))
local id, stop = trim(kopplo.setting("stop")):match("^%d+$"), nil
local ask
ask = poll{who = "Rejseplanen", denied = "Rejseplanen refuses the key", every = math.max(option("interval"), 60), max_body = 262144, request = function()
  if id then return {url = base .. "departureBoard?id=" .. id .. "&duration=120&maxJourneys=30" .. key, max_body = 262144} end
  return {url = base .. "location.name?type=S&maxNo=3&input=" .. (trim(kopplo.setting("stop")):gsub("[^%w%-_.]", function(c) return string.format("%%%02X", c:byte()) end)) .. key}
end, use = function(d)
  if not id then
    local x = pick(d, "stopLocationOrCoordLocation.1.StopLocation")
    if type(x) ~= "table" or not x.extId then return "no stop with that name" end
    id, stop = tostring(x.extId), x.name
    kopplo.after(1, ask)
    return
  end
  local list = {}
  for _, x in ipairs(type(d.Departure) == "table" and d.Departure or {}) do
    local p = type(x.ProductAtStop) == "table" and x.ProductAtStop or pick(x, "Product.1") or {}
    local planned = wall(tostring(x.date) .. "T" .. tostring(x.time))
    stop = stop or x.stop
    list[#list + 1] = {at = wall(tostring(x.rtDate or x.date) .. "T" .. tostring(x.rtTime or x.time)) or planned, planned = planned, line = p.displayNumber or p.line or p.num or x.name, to = x.direction, platform = x.rtTrack or x.track, cancelled = x.cancelled == true}
  end
  board(list, stop or trim(kopplo.setting("stop")))
end}
