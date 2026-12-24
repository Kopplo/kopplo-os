--@use web
local WORDS = {[0] = "Paused", [1] = "Not checked yet", [2] = "Up", [8] = "Seems down", [9] = "Down"}
poll{who = "UptimeRobot", denied = "UptimeRobot refuses the key", request = function()
  return {url = "https://api.uptimerobot.com/v2/getMonitors", body = "format=json&limit=50&api_key=" .. trim(kopplo.setting("key")), headers = {["Content-Type"] = "application/x-www-form-urlencoded"}, max_body = 200000}
end, use = function(d)
  if d.stat == "fail" then return tostring(pick(d, "error.message") or "HTTP 401") end
  if type(d.monitors) ~= "table" then return "not understood" end
  for _, m in ipairs(d.monitors) do
    if m.id then
      local k, about = "m" .. math.floor(m.id), {id = "m" .. math.floor(m.id), name = m.friendly_name, model = m.url}
      show(k .. "_up", m.status == 2, {name = "Up", type = "binary_sensor", class = "connectivity", device = about})
      show(k .. "_status", WORDS[m.status] or "Unknown", {name = "Status", type = "sensor", device = about})
    end
  end
end}
