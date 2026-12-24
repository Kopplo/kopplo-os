--@use departures
--@use oauth
local base = "https://ext-api.vasttrafik.se/pr/v4/"
local cloud = oauth{who = "Västtrafik", url = "https://ext-api.vasttrafik.se/token", basic = true, id = trim(kopplo.setting("id")), secret = trim(kopplo.setting("secret"))}
local id, stop = trim(kopplo.setting("stop")):match("^%d+$"), nil
local ask
ask = poll{who = "Västtrafik", denied = "Västtrafik refuses the login", ask = cloud, request = function()
  if id then return {url = base .. "stop-areas/" .. id .. "/departures?timeSpanInMinutes=120&maxDeparturesPerLineAndDirection=3&limit=40", max_body = 131072} end
  return {url = base .. "locations/by-text?types=stoparea&limit=1&q=" .. (trim(kopplo.setting("stop")):gsub("[^%w%-_.]", function(c) return string.format("%%%02X", c:byte()) end))}
end, use = function(d)
  if type(d.results) ~= "table" then return "not understood" end
  if not id then
    local x = d.results[1]
    if not x or not x.gid then return "no stop with that name" end
    id, stop = tostring(x.gid), x.name
    kopplo.after(1, ask)
    return
  end
  local list = {}
  for _, x in ipairs(d.results) do
    stop = stop or pick(x, "stopPoint.name")
    list[#list + 1] = {at = epoch(x.estimatedOtherwisePlannedTime or x.plannedTime), planned = epoch(x.plannedTime), line = pick(x, "serviceJourney.line.shortName"), to = pick(x, "serviceJourney.direction"), platform = pick(x, "stopPoint.platform"), cancelled = x.isCancelled == true}
  end
  board(list, stop)
end}
