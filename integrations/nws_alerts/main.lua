--@use web
poll{who = "The weather service", url = string.format("https://api.weather.gov/alerts/active?point=%.4f,%.4f", kopplo.setting("latitude"), kopplo.setting("longitude")), headers = {Accept = "application/geo+json"}, max_body = 200000, use = function(d)
  if type(d.features) ~= "table" then return "not understood" end
  local RANK, worst, names = {Minor = 1, Moderate = 2, Severe = 3, Extreme = 4}, 0, {}
  for _, f in ipairs(d.features) do
    local p = f.properties or {}
    worst = math.max(worst, RANK[p.severity] or 0)
    if p.event and not names[p.event] then names[p.event] = true names[#names + 1] = p.event end
  end
  show("warning", #d.features > 0, {name = "Warning", type = "binary_sensor", class = "safety"})
  show("count", #d.features, {name = "Warnings now"})
  show("level", ({[0] = "None", "Minor", "Moderate", "Severe", "Extreme"})[worst], {name = "Severity", type = "sensor"})
  show("what", #names > 0 and table.concat(names, ", ") or "None", {name = "Kind of warning", type = "sensor"})
end}
