--@use web
local lat, lon = kopplo.setting("latitude"), kopplo.setting("longitude")
local LEVEL = {[0] = "None", "Yellow", "Orange", "Red"}
local KIND = {"Wind", "Rain", "Snow", "Black ice", "Thunderstorm", "Heat", "Cold"}
poll{who = "GeoSphere Austria", max_body = 131072, url = ("https://warnungen.zamg.at/wsapp/api/getWarningsForCoords?lon=%s&lat=%s&lang=en"):format(lon, lat), use = function(d)
  local list = pick(d, "properties.warnings")
  if type(list) ~= "table" then return "not understood" end
  local now, a, b = kopplo.now(), {n = 0, worst = 0}, {n = 0, worst = 0}
  for _, w in ipairs(list) do
    local r = pick(w, "properties.rawinfo") or {}
    local from, ends, level = tonumber(r.start), tonumber(r["end"]), tonumber(r.wlevel) or 1
    if from and ends and ends > now then
      local x = from > now and b or a
      x.n = x.n + 1
      if level > x.worst then x.worst, x.kind, x.from, x.ends = level, KIND[tonumber(r.wtype)], from, ends end
    end
  end
  show("town", pick(d, "properties.location.properties.name"), {name = "Town"})
  show("warning", a.n > 0, {name = "Warning", type = "binary_sensor", class = "safety"})
  for k, x in pairs({now = a, next = b}) do
    local w = k == "now" and "Now" or "Coming"
    show(k .. "_count", x.n, {name = w .. ": warnings"})
    show(k .. "_level", LEVEL[x.worst] or "Red", {name = w .. ": level"})
    show(k .. "_kind", x.kind or "None", {name = w .. ": kind"})
    show(k .. "_from", x.from, {name = w .. ": begins", class = "timestamp"})
    show(k .. "_ends", x.ends, {name = w .. ": ends", class = "timestamp"})
  end
end}
