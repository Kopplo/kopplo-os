--@use web
poll{who = "MET Norway", url = string.format("https://api.met.no/weatherapi/metalerts/2.0/current.json?lat=%.3f&lon=%.3f&lang=en", kopplo.setting("latitude"), kopplo.setting("longitude")), headers = {["User-Agent"] = "KopploOS github.com/Kopplo/kopplo-os"}, max_body = 200000, use = function(d)
  if type(d.features) ~= "table" then return "not understood" end
  local RANK, WORDS, worst, names = {Green = 0, Yellow = 1, Orange = 2, Red = 3}, {[0] = "None", "Yellow", "Orange", "Red"}, 0, {}
  for _, f in ipairs(d.features) do
    local p = f.properties or {}
    worst = math.max(worst, RANK[p.riskMatrixColor] or 1)
    local n = p.eventAwarenessName or p.event
    if n and not names[n] then names[n] = true names[#names + 1] = n end
  end
  show("warning", #d.features > 0, {name = "Warning", type = "binary_sensor", class = "safety"})
  show("level", WORDS[worst], {name = "Level", type = "sensor"})
  show("what", #names > 0 and table.concat(names, ", ") or "None", {name = "Kind of warning", type = "sensor"})
end}
