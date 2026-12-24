--@use web
--@use time
poll{who = "Launch Library", denied = "Launch Library was asked too often", url = "https://ll.thespacedevs.com/2.3.0/launches/upcoming/?limit=2&mode=normal&hide_recent_previous=true", max_body = 131072, use = function(d)
  if type(d.results) ~= "table" then return "not understood" end
  local x = d.results[1]
  if not x then return "no launch in the list" end
  local t = epoch(x.net or "")
  show("name", x.name, {name = "Next launch"})
  show("time", t, {name = "Time", class = "timestamp"})
  show("hours", t and kopplo.now() > 1600000000 and math.max(0, math.floor((t - kopplo.now()) / 360) / 10), {name = "Hours left", unit = "h", class = "duration"})
  show("status", pick(x, "status.name"), {name = "Status"})
  show("chance", type(x.probability) == "number" and x.probability >= 0 and x.probability or nil, {name = "Chance of good weather", unit = "%"})
  show("mission", pick(x, "mission.name"), {name = "Mission"})
  show("company", pick(x, "launch_service_provider.name"), {name = "Company"})
  show("place", pick(x, "pad.location.name"), {name = "From"})
end}
