--@use departures
poll{who = "transport.opendata.ch", url = "https://transport.opendata.ch/v1/stationboard?limit=30&station=" .. (trim(kopplo.setting("stop")):gsub("[^%w%-_.]", function(c) return string.format("%%%02X", c:byte()) end)), max_body = 262144, headers = nil, use = function(d)
  if type(d.stationboard) ~= "table" then return "not understood" end
  local list = {}
  for _, x in ipairs(d.stationboard) do
    local planned = tonumber(pick(x, "stop.departureTimestamp")) or epoch(pick(x, "stop.departure"))
    if planned then
      list[#list + 1] = {at = planned + (tonumber(pick(x, "stop.delay")) or 0) * 60, planned = planned, line = (x.category or "") .. (tostring(x.number or ""):match("^%d+$") and tostring(x.number) or ""), to = x.to, platform = pick(x, "stop.platform")}
    end
  end
  board(list, pick(d, "station.name"))
end}
