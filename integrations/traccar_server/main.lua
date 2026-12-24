--@use web
local host = "http://" .. trim(kopplo.setting("address"))
if not host:match(":%d+$") then host = host .. ":8082" end
local headers = {Authorization = "Bearer " .. trim(kopplo.setting("token")), Accept = "application/json"}
local lat, lon, names = math.rad(kopplo.setting("latitude")), math.rad(kopplo.setting("longitude")), {}
poll{who = "Traccar", denied = "Traccar refuses the token", url = host .. "/api/devices", headers = headers, max_body = 131072, every = 300, keys = {}, use = function(d)
  for _, x in ipairs(d) do if x.id and not x.disabled then names[x.id] = x end end
end}
poll{who = "Traccar", denied = "Traccar refuses the token", url = host .. "/api/positions", headers = headers, max_body = 131072, first = 3, use = function(d)
  for _, p in ipairs(d) do
    local x = names[p.deviceId]
    if x and tonumber(p.latitude) and tonumber(p.longitude) then
      local k = "d" .. math.floor(x.id) .. "_"
      local about = {id = k:sub(1, -2), name = x.name, model = type(x.model) == "string" and x.model or nil}
      local a, b = math.rad(p.latitude), math.rad(p.longitude)
      local h = math.sin((a - lat) / 2) ^ 2 + math.cos(a) * math.cos(lat) * math.sin((b - lon) / 2) ^ 2
      local m = 12742000 * math.asin(math.min(1, math.sqrt(h)))
      show(k .. "home", m <= kopplo.setting("home"), {name = "At home", type = "binary_sensor", class = "presence", device = about})
      show(k .. "distance", tonumber(string.format("%.1f", m / 1000)), {name = "Distance from home", unit = "km", class = "distance", device = about})
      show(k .. "speed", tonumber(p.speed) and tonumber(string.format("%.0f", p.speed * 1.852)), {name = "Speed", unit = "km/h", class = "speed", device = about})
      show(k .. "contact", x.status == "online", {name = "In contact", type = "binary_sensor", class = "connectivity", device = about})
      show_all(p, {{"attributes.batteryLevel", "battery", "Battery", "%", "battery", 1}, {"attributes.ignition", "ignition", "Ignition", type = "binary_sensor"}, {"attributes.motion", "moving", "Moving", nil, "motion", type = "binary_sensor"}, {"attributes.totalDistance", "odometer", "Driven in total", "km", "distance", 0.001}}, k, about)
    end
  end
end}
