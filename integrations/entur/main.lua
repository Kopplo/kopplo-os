--@use departures
local id, stop = trim(kopplo.setting("stop")):match("^NSR:%a+:%d+$"), nil
local headers = {["ET-Client-Name"] = "kopplo-os"}
local QUERY = "{stopPlace(id:\"%s\"){name estimatedCalls(numberOfDepartures:30,timeRange:14400){aimedDepartureTime expectedDepartureTime cancellation quay{publicCode} destinationDisplay{frontText} serviceJourney{line{publicCode}}}}}"
local ask
ask = poll{who = "Entur", request = function()
  if id then return {url = "https://api.entur.io/journey-planner/v3/graphql", method = "POST", json = {query = QUERY:format(id)}, headers = headers} end
  return {url = "https://api.entur.io/geocoder/v1/autocomplete?layers=venue&size=1&text=" .. (trim(kopplo.setting("stop")):gsub("[^%w%-_.]", function(c) return string.format("%%%02X", c:byte()) end)), headers = headers}
end, ask = function(r, done) request(r, done) end, use = function(d)
  if not id then
    local x = pick(d, "features.1.properties")
    if type(x) ~= "table" or not x.id then return "no stop with that name" end
    id = x.id
    kopplo.after(1, ask)
    return
  end
  local s = pick(d, "data.stopPlace")
  if type(s) ~= "table" or type(s.estimatedCalls) ~= "table" then return "not understood" end
  local list = {}
  for _, x in ipairs(s.estimatedCalls) do
    list[#list + 1] = {at = epoch(x.expectedDepartureTime), planned = epoch(x.aimedDepartureTime), line = pick(x, "serviceJourney.line.publicCode"), to = pick(x, "destinationDisplay.frontText"), platform = pick(x, "quay.publicCode"), cancelled = x.cancellation == true}
  end
  board(list, s.name)
end}
