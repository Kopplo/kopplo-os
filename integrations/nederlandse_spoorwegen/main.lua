--@use departures
local function code(k) return trim(kopplo.setting(k)):upper():gsub("[^%w]", "") end
poll{who = "NS", denied = "NS refuses the key", url = "https://gateway.apiportal.ns.nl/reisinformatie-api/api/v3/trips?fromStation=" .. code("from") .. "&toStation=" .. code("to"), headers = {["Ocp-Apim-Subscription-Key"] = trim(kopplo.setting("key"))}, max_body = 262144, use = function(d)
  if type(d.trips) ~= "table" then return "not understood" end
  local list, first = {}, nil
  local start = kopplo.now() + kopplo.setting("walk") * 60
  for _, t in ipairs(d.trips) do
    local legs = type(t.legs) == "table" and t.legs or {}
    local a, b = legs[1], legs[#legs]
    if a then
      local planned = epoch(pick(a, "origin.plannedDateTime"))
      local at = epoch(pick(a, "origin.actualDateTime")) or planned
      list[#list + 1] = {at = at, planned = planned, line = pick(a, "product.shortCategoryName") or a.name, to = pick(b, "destination.name"), platform = pick(a, "origin.actualTrack") or pick(a, "origin.plannedTrack"), cancelled = t.status == "CANCELLED"}
      if at and at >= start and (not first or at < first.at) then first = {at = at, trip = t, last = b, from = pick(a, "origin.name")} end
    end
  end
  board(list, first and first.from or code("from"))
  local t = first and first.trip
  show("cancelled", t and t.status == "CANCELLED" or false, {name = "The next train is cancelled", type = "binary_sensor", class = "problem"})
  show("changes", t and tonumber(t.transfers), {name = "Next, changes", type = "sensor"})
  local d2 = t and kopplo.time(epoch(pick(first.last, "destination.actualDateTime")) or epoch(pick(first.last, "destination.plannedDateTime")) or 0)
  show("arrives", d2 and string.format("%02d:%02d", d2.hour, d2.min) or "None", {name = "Next, arrives", type = "sensor"})
end}
