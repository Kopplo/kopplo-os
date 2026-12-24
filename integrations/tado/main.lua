--@use oauth
local HOST = {["User-Agent"] = "KopploOS"}
local cloud = oauth{who = "tado", url = "https://login.tado.com/oauth2/token", id = "1bb50063-6b0c-4d11-bd99-387f4a91cc46", send = HOST,
  device = {url = "https://login.tado.com/oauth2/device_authorize", scope = "offline_access"}}
local api, hops, denied = "https://my.tado.com/api/v2/", "https://hops.tado.com/", "tado refuses the login"
local HOLD = kopplo.setting("hold") == "Until you change it" and "MANUAL" or "NEXT_TIME_BLOCK"
local home, new, again, zones
-- tado allows only some hundred questions a day without a subscription, so everything is asked for at once and seldom.
local function send(method, url, json, name) order({url = url, method = method, json = json, body = not json and "" or nil}, name, again, cloud) end
local function battery(k, list, about)
  local low
  for _, x in ipairs(type(list) == "table" and list or {}) do if x.batteryState then low = low or x.batteryState ~= "NORMAL" end end
  if low ~= nil then show(k .. "battery_low", low, {name = "Battery low", type = "binary_sensor", class = "battery", device = about}) end
end
local function room(id, name, r)
  local k = "z" .. id .. "_"
  local about = {id = "z" .. id, name = name}
  if r.temperature then show(k .. "temperature", r.temperature, {name = "Temperature", unit = "°C", class = "temperature", device = about}) end
  if r.humidity then show(k .. "humidity", r.humidity, {name = "Humidity", unit = "%", class = "humidity", device = about}) end
  if r.heating then show(k .. "heating", r.heating, {name = "Heating", unit = "%", class = "power_factor", device = about}) end
  show(k .. "window", r.window, {name = "Open window", type = "binary_sensor", class = "window", device = about})
  show(k .. "contact", r.online, {name = "In contact", type = "binary_sensor", class = "connectivity", device = about})
  if r.min then show(k .. "set", r.set or r.min, {name = "Set temperature", unit = "°C", class = "temperature", type = "number", min = r.min, max = r.max, step = r.step or 0.5, device = about, on_set = r.on_set}) end
  show(k .. "mode", r.mode, {name = "Mode", type = "select", options = r.modes, device = about, on_set = r.on_mode})
end
local AC = {COOL = "Cool", HEAT = "Heat", DRY = "Dry", FAN = "Fan", AUTO = "Automatic"}
local function old_home(d)
  for _, z in ipairs(zones) do
    local s = d.zoneStates[tostring(z.id)]
    if type(s) == "table" and type(s.setting) == "table" then
      local kind, set, manual = z.type, s.setting, type(s.overlay) == "table"
      local url = api .. "homes/" .. home .. "/zones/" .. z.id .. "/overlay"
      local function over(setting, what) send("PUT", url, {setting = setting, termination = {type = HOLD}}, z.name .. ", " .. what) end
      local r = {online = pick(s, "link.state") == "ONLINE", window = type(s.openWindow) == "table" or s.openWindowDetected == true, temperature = pick(s, "sensorDataPoints.insideTemperature.celsius"), humidity = pick(s, "sensorDataPoints.humidity.percentage"), heating = pick(s, "activityDataPoints.heatingPower.percentage"), set = pick(set, "temperature.celsius")}
      if kind == "AIR_CONDITIONING" then
        -- Fan speed and flaps are kept as they are: tado wants the whole setting each time.
        local function with(mode, t)
          local c = {type = kind, power = "ON", mode = mode, temperature = t and mode ~= "FAN" and mode ~= "DRY" and {celsius = t} or nil}
          for _, f in ipairs{"fanSpeed", "fanLevel", "swing", "verticalSwing", "horizontalSwing", "light"} do c[f] = set[f] end
          return c
        end
        r.min, r.max, r.step, r.modes = 16, 30, 1, {"Schedule", "Cool", "Heat", "Dry", "Fan", "Automatic", "Off"}
        r.mode = not manual and "Schedule" or set.power ~= "ON" and "Off" or AC[set.mode]
        r.on_set = function(v) over(with((set.mode == "COOL" or set.mode == "HEAT") and set.mode or "COOL", v), "set temperature") end
        r.on_mode = function(v)
          if v == "Schedule" then return send("DELETE", url, nil, z.name .. ", mode") end
          if v == "Off" then return over({type = kind, power = "OFF"}, "mode") end
          for m, name in pairs(AC) do if name == v then over(with(m, r.set or 22), "mode") end end
        end
      else
        local water = kind == "HOT_WATER"
        r.min, r.max, r.step, r.modes = water and 30 or 5, water and 65 or 25, water and 1 or 0.5, {"Schedule", "On", "Off"}
        if water and set.power == "ON" and not r.set then r.min = nil end          -- a boiler that only knows on and off
        r.mode = not manual and "Schedule" or set.power == "ON" and "On" or "Off"
        r.on_set = function(v) over({type = kind, power = "ON", temperature = {celsius = v}}, "set temperature") end
        r.on_mode = function(v)
          if v == "Schedule" then send("DELETE", url, nil, z.name .. ", mode")
          elseif v == "Off" then over({type = kind, power = "OFF"}, "mode")
          else over({type = kind, power = "ON", temperature = not (water and not r.min) and {celsius = r.set or water and 55 or 20} or nil}, "mode") end
        end
      end
      room(z.id, z.name, r)
      battery("z" .. z.id .. "_", z.devices, {id = "z" .. z.id, name = z.name})
    end
  end
end
local function new_home(d)
  for _, x in ipairs(d) do
    if x.id then
      local url = hops .. "homes/" .. home .. "/rooms/" .. x.id
      local now = pick(x, "setting.temperature.value")
      local function over(setting, what) send("POST", url .. "/manualControl", {setting = setting, termination = {type = HOLD}}, x.name .. ", " .. what) end
      room(x.id, x.name, {online = pick(x, "connection.state") ~= "DISCONNECTED", window = type(x.openWindow) == "table" and x.openWindow.activated == true, temperature = pick(x, "sensorDataPoints.insideTemperature.value"), humidity = pick(x, "sensorDataPoints.humidity.percentage"), heating = pick(x, "heatingPower.percentage"), set = now, min = 5, max = 30,
        modes = {"Schedule", "On", "Off"}, mode = type(x.manualControlTermination) ~= "table" and "Schedule" or pick(x, "setting.power") == "ON" and "On" or "Off",
        on_set = function(v) over({power = "ON", temperature = {value = v}}, "set temperature") end,
        on_mode = function(v)
          if v == "Schedule" then send("POST", url .. "/resumeSchedule", {}, x.name .. ", mode")
          elseif v == "Off" then over({power = "OFF"}, "mode")
          else over({power = "ON", temperature = {value = now or 20}}, "mode") end
        end})
    end
  end
end
local presence
again = poll{who = "tado", denied = denied, ask = cloud, max_body = 131072, request = function()
  if not home then return {url = api .. "me"} end
  if new == nil then return {url = api .. "homes/" .. home} end
  if new then return {url = hops .. "homes/" .. home .. "/rooms", max_body = 131072} end
  if not zones then return {url = api .. "homes/" .. home .. "/zones", max_body = 131072} end
  return {url = api .. "homes/" .. home .. "/zoneStates", max_body = 131072}
end, use = function(d)
  if not home then
    home = pick(d, "homes.1.id")
    if not home then return "no home in the account" end
    home = math.floor(home)
  elseif new == nil then
    if d.id == nil then return "not understood" end
    new = d.generation == "LINE_X"
  elseif new then return new_home(d)
  elseif not zones then
    if #d == 0 then return "no zones in the home" end
    zones = {}
    for _, z in ipairs(d) do if z.id then z.id = math.floor(z.id) zones[#zones + 1] = {id = z.id, name = z.name, type = z.type, devices = z.devices} end end
  else
    if type(d.zoneStates) ~= "table" then return "not understood" end
    return old_home(d)
  end
  kopplo.after(1, again)
end}
presence = poll{who = "tado", denied = denied, ask = cloud, first = 20, keys = {presence = true}, request = function() return {url = api .. "homes/" .. (home or 0) .. "/state", skip = not home} end, use = function(d)
  if not d.presence then return "not understood" end
  show("presence", d.presence == "HOME" and "Home" or "Away", {name = "Home or away", type = "select", options = {"Home", "Away"}, on_set = function(v)
    order({url = api .. "homes/" .. home .. "/presenceLock", method = "PUT", json = {homePresence = v == "Home" and "HOME" or "AWAY"}}, "Home or away", presence, cloud)
  end})
end}
