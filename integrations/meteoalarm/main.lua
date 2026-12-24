--@use xml
--@use time
local want = trim(kopplo.setting("region")):lower()
local RANK = {Minor = 1, Moderate = 2, Severe = 3, Extreme = 4}
poll{who = "MeteoAlarm", ask = plain, url = "https://feeds.meteoalarm.org/feeds/meteoalarm-legacy-atom-" .. kopplo.setting("country"), max_body = 262144, use = function(d)
  if not d.s:find("<feed", 1, true) then return "not understood" end
  local n, worst, best = 0, 0, {}
  for x in each(d.s, "entry") do
    local ends = epoch(tag(x, "cap:expires") or "")
    if (tag(x, "cap:areaDesc") or ""):lower() == want and tag(x, "cap:message_type") ~= "Cancel" and not (ends and ends < kopplo.now()) then
      n = n + 1
      local r = RANK[tag(x, "cap:severity")] or 1
      if r > worst then worst, best = r, {event = tag(x, "cap:event"), severity = tag(x, "cap:severity"), from = epoch(tag(x, "cap:onset") or ""), ends = ends} end
    end
  end
  show("warning", n > 0, {name = "Warning", type = "binary_sensor", class = "safety"})
  show("count", n, {name = "Warnings"})
  show("event", best.event or "None", {name = "Most serious warning"})
  show("severity", best.severity or "None", {name = "Severity"})
  show("from", best.from, {name = "Begins", class = "timestamp"})
  show("ends", best.ends, {name = "Ends", class = "timestamp"})
end}
