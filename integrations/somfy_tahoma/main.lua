--@use web
local base = "https://" .. trim(kopplo.setting("address")) .. ":8443/enduser-mobile-web/1/enduserAPI/"
local head, again = {Authorization = "Bearer " .. trim(kopplo.setting("token"))}, nil
local GUARDED = {GarageDoor = true, Gate = true, DoorLock = true}
local SENSORS = {["core:TemperatureState"] = {"temperature", "Temperature", "°C", "temperature"}, ["core:RelativeHumidityState"] = {"humidity", "Humidity", "%", "humidity"}, ["core:LuminanceState"] = {"light", "Light", "lx", "illuminance"}, ["core:CO2ConcentrationState"] = {"co2", "Carbon dioxide", "ppm", "carbon_dioxide"},
  ["core:BatteryLevelState"] = {"battery", "Battery", "%", "battery"}, ["core:ElectricPowerConsumptionState"] = {"power", "Power", "W", "power"}, ["core:ElectricEnergyConsumptionState"] = {"energy", "Energy", "kWh", "energy", 0.001}, ["core:SunEnergyState"] = {"sun", "Sun", "W/m²", "irradiance"}, ["core:WindSpeedState"] = {"wind", "Wind", "km/h", "wind_speed"}}
local YES = {["core:ContactState"] = {"open", "Open", "opening", "open"}, ["core:OccupancyState"] = {"motion", "Motion", "motion", "personInside"}, ["core:SmokeState"] = {"smoke", "Smoke", "smoke", "detected"}, ["core:WaterDetectionState"] = {"leak", "Leak", "moisture", "detected"}, ["core:RainState"] = {"rain", "Rain", "moisture", "detected"}}
again = poll{who = "The TaHoma box", denied = "The TaHoma box refuses the token", url = base .. "setup/devices", headers = head, own_certificate = true, max_body = 262144, use = function(d)
  if #d == 0 and next(d) then return "not understood" end
  for _, x in ipairs(d) do
    local url, def = x.deviceURL, type(x.definition) == "table" and x.definition or {}
    if type(url) == "string" and type(x.states) == "table" and #x.states > 0 then
      local id = url:match("([^/]+)$"):sub(-12):lower():gsub("%W", "_")
      local k, about, class = "d" .. id .. "_", {id = "d" .. id, name = x.label, model = def.uiClass}, def.uiClass or ""
      local can, s = {}, {}
      for _, c in ipairs(type(def.commands) == "table" and def.commands or {}) do can[c.commandName or c.name or ""] = true end
      for _, v in ipairs(x.states) do if v.name then s[v.name] = v.value end end
      local function tell(what, command, ...)
        if GUARDED[class] and command ~= "close" and command ~= "stop" and command ~= "lock" and not option("allow_open") then return kopplo.log("Opening is not allowed in the settings of this integration", x.label) end
        order({url = base .. "exec/apply", headers = head, own_certificate = true, json = {label = "Kopplo OS", actions = {{deviceURL = url, commands = {{name = command, parameters = select("#", ...) > 0 and {...} or nil}}}}}}, x.label .. ", " .. what, again)
      end
      local function put(key, value, more) more.device = about show(k .. key, value, more) end
      local function button(key, name, command) if can[command] then put(key, true, {name = name, type = "button", on_set = function() tell(name, command) end}) end end
      local closed = tonumber(s["core:ClosureState"])
      if closed then
        -- Somfy counts how far it is closed; here 100 is open, as in Home Assistant.
        put("position", math.max(0, 100 - math.floor(closed)), {name = "Open", unit = "%", type = can.setClosure and "number" or nil, min = 0, max = 100, step = 1, on_set = can.setClosure and function(v) tell("Open", "setClosure", math.floor(100 - v)) end or nil})
      elseif s["core:OpenClosedState"] then put("closed", s["core:OpenClosedState"] == "closed", {name = "Closed", type = "binary_sensor"}) end
      local turn = tonumber(s["core:SlateOrientationState"])
      if turn and can.setOrientation then put("tilt", math.min(100, math.floor(turn)), {name = "Tilt", unit = "%", type = "number", min = 0, max = 100, step = 1, on_set = function(v) tell("Tilt", "setOrientation", math.floor(v)) end}) end
      if can.open and can.close then button("up", "Open", "open") button("down", "Close", "close") button("stop", "Stop", "stop") button("my", "Favourite position", "my") end
      if s["core:OnOffState"] and can.on then put("on", s["core:OnOffState"] == "on", {name = "On", type = "switch", on_set = function(v) tell("On", v and "on" or "off") end}) end
      local level = tonumber(s["core:LightIntensityState"])
      if level and can.setIntensity then put("brightness", math.floor(level), {name = "Brightness", unit = "%", type = "number", min = 0, max = 100, step = 1, on_set = function(v) tell("Brightness", "setIntensity", math.floor(v)) end}) end
      if s["core:LockedUnlockedState"] and can.lock then put("locked", s["core:LockedUnlockedState"] == "locked", {name = "Locked", type = "switch", on_set = function(v) tell("Locked", v and "lock" or "unlock") end}) end
      for name, m in pairs(SENSORS) do local v = tonumber(s[name]) if v then put(m[1], v * (m[5] or 1), {name = m[2], unit = m[3], class = m[4]}) end end
      for name, m in pairs(YES) do if type(s[name]) == "string" then put(m[1], s[name] == m[4], {name = m[2], type = "binary_sensor", class = m[3]}) end end
    end
  end
end}
