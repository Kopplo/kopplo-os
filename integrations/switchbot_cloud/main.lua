--@use web
local base, token, secret = "https://api.switch-bot.com/v1.1/devices", trim(kopplo.setting("token")), trim(kopplo.setting("secret"))
local function ask(r, done)
  local t, once = tostring(math.floor((kopplo.now() or 0) * 1000)), kopplo.base64(kopplo.random(12))
  r.headers = {Authorization = token, sign = kopplo.base64(kopplo.hash("sha256", token .. t .. once, secret)), t = t, nonce = once, charset = "utf8"}
  request(r, function(d, res)
    if d and d.statusCode ~= 100 then return done(nil, {status = 502, error = tostring(d.message)}) end
    done(d, res)
  end)
end
local list, at, again, renew, known = nil, 0, nil, 0, {}
local function tell(x, command, parameter, name)
  ask({url = base .. "/" .. x.id .. "/commands", json = {command = command, parameter = parameter or "default", commandType = "command"}}, function(_, res)
    if res.status ~= 200 then kopplo.log("The device did not accept the change", x.name .. ", " .. name, res.error or "HTTP " .. res.status) end
    -- The cloud needs some seconds to know what the device did.
    kopplo.after(5, function() again(x) end)
  end)
end
local function show_device(x, s)
  local k, about, t = x.key, {id = x.key:sub(1, -2), name = x.name, model = x.type}, x.type
  local function put(key, value, more) if value ~= nil then more.device = about show(k .. key, value, more) end end
  local function button(key, name, command, parameter) put(key, true, {name = name, type = "button", on_set = function() tell(x, command, parameter, name) end}) end
  put("temperature", tonumber(s.temperature), {name = "Temperature", unit = "°C", class = "temperature"})
  put("humidity", tonumber(s.humidity), {name = "Humidity", unit = "%", class = "humidity"})
  put("co2", tonumber(s.CO2), {name = "Carbon dioxide", unit = "ppm", class = "carbon_dioxide"})
  put("battery", tonumber(s.battery), {name = "Battery", unit = "%", class = "battery"})
  put("light", tonumber(s.lightLevel), {name = "Light, level"})
  if type(s.moveDetected) == "boolean" and t ~= "Contact Sensor" then put("motion", s.moveDetected, {name = "Motion", type = "binary_sensor", class = "motion"}) end
  if s.openState then put("open", s.openState ~= "close", {name = "Open", type = "binary_sensor", class = "opening"}) end
  if t == "Water Detector" then put("leak", s.status == 1, {name = "Leak", type = "binary_sensor", class = "moisture"}) end
  put("voltage", tonumber(s.voltage), {name = "Voltage", unit = "V", class = "voltage"})
  if s.voltage then put("power", tonumber(s.weight or s.power), {name = "Power", unit = "W", class = "power"}) end
  if tonumber(s.electricCurrent) then put("current", s.electricCurrent / 1000, {name = "Current", unit = "A", class = "current"}) end
  local on = type(s.power) == "string" and s.power:lower() or type(s.switchStatus) == "number" and (s.switchStatus == 1 and "on" or "off")
  if t == "Bot" and s.deviceMode ~= "switchMode" then button("press", "Press", "press")
  elseif on == "on" or on == "off" then put("on", on == "on", {name = "On", type = "switch", on_set = function(v) tell(x, v and "turnOn" or "turnOff", nil, "On") end}) end
  if on and tonumber(s.brightness) then put("brightness", tonumber(s.brightness), {name = "Brightness", unit = "%", type = "number", min = 1, max = 100, step = 1, on_set = function(v) tell(x, "setBrightness", tostring(math.floor(v)), "Brightness") end}) end
  if on and tonumber(s.colorTemperature) then put("temperature_of_light", tonumber(s.colorTemperature), {name = "Colour temperature", unit = "K", type = "number", min = 2700, max = 6500, step = 100, on_set = function(v) tell(x, "setColorTemperature", tostring(math.floor(v)), "Colour temperature") end}) end
  if tonumber(s.slidePosition) and (t:find("^Curtain") or t == "Roller Shade") then
    -- SwitchBot counts how far it is closed; here 100 is open, as in Home Assistant.
    put("position", 100 - s.slidePosition, {name = "Open", unit = "%", type = "number", min = 0, max = 100, step = 1, on_set = function(v)
      local to = math.floor(100 - v)
      tell(x, "setPosition", t == "Roller Shade" and to or "0,ff," .. to, "Open")
    end})
    if t ~= "Roller Shade" then button("stop", "Stop", "pause") end
  end
  if type(s.lockState) == "string" then
    put("locked", s.lockState == "locked", {name = "Locked", type = "switch", on_set = function(v)
      if v then return tell(x, "lock", nil, "Locked") end
      if option("allow_unlock") then return tell(x, "unlock", nil, "Locked") end
      kopplo.log("Unlocking is not allowed in the settings of this integration", x.name)
      again(x)
    end})
    put("jammed", s.lockState == "jammed", {name = "Stuck", type = "binary_sensor", class = "problem"})
    if type(s.doorState) == "string" then put("door", s.doorState ~= "closed" and s.doorState ~= "close", {name = "Door open", type = "binary_sensor", class = "door"}) end
  end
  if type(s.workingStatus) == "string" then
    put("state", s.workingStatus, {name = "State"})
    button("start", "Start", "start") button("pause", "Stop", "stop") button("dock", "Back to the dock", "dock")
  end
end
local line = contact()
local function look(x)
  ask({url = base .. "/" .. x.id .. "/status"}, function(d, res)
    if res.status == 401 then return line.failed("SwitchBot refuses the token or the secret") end
    if not d or type(d.body) ~= "table" then return line.failed("SwitchBot does not answer: %s", res.error or "HTTP " .. res.status) end
    line.ok()
    show_device(x, d.body)
  end)
end
again = look
local HAS = {"Bot", "Curtain", "Plug", "Bulb", "Strip", "Light", "Meter", "Sensor", "Detector", "Lock", "Vacuum", "K10", "K20", "S20", "Hub 2", "Hub 3", "Relay Switch", "Roller Shade", "Fan", "Humidifier", "Purifier", "WoIOSensor", "Lamp"}
-- One device after another, so that each is asked for once every `interval`. SwitchBot allows 10 000 questions a day.
local function round()
  local now = kopplo.now() or 0
  if not list or now > renew then
    return ask({url = base}, function(d, res)
      if res.status == 401 then line.failed("SwitchBot refuses the token or the secret") return kopplo.after(60, round) end
      if not d or type(d.body) ~= "table" or type(d.body.deviceList) ~= "table" then line.failed("SwitchBot does not answer: %s", res.error or res.status == 200 and "not understood" or "HTTP " .. res.status) return kopplo.after(30, round) end
      list, renew, at = {}, now + 43200, 0
      for _, x in ipairs(d.body.deviceList) do
        for _, w in ipairs(HAS) do if type(x.deviceId) == "string" and tostring(x.deviceType):find(w, 1, true) then
          list[#list + 1] = {id = x.deviceId, key = "d" .. x.deviceId:sub(-6):lower():gsub("%W", "_") .. "_", name = x.deviceName or x.deviceType, type = x.deviceType}
          break
        end end
      end
      for _, x in ipairs(type(d.body.infraredRemoteList) == "table" and d.body.infraredRemoteList or {}) do
        if type(x.deviceId) == "string" then
          local r = {id = x.deviceId, key = "r" .. x.deviceId:sub(-6):lower():gsub("%W", "_") .. "_", name = x.deviceName or "Remote", type = x.remoteType}
          for _, b in ipairs{{"on", "On", "turnOn"}, {"off", "Off", "turnOff"}} do
            show(r.key .. b[1], true, {name = b[2], type = "button", device = {id = r.key:sub(1, -2), name = r.name, model = r.type}, on_set = function() ask({url = base .. "/" .. r.id .. "/commands", json = {command = b[3], parameter = "default", commandType = "command"}}, function(_, y) if y.status ~= 200 then kopplo.log("The device did not accept the change", r.name, y.error or "HTTP " .. y.status) end end) end})
          end
        end
      end
      line.ok()
      kopplo.after(1, round)
    end)
  end
  if #list == 0 then return kopplo.after(600, round) end
  at = at % #list + 1
  look(list[at])
  -- The first round goes fast, so that all is seen at once.
  local first = not known[list[at].id]
  known[list[at].id] = true
  kopplo.after(first and 2 or math.max(1, (option("interval") or 600) / #list), round)
end
kopplo.after(1, round)
