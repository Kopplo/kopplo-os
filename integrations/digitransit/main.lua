--@use departures
local QUERY = '{stops(name:"%s",maxResults:4){name code platformCode stoptimesWithoutPatterns(numberOfDepartures:12){scheduledDeparture realtimeDeparture serviceDay headsign realtimeState trip{route{shortName}}}}}'
poll{who = "Digitransit", denied = "Digitransit refuses the key", request = function()
  return {url = "https://api.digitransit.fi/routing/v2/" .. (({["Helsinki region"] = "hsl", ["All of Finland"] = "finland"})[kopplo.setting("area")] or "waltti") .. "/gtfs/v1", method = "POST", headers = {["digitransit-subscription-key"] = trim(kopplo.setting("key"))}, json = {query = QUERY:format((trim(kopplo.setting("stop")):gsub('["\\]', "")))}, max_body = 131072}
end, use = function(d)
  local stops = pick(d, "data.stops")
  if type(stops) ~= "table" then return "not understood" end
  if not stops[1] then return "no stop with that name" end
  local list = {}
  for _, s in ipairs(stops) do
    if s.name == stops[1].name then
      for _, x in ipairs(type(s.stoptimesWithoutPatterns) == "table" and s.stoptimesWithoutPatterns or {}) do
        list[#list + 1] = {at = x.serviceDay + x.realtimeDeparture, planned = x.serviceDay + x.scheduledDeparture, line = pick(x, "trip.route.shortName"), to = x.headsign, platform = s.platformCode or s.code, cancelled = x.realtimeState == "CANCELED"}
      end
    end
  end
  board(list, stops[1].name)
end}
