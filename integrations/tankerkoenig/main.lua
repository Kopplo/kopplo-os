--@use web
poll{who = "Tankerkönig", denied = "Tankerkönig refuses the key", url = string.format("https://creativecommons.tankerkoenig.de/json/list.php?lat=%.4f&lng=%.4f&rad=%d&sort=dist&type=all&apikey=%s", kopplo.setting("latitude"), kopplo.setting("longitude"), math.floor(kopplo.setting("radius")), trim(kopplo.setting("key"))), max_body = 200000, use = function(d)
  if type(d.stations) ~= "table" then return tostring(d.message or "not understood") end
  for _, f in ipairs{{"e5", "E5"}, {"e10", "E10"}, {"diesel", "Diesel"}} do
    local best
    for _, s in ipairs(d.stations) do if s.isOpen and tonumber(s[f[1]]) and (not best or s[f[1]] < best[f[1]]) then best = s end end
    show(f[1], best and best[f[1]], {name = f[2] .. ", cheapest", unit = "EUR/L", class = "monetary"})
    show(f[1] .. "_where", best and trim((best.brand ~= "" and best.brand or best.name) .. ", " .. (best.street or "")) or "Closed", {name = f[2] .. ", where", type = "sensor"})
  end
  for i = 1, math.min(#d.stations, math.floor(kopplo.setting("most"))) do
    local s = d.stations[i]
    local k = key_of("s" .. tostring(s.id):sub(1, 8)) .. "_"
    local about = {id = k:sub(1, -2), name = trim((s.brand ~= "" and s.brand or s.name) .. " " .. (s.street or "")), model = s.place}
    show_all(s, {{"e5", "e5", "E5", "EUR/L", "monetary"}, {"e10", "e10", "E10", "EUR/L", "monetary"}, {"diesel", "diesel", "Diesel", "EUR/L", "monetary"}, {"dist", "distance", "Distance", "km", "distance"}, {"isOpen", "open", "Open", type = "binary_sensor"}}, k, about)
  end
end}
