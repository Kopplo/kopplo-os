--@use web
local lat, lon = kopplo.setting("latitude"), kopplo.setting("longitude")
local function km(a, b)
  local r = math.pi / 180
  local h = math.sin((a - lat) * r / 2) ^ 2 + math.cos(lat * r) * math.cos(a * r) * math.sin((b - lon) * r / 2) ^ 2
  return 12742 * math.asin(math.min(1, math.sqrt(h)))
end
poll{who = "The earthquake service", max_body = 131072, url = ("https://earthquake.usgs.gov/fdsnws/event/1/query?format=geojson&orderby=time&limit=100&latitude=%s&longitude=%s&maxradiuskm=%d&minmagnitude=%s"):format(lat, lon, kopplo.setting("radius"), kopplo.setting("magnitude")), use = function(d)
  if type(d.features) ~= "table" then return "not understood" end
  local n, now, first = 0, kopplo.now(), d.features[1]
  for _, f in ipairs(d.features) do
    local t = pick(f, "properties.time")
    if t and now - t / 1000 < 604800 then n = n + 1 end
  end
  show("week", n, {name = "Earthquakes in seven days"})
  local at = first and pick(first, "geometry.coordinates") or {}
  local p = first and first.properties or {}
  show("place", p.place or "None in thirty days", {name = "Newest"})
  show("strength", p.mag, {name = "Strength"})
  show("distance", at[2] and math.floor(km(at[2], at[1]) + 0.5), {name = "Distance", unit = "km", class = "distance"})
  show("depth", at[3], {name = "Depth", unit = "km", class = "distance"})
  show("time", p.time and math.floor(p.time / 1000), {name = "Happened", class = "timestamp"})
end}
