--@use session
local host = "https://" .. trim(kopplo.setting("address"))
if not host:match(":%d+$") then host = host .. ":8080" end
host = host .. "/api/4/"
local cloud = session{query = "access_token",
  sign_in = function() return {url = host .. "auth/login", json = {pwd = kopplo.setting("password"), remember = 1}, own_certificate = true} end,
  use = function(d) return d.access_token, tonumber(d.expires_in) end}
local again
local zones = {stop = true}
local function tell(path, body, name) order({url = host .. path, json = body, own_certificate = true}, name, again, cloud) end
again = poll{who = "RainMachine", ask = cloud, url = host .. "zone", own_certificate = true, keys = zones, use = function(d)
  if type(d.zones) ~= "table" then return "not understood" end
  for _, z in ipairs(d.zones) do
    if z.active and z.uid then
      local k = "zone_" .. math.floor(z.uid)
      zones[k], zones[k .. "_left"] = true, true
      show(k, (tonumber(z.state) or 0) > 0, {name = z.name, type = "switch", on_set = function(v)
        if v then tell("zone/" .. math.floor(z.uid) .. "/start", {time = math.floor(kopplo.setting("minutes")) * 60}, z.name)
        else tell("zone/" .. math.floor(z.uid) .. "/stop", {zid = z.uid}, z.name) end
      end})
      show(k .. "_left", (tonumber(z.remaining) or 0) // 60, {name = z.name .. ", time left", unit = "min", class = "duration"})
    end
  end
  show("stop", true, {name = "Stop all watering", type = "button", on_set = function() tell("watering/stopall", {all = true}, "Stop all watering") end})
end}
local held = {rain_delay = true, freeze = true, rain_sensor = true, hold = true}
poll{who = "RainMachine", ask = cloud, url = host .. "restrictions/currently", own_certificate = true, first = 4, every = 300, keys = held, use = function(d)
  if type(d.rainDelay) ~= "boolean" then return "not understood" end
  show_all(d, {{"rainDelay", "rain_delay", "Held back by rain delay", type = "binary_sensor"}, {"freeze", "freeze", "Held back by frost", type = "binary_sensor"}, {"rainSensor", "rain_sensor", "Rain sensor", nil, "moisture", type = "binary_sensor"}})
  show("hold", math.max(0, (tonumber(d.rainDelayCounter) or 0) // 1440), {name = "Rain delay", unit = "d", type = "number", min = 0, max = 7, step = 1, on_set = function(v) tell("restrictions/raindelay", {rainDelay = math.floor(v)}, "Rain delay") end})
end}
poll{who = "RainMachine", ask = cloud, url = host .. "program", own_certificate = true, first = 8, every = 3600, keys = {}, max_body = 131072, use = function(d)
  for _, p in ipairs(type(d.programs) == "table" and d.programs or {}) do
    if p.uid and p.active then show("program_" .. math.floor(p.uid), true, {name = "Run " .. (p.name or "program"), type = "button", on_set = function() tell("program/" .. math.floor(p.uid) .. "/start", {pid = p.uid}, p.name) end}) end
  end
end}
