--@use oauth
--@use words
local base = "https://api.home-connect.com/"
local cloud = oauth{who = "Home Connect", url = base .. "security/oauth/token", id = trim(kopplo.setting("id")), secret = trim(kopplo.setting("secret")), send = {Accept = "application/vnd.bsh.sdk.v1+json", ["Accept-Language"] = "en-GB"},
  device = {url = base .. "security/oauth/device_authorization", scope = "IdentifyAppliance Monitor Settings"}}
local LAST = {["BSH.Common.Status.OperationState"] = "State", ["BSH.Common.Status.DoorState"] = "Door", ["BSH.Common.Status.RemoteControlStartAllowed"] = "Remote start allowed", ["Refrigeration.Common.Status.Door.Refrigerator"] = "Door, fridge", ["Refrigeration.Common.Status.Door.Freezer"] = "Door, freezer", ["Cooking.Oven.Status.CurrentCavityTemperature"] = "Temperature inside",
  ["BSH.Common.Setting.PowerState"] = "Power", ["BSH.Common.Setting.ChildLock"] = "Child lock", ["Refrigeration.FridgeFreezer.Setting.SetpointTemperatureRefrigerator"] = "Set temperature, fridge", ["Refrigeration.FridgeFreezer.Setting.SetpointTemperatureFreezer"] = "Set temperature, freezer",
  ["Refrigeration.FridgeFreezer.Setting.SuperModeRefrigerator"] = "Super mode, fridge", ["Refrigeration.FridgeFreezer.Setting.SuperModeFreezer"] = "Super mode, freezer", ["Cooking.Common.Setting.Lighting"] = "Light", ["Cooking.Common.Setting.LightingBrightness"] = "Brightness of the light", ["BSH.Common.Setting.AmbientLightEnabled"] = "Ambient light", ["BSH.Common.Setting.AmbientLightBrightness"] = "Brightness of the ambient light"}
local RANGE = {["Refrigeration.FridgeFreezer.Setting.SetpointTemperatureRefrigerator"] = {2, 8, "°C", "temperature"}, ["Refrigeration.FridgeFreezer.Setting.SetpointTemperatureFreezer"] = {-24, -16, "°C", "temperature"}, ["Cooking.Common.Setting.LightingBrightness"] = {10, 100, "%"}, ["BSH.Common.Setting.AmbientLightBrightness"] = {10, 100, "%"}}
local HOT = {Oven = true, Hob = true, Cooktop = true, WarmingDrawer = true}
local known = {}
local function short(s) return key_of(tostring(s):match("([^.]+)$"):gsub("(%l)(%u)", "%1_%2"):gsub("Setpoint_Temperature", "set"):gsub("Super_Mode", "super"):gsub("Remote_Control_Start", "remote_start")) end
local function last(s) return said(tostring(s):match("([^.]+)$") or s) end
local function device(x, n)
  local id = tostring(x.haId)
  local k = key_of("h" .. id:gsub("[^%w]", ""):sub(-6)) .. "_"
  local about = {id = k:sub(1, -2), name = x.name or x.type or "Home Connect", model = x.vib}
  local url = base .. "api/homeappliances/" .. id .. "/"
  local away = x.connected == false
  known[id] = function(y) away = y.connected == false show(k .. "contact", not away, {name = "In contact", type = "binary_sensor", class = "connectivity", device = about}) end
  known[id](x)
  local settings
  local running = false
  local function keep(r, done) cloud(r, function(d, res)
    -- 404 and 409: nothing is running, or the appliance is off.
    if res.status == 404 or res.status == 409 then return done({}, {status = 200, none = true}) end
    done(d, res)
  end) end
  poll{who = "Home Connect", denied = "Home Connect refuses the login", first = 2 + n * 4, ask = keep, request = function() return {url = url .. "status", skip = away} end, use = function(d, res)
    if res.none then return end
    if type(pick(d, "data.status")) ~= "table" then return "not understood" end
    for _, s in ipairs(d.data.status) do
      local v, key, name = s.value, k .. short(s.key), LAST[s.key]
      if s.key == "BSH.Common.Status.OperationState" then running = tostring(v):find("%.Run$") or tostring(v):find("%.Pause$") or tostring(v):find("%.DelayedStart$") end
      if name and tostring(v):find("DoorState") then show(k .. key_of(name), not v:find("Closed$") and not v:find("Locked$"), {name = name, type = "binary_sensor", class = "door", device = about})
      elseif name and type(v) == "boolean" then show(key, v, {name = name, type = "binary_sensor", device = about})
      elseif name and type(v) == "number" then show(key, v, {name = name, unit = "°C", class = "temperature", device = about})
      elseif name then show(key, last(v), {name = name, type = "sensor", device = about}) end
    end
    if not running then show(k .. "program", "None", {name = "Program", type = "sensor", device = about}) show(k .. "left", 0, {name = "Time left", unit = "min", class = "duration", device = about}) end
  end}
  -- Home Connect allows a thousand questions a day, so the program is asked for only while something runs.
  poll{who = "Home Connect", denied = "Home Connect refuses the login", first = 4 + n * 4, ask = keep, keys = {[k .. "program"] = true, [k .. "left"] = true, [k .. "progress"] = true}, request = function() return {url = url .. "programs/active", skip = away or not running} end, use = function(d)
    local p = d.data
    if type(p) ~= "table" then return end
    show(k .. "program", type(p.name) == "string" and p.name or last(p.key), {name = "Program", type = "sensor", device = about})
    for _, o in ipairs(type(p.options) == "table" and p.options or {}) do
      if o.key == "BSH.Common.Option.RemainingProgramTime" and tonumber(o.value) then show(k .. "left", o.value // 60, {name = "Time left", unit = "min", class = "duration", device = about}) end
      if o.key == "BSH.Common.Option.ProgramProgress" and tonumber(o.value) then show(k .. "progress", o.value, {name = "Progress", unit = "%", device = about}) end
    end
  end}
  local keys = {}
  for key in pairs(LAST) do if key:find("Setting") then keys[k .. short(key)] = true end end
  settings = poll{who = "Home Connect", denied = "Home Connect refuses the login", first = 6 + n * 4, every = math.max(option("interval") * 3, 1800), ask = keep, keys = keys, request = function() return {url = url .. "settings", skip = away} end, use = function(d, res)
    if res.none then return end
    if type(pick(d, "data.settings")) ~= "table" then return "not understood" end
    for _, s in ipairs(d.data.settings) do
      local name, v, range = LAST[s.key], s.value, RANGE[s.key]
      if name then
        local more = {name = name, device = about}
        local function write(to) order({url = url .. "settings/" .. s.key, method = "PUT", json = {data = {key = s.key, value = to}}, headers = {["Content-Type"] = "application/vnd.bsh.sdk.v1+json"}}, name, settings, cloud) end
        if s.key == "BSH.Common.Setting.PowerState" then
          v = tostring(v):find("%.On$") ~= nil
          -- What "off" is called differs: fridges have none, coffee machines have standby.
          local off = (x.type == "Dishwasher" or x.type == "Hood") and "Off" or x.type == "CoffeeMaker" and "Standby" or nil
          if off then more.type, more.on_set = "switch", function(on) write("BSH.Common.EnumType.PowerState." .. (on and "On" or off)) end else more.type = "binary_sensor" end
        elseif type(v) == "boolean" then more.type, more.on_set = "switch", write
        elseif range then more.type, more.min, more.max, more.step, more.unit, more.class, more.on_set = "number", range[1], range[2], 1, range[3], range[4], function(t) write(t // 1) end end
        if HOT[x.type] and s.key ~= "BSH.Common.Setting.ChildLock" then more.type, more.on_set = type(v) == "boolean" and "binary_sensor" or "sensor", nil end
        show(k .. short(s.key), v, more)
      end
    end
  end}
end
poll{who = "Home Connect", denied = "Home Connect refuses the login", ask = cloud, url = base .. "api/homeappliances", every = 900, keys = {}, use = function(d)
  if type(pick(d, "data.homeappliances")) ~= "table" then return "not understood" end
  local n = 0
  for _, x in ipairs(d.data.homeappliances) do
    if known[x.haId] then known[x.haId](x) elseif x.haId then n = n + 1 device(x, n) end
  end
end}
