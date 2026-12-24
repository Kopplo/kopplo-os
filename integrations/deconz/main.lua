--@use several
local address = trim(kopplo.setting("address"))
local base = "http://" .. address .. ":" .. math.floor(kopplo.setting("port")) .. "/api"
if kopplo.setting("port") == 80 then base = "http://" .. address .. "/api" end
local key, sensors, lights, link, again = kopplo.kept("key"), {}, {}, nil, nil
if key == "" then key = nil end

local function send(path, what, name) order({url = base .. "/" .. key .. path, method = "PUT", json = what}, name, again) end
local function clean(s) return (tostring(s):lower():gsub("[^%w]", "")) end
-- All parts of one device have the same beginning of their number, so a sensor for temperature and humidity is one device.
local function about(x, id)
  local mac = tostring(x.uniqueid or ""):match("^[%x:]+")
  return {id = mac and #mac >= 23 and "z" .. clean(mac:sub(1, 23)) or id, name = x.name, model = x.modelid}
end
local function level(v) return math.floor(v / 2.55 + 0.5) end

local function light(id, x)
  local s, d, k = x.state or {}, about(x, "l" .. id), "l" .. id
  local kind, path = tostring(x.type), "/lights/" .. id .. "/state"
  if s.reachable == false then s = {on = nil} end
  if kind:find("Window covering") or kind:find("damper") then
    local lift = s.lift or s.bri and math.floor(s.bri / 2.54)
    show(k .. "_position", lift and 100 - lift, {name = "Position", unit = "%", type = "number", min = 0, max = 100, step = 1, device = d, on_set = function(v)
      send(path, x.state.lift ~= nil and {lift = math.floor(100 - v)} or {bri = math.floor((100 - v) * 2.54)}, "Position")
    end})
    show(k .. "_stop", "", {name = "Stop", type = "button", device = d, on_set = function() send(path, x.state.lift ~= nil and {stop = true} or {bri_inc = 0}, "Stop") end})
  elseif kind == "Door Lock" then
    show(k .. "_locked", s.on, {name = "Locked", type = "switch", device = d, on_set = function(v)
      if not v and not kopplo.setting("allow_unlock") then return kopplo.log("Unlocking is not allowed in the settings") end
      send(path, {on = v}, "Locked")
    end})
  elseif x.state and x.state.on ~= nil and not kind:find("Configuration tool") and not kind:find("Range extender") then
    show(k, s.on, {name = x.hascolor == nil and x.state.bri == nil and "On" or "Light", type = "switch", device = d, on_set = function(v) send(path, {on = v}, x.name) end})
    if x.state.bri then
      show(k .. "_level", s.bri and level(s.bri), {name = "Brightness", unit = "%", type = "number", min = 1, max = 100, step = 1, device = d, on_set = function(v)
        send(path, {on = true, bri = math.max(1, math.min(255, math.floor(v * 2.55 + 0.5)))}, "Brightness")
      end})
    end
    if x.state.ct and x.state.ct > 0 then
      show(k .. "_white", s.ct and s.ct > 0 and math.floor(10000 / s.ct + 0.5) * 100 or nil, {name = "Colour of white", unit = "K", type = "number", min = 2000, max = 6500, step = 100, device = d, on_set = function(v)
        send(path, {ct = math.floor(1000000 / v + 0.5)}, "Colour of white")
      end})
    end
  end
end

local function hundredth(v) return v / 100 end
-- What each kind of sensor tells: where it is, key, name, unit, class, how to read it.
local STATE = {
  {"temperature", "temperature", "Temperature", "°C", "temperature", hundredth}, {"humidity", "humidity", "Humidity", "%", "humidity", hundredth}, {"moisture", "moisture", "Moisture", "%", "moisture", hundredth},
  {"pressure", "pressure", "Air pressure", "hPa", "pressure"}, {"power", "power", "Power", "W", "power"}, {"voltage", "voltage", "Voltage", "V", "voltage"}, {"current", "current", "Current", "A", "current", 0.001}, {"consumption", "energy", "Energy", "kWh", "energy", 0.001},
  {"lightlevel", "light", "Light", "lx", "illuminance", function(v) return v > 0 and math.floor(10 ^ ((v - 1) / 10000) + 0.5) or 0 end},
  {"presence", "motion", "Motion", nil, "motion", type = "binary_sensor"}, {"open", "open", "Open", nil, "opening", type = "binary_sensor"}, {"water", "water", "Water leak", nil, "moisture", type = "binary_sensor"}, {"fire", "smoke", "Smoke", nil, "smoke", type = "binary_sensor"},
  {"carbonmonoxide", "co", "Carbon monoxide", nil, "carbon_monoxide", type = "binary_sensor"}, {"vibration", "vibration", "Vibration", nil, "vibration", type = "binary_sensor"}, {"alarm", "alarm", "Alarm", nil, "problem", type = "binary_sensor"}, {"tampered", "tampered", "Tampered with", nil, "tamper", type = "binary_sensor"},
  {"buttonevent", "button", "Button", type = "text", nil, nil, function(v) return string.format("%d", v) end}, {"airquality", "air", "Air quality", type = "text"}, {"pm2_5", "pm25", "PM2.5", "µg/m³", "pm25"}, {"airquality_co2_density", "co2", "Carbon dioxide", "ppm", "carbon_dioxide"},
}
local function sensor(id, x)
  local kind, c = tostring(x.type), x.config or {}
  -- What the gateway or an app has made up for itself is no device.
  if kind:find("^CLIP") or kind == "Daylight" or x.state == nil then return end
  local d, k, s = about(x, "s" .. id), "s" .. id .. "_", c.reachable == false and {} or x.state
  if kind:find("CarbonDioxide") then show(k .. "co2", s.measured_value, {name = "Carbon dioxide", unit = "ppm", class = "carbon_dioxide", device = d})
  elseif kind:find("ParticulateMatter") then show(k .. "pm25", s.measured_value, {name = "PM2.5", unit = "µg/m³", class = "pm25", device = d}) end
  for _, v in ipairs(STATE) do
    if x.state[v[1]] ~= nil then show_all(s[v[1]] ~= nil and {[v[1]] = s[v[1]]} or {}, {v}, k, d) end
    if x.state[v[1]] ~= nil and s[v[1]] == nil then kopplo.update(k .. v[2], nil) end
  end
  if c.battery then show(k .. "battery", c.battery, {name = "Battery", unit = "%", class = "battery", device = d}) end
  if x.state.lowbattery ~= nil and not c.battery then show(k .. "low", s.lowbattery, {name = "Battery is low", type = "binary_sensor", class = "battery", device = d}) end
  if kind:find("Thermostat") then
    local path = "/sensors/" .. id .. "/config"
    if c.heatsetpoint then show(k .. "target", c.heatsetpoint / 100, {name = "Wanted temperature", unit = "°C", class = "temperature", type = "number", min = 5, max = 35, step = 0.5, device = d, on_set = function(v) send(path, {heatsetpoint = math.floor(v * 100 + 0.5)}, "Wanted temperature") end}) end
    if c.mode then show(k .. "mode", c.mode, {name = "Mode", type = "select", options = {"off", "auto", "heat", "cool"}, device = d, on_set = function(v) send(path, {mode = v}, "Mode") end}) end
    if c.locked ~= nil then show(k .. "child", c.locked, {name = "Child lock", type = "switch", device = d, on_set = function(v) send(path, {locked = v}, "Child lock") end}) end
    if s.valve then show(k .. "valve", math.floor(s.valve / 2.55 + 0.5), {name = "Valve", unit = "%", device = d}) end
  end
end

-- The gateway calls out every change at once over a connection of its own; the look every so often is for the rest.
local function listen(port)
  if link then return end
  link = kopplo.connect({host = address, port = port, websocket = "/"}, function(event, data)
    if event == "closed" then link = nil return end
    if event ~= "data" then return end
    local e = kopplo.json_decode(data)
    if type(e) ~= "table" or e.t ~= "event" or e.e ~= "changed" or not e.id then return end
    local list, draw = e.r == "lights" and lights or e.r == "sensors" and sensors or {}, e.r == "lights" and light or sensor
    local x = list[tostring(e.id)]
    if not x then return end
    for _, part in ipairs{"state", "config"} do
      if type(e[part]) == "table" then x[part] = x[part] or {} for k, v in pairs(e[part]) do x[part][k] = v end end
    end
    draw(tostring(e.id), x)
  end)
end

again = poll{who = "deCONZ", denied = "Open Phoscon, Settings, Gateway, Advanced, and press Authenticate app", keys = nil, ask = several(request),
  refused = function()
    key = nil
    kopplo.keep("key", nil)
    kopplo.after(10, function() again() end)                  -- the gateway is open for one minute only
  end,
  request = function()
    if not key then return {list = {{url = base, method = "POST", json = {devicetype = "kopplo"}}}} end
    local u = base .. "/" .. key
    return {list = {{url = u .. "/lights", max_body = 262144}, {url = u .. "/sensors", max_body = 262144}, {url = u .. "/groups", max_body = 131072}, not link and {url = u .. "/config", max_body = 131072} or nil}}
  end, use = function(d)
    if not key then
      local name = pick(d, "1.1.success.username")
      if not name then return "not understood" end
      key = tostring(name):gsub("%W", "")
      kopplo.keep("key", key)
      return kopplo.after(1, again)
    end
    lights, sensors = {}, {}
    for id, x in pairs(d[1]) do if type(x) == "table" then x = {name = x.name, type = x.type, uniqueid = x.uniqueid, modelid = x.modelid, hascolor = x.hascolor, state = x.state} lights[id] = x light(id, x) end end
    for id, x in pairs(d[2]) do if type(x) == "table" then x = {name = x.name, type = x.type, uniqueid = x.uniqueid, modelid = x.modelid, state = x.state, config = x.config} sensors[id] = x sensor(id, x) end end
    for id, x in pairs(d[3]) do
      if type(x) == "table" and type(x.lights) == "table" and #x.lights > 0 and x.hidden ~= true then
        local dev, k, path = {id = "g" .. id, name = x.name, model = "Group"}, "g" .. id, "/groups/" .. id .. "/action"
        show(k, pick(x, "state.any_on"), {name = "Any light on", type = "switch", device = dev, on_set = function(v) send(path, {on = v}, x.name) end})
        local names, byname = {}, {}
        for _, s in ipairs(type(x.scenes) == "table" and x.scenes or {}) do if s.name and s.id and not byname[s.name] then names[#names + 1], byname[s.name] = s.name, s.id end end
        if #names > 0 then show(k .. "_scene", "", {name = "Scene", type = "select", options = names, device = dev, on_set = function(v)
          send("/groups/" .. id .. "/scenes/" .. byname[v] .. "/recall", {}, "Scene")
        end}) end
      end
    end
    if d[4] and d[4].websocketport then listen(math.floor(d[4].websocketport)) end
  end}
