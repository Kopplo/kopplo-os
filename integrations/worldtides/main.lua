--@use web
local lat, lon = kopplo.setting("latitude"), kopplo.setting("longitude")
local list = {}
local function tell()
  local now, seen = kopplo.now(), {}
  for _, e in ipairs(list) do
    local k = e.type == "High" and "high" or "low"
    if e.dt and e.dt > now and not seen[k] then
      seen[k] = true
      show(k .. "_time", math.floor(e.dt), {name = "Next " .. k .. " tide", class = "timestamp"})
      show(k .. "_height", e.height and math.floor(e.height * 100 + 0.5) / 100, {name = "Height at " .. k .. " tide", unit = "m", class = "distance"})
      if not seen.way then seen.way = true show("way", k == "high" and "Rising" or "Falling", {name = "The water is"}) end
    end
  end
end
poll{who = "WorldTides", denied = "WorldTides refuses the key", url = ("https://www.worldtides.info/api/v3?extremes&days=2&lat=%s&lon=%s&key=%s"):format(lat, lon, trim(kopplo.setting("key"))), use = function(d)
  if type(d.extremes) ~= "table" then return d.error or "not understood" end
  list = d.extremes
  tell()
end}
kopplo.every(300, tell)
