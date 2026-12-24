--@use web
poll{who = "OpenUV", denied = "OpenUV refuses the key", url = string.format("https://api.openuv.io/api/v1/uv?lat=%.4f&lng=%.4f", kopplo.setting("latitude"), kopplo.setting("longitude")), headers = {["x-access-token"] = trim(kopplo.setting("key"))}, use = function(d)
  if type(d.result) ~= "table" or not tonumber(d.result.uv) then return "not understood" end
  local uv = d.result.uv
  show("uv", tonumber(string.format("%.1f", uv)), {name = "UV index"})
  show("level", uv < 3 and "Low" or uv < 6 and "Moderate" or uv < 8 and "High" or uv < 11 and "Very high" or "Extreme", {name = "UV level", type = "sensor"})
  show_all(d.result, {{"uv_max", "highest", "Highest UV index today", nil, nil, 1}, {"ozone", "ozone", "Ozone layer", "DU"}})
  show("time", tonumber(pick(d, "result.safe_exposure_time.st" .. kopplo.setting("skin"):sub(1, 1))) or 1440, {name = "Time without protection", unit = "min", class = "duration"})
end}
