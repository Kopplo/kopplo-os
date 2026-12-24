--@use web
--@use time
local cell = kopplo.setting("cell"):gsub("%D", "")
-- Cells of districts begin with 1, 9; towns with 8, 7; the coast with 5; lakes with 2.
local first = cell:sub(1, 1)
local list = first == "5" and "Kueste" or first == "2" and "Binnenseen" or (first == "1" or first == "9") and "Landkreise" or "Gemeinden"
local key = list == "Landkreise" and "GC_WARNCELLID" or "WARNCELLID"
local SAY = {[0] = "None", "Weather", "Marked weather", "Severe weather", "Extreme weather"}
local RANK = {Minor = 1, Moderate = 2, Severe = 3, Extreme = 4}
poll{who = "DWD", max_body = 131072, url = "https://maps.dwd.de/geoserver/dwd/ows?service=WFS&version=2.0.0&request=GetFeature&typeName=dwd:Warnungen_" .. list .. "&propertyName=EVENT,HEADLINE,SEVERITY,ONSET,EXPIRES&CQL_FILTER=" .. key .. "%3D%27" .. cell .. "%27&OutputFormat=application/json", use = function(d)
  if type(d.features) ~= "table" then return "not understood" end
  local now = kopplo.now()
  local a, b = {n = 0, worst = 0}, {n = 0, worst = 0}
  for _, f in ipairs(d.features) do
    local p = f.properties or {}
    local from, ends = epoch(p.ONSET or ""), epoch(p.EXPIRES or "")
    if not (ends and ends < now) then
      local x = from and from > now and b or a
      x.n = x.n + 1
      local r = RANK[p.SEVERITY] or 1
      if r > x.worst then x.worst, x.event, x.headline, x.from, x.ends = r, p.EVENT, p.HEADLINE, from, ends end
    end
  end
  for k, x in pairs({now = a, next = b}) do
    local w = k == "now" and "Now" or "Coming"
    show(k .. "_warning", x.n > 0, {name = w .. ": warning", type = "binary_sensor", class = "safety"})
    show(k .. "_level", x.worst, {name = w .. ": level"})
    show(k .. "_kind", SAY[x.worst], {name = w .. ": kind"})
    show(k .. "_event", x.event or "None", {name = w .. ": event"})
    show(k .. "_headline", x.headline and x.headline:sub(1, 200) or "None", {name = w .. ": headline"})
    show(k .. "_from", x.from, {name = w .. ": begins", class = "timestamp"})
    show(k .. "_ends", x.ends, {name = w .. ": ends", class = "timestamp"})
  end
end}
