--@use web
local lat, lon = kopplo.setting("latitude"), kopplo.setting("longitude")
local name = trim(option("network") or ""):gsub("[^%w%-_]", "")
local function far(x)
  if type(x.latitude) ~= "number" or type(x.longitude) ~= "number" then return 1e9 end
  local a, b = (x.latitude - lat) * 111.2, (x.longitude - lon) * 111.2 * math.cos(math.rad(lat))
  return math.sqrt(a * a + b * b)
end
local base = "https://api.citybik.es/v2/networks"
local again
again = poll{who = "CityBikes", request = function()
  if name == "" then return {url = base .. "?fields=id,location", max_body = 262144} end
  return {url = base .. "/" .. name .. "?fields=stations", max_body = 262144}
end, use = function(d)
  if type(d.networks) == "table" then
    local best, km
    for _, n in ipairs(d.networks) do
      local f = far(n.location or {})
      if not km or f < km then best, km = n.id, f end
    end
    if not best or km > 100 then return "no city bikes within 100 km" end
    name = best
    kopplo.after(2, again)
    return
  end
  local list = pick(d, "network.stations")
  if type(list) ~= "table" then return "not understood" end
  for _, s in ipairs(list) do s.km = far(s) end
  table.sort(list, function(a, b) return a.km < b.km end)
  local near = 0
  for i = 1, math.min(#list, kopplo.setting("stations")) do
    local s = list[i]
    local dev = {id = "p" .. i, name = tostring(s.name):sub(1, 40)}
    show("p" .. i .. "_bikes", s.free_bikes, {name = "Bikes", device = dev})
    show("p" .. i .. "_slots", s.empty_slots, {name = "Empty places", device = dev})
    show("p" .. i .. "_away", math.floor(s.km * 1000 + 0.5), {name = "Away", unit = "m", class = "distance", device = dev})
    near = near + (s.free_bikes or 0)
  end
  show("bikes", near, {name = "Bikes at these stations"})
end}
