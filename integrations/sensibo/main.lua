local BASE, auth = "https://home.sensibo.com/api/v2/", "apiKey=" .. kopplo.setting("key"):gsub("[^%w%-_]", "")
local known, busy, fails, wait_until = {}, false, 0, 0
local MODE = {heat = "Heating", cool = "Cooling", fan = "Fan", dry = "Drying", auto = "Automatic"}
local poll

local function change(pod, what, value)
  kopplo.http({url = BASE .. "pods/" .. pod .. "/acStates/" .. what .. "?" .. auth, method = "PATCH", timeout = 20, max_body = 20000,
    headers = {["Content-Type"] = "application/json"}, body = kopplo.json_encode({newValue = value})}, function(res)
      if res.status ~= 200 then kopplo.log("Sensibo did not accept the change", res.error or res.status) end
      kopplo.after(3, poll)
    end)
end

local function put(id, room, part, name, value, extra)
  if value == nil then return end
  local key = id .. "_" .. part
  if not known[key] then
    known[key] = true
    local e = extra or {}
    e.key, e.name, e.device = key, name, {id = id, name = room}
    kopplo.entity(e)
  end
  kopplo.update(key, value)
end

poll = function()
  if busy or (kopplo.now() or 0) < wait_until then return end
  busy = true
  kopplo.http({url = BASE .. "users/me/pods?fields=id,room,productModel,acState,measurements,connectionStatus&" .. auth, timeout = 20, max_body = 60000}, function(res)
    busy = false
    local d = res.status == 200 and kopplo.json_decode(res.body)
    if type(d) ~= "table" or type(d.result) ~= "table" then
      fails = fails + 1
      wait_until = (kopplo.now() or 0) + math.min(1800, 60 * fails)
      if res.status == 401 or res.status == 403 then kopplo.status("Sensibo does not accept the key") else kopplo.status("No contact with Sensibo: %s", res.error or res.status) end
      if fails == 3 then for key in pairs(known) do kopplo.update(key, nil) end end
      return
    end
    fails = 0
    kopplo.status()
    for _, p in ipairs(d.result) do
      local id = tostring(p.id):lower():gsub("[^%w]", "")
      local room = type(p.room) == "table" and p.room.name or "Sensibo"
      local m, s = type(p.measurements) == "table" and p.measurements or {}, type(p.acState) == "table" and p.acState or {}
      put(id, room, "temperature", "temperature", m.temperature, {unit = "°C", class = "temperature"})
      put(id, room, "humidity", "humidity", m.humidity, {unit = "%", class = "humidity"})
      put(id, room, "on", "on", s.on, {type = "switch", on_set = function(v) change(p.id, "on", v) end})
      put(id, room, "target", "set temperature", s.targetTemperature, {type = "number", unit = "°C", class = "temperature", min = 10, max = 32, step = 1,
        on_set = function(v) change(p.id, "targetTemperature", math.floor(v + 0.5)) end})
      put(id, room, "mode", "mode", MODE[s.mode], {type = "select", options = {"Automatic", "Heating", "Cooling", "Drying", "Fan"},
        on_set = function(v) for m, word in pairs(MODE) do if word == v then change(p.id, "mode", m) end end end})
      put(id, room, "fan", "fan", s.fanLevel)
      put(id, room, "feels_like", "feels like", m.feelsLike, {unit = "°C", class = "temperature"})
      put(id, room, "motion", "motion", m.motion, {type = "binary_sensor", class = "motion"})
      put(id, room, "occupied", "somebody there", m.roomIsOccupied, {type = "binary_sensor", class = "occupancy"})
      put(id, room, "voc", "VOC", m.tvoc, {unit = "ppb", class = "volatile_organic_compounds_parts"})
      -- A Pure only says how good the air is, the others measure it.
      if p.productModel == "pure" then put(id, room, "air", "air quality", ({"Good", "Moderate", "Bad"})[m.pm25])
      else put(id, room, "pm25", "particles PM2.5", m.pm25, {unit = "µg/m³", class = "pm25"}) end
      put(id, room, "co2", "carbon dioxide", m.co2, {unit = "ppm", class = "carbon_dioxide"})
    end
  end)
end
kopplo.after(1, poll)
kopplo.every(kopplo.setting("interval"), poll)
