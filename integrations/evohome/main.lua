--@use session
--@use words
local site = "https://tccna.resideo.com/"
local base = site .. "WebAPI/emea/api/v1/"
local function enc(s) return (s:gsub("[^%w%-_.~]", function(c) return string.format("%%%02X", c:byte()) end)) end
-- The id is that of the maker's own app, as in every program that asks this service.
local cloud = session{sign_in = function()
  return {url = site .. "Auth/OAuth/Token", headers = {Authorization = "Basic " .. kopplo.base64("4a231089-d2b6-41bd-a5eb-16a0a422b999:1a15cdb8-42de-407b-add0-059f92c530cb"), ["Content-Type"] = "application/x-www-form-urlencoded", ["Cache-Control"] = "no-cache, no-store"},
    body = "grant_type=password&scope=EMEA-V1-Basic%20EMEA-V1-Anonymous&Username=" .. enc(trim(kopplo.setting("user"))) .. "&Password=" .. enc(kopplo.setting("password"))}
end, use = function(d) return d.access_token, tonumber(d.expires_in) end}
local denied, user, place, limits, modes, again = "Honeywell refuses the login", nil, nil, {}, {}, nil
local MODE = {Auto = "By the schedule", AutoWithEco = "Saving", Away = "Away", DayOff = "Day off", HeatingOff = "Heating off", Custom = "Own schedule", Off = "Off", Heat = "Heat"}
local function put(url, json, name) order({url = base .. url, method = "PUT", json = json}, name, again, cloud) end
again = poll{who = "Honeywell", denied = denied, ask = cloud, max_body = 262144, request = function()
  if not user then return {url = base .. "userAccount"} end
  if not place then return {url = base .. "location/installationInfo?userId=" .. user .. "&includeTemperatureControlSystems=True", max_body = 262144} end
  return {url = base .. "location/" .. place .. "/status?includeTemperatureControlSystems=True", max_body = 131072}
end, use = function(d)
  if not user then
    user = d.userId and tostring(d.userId)
    if not user then return "not understood" end
    return kopplo.after(1, again)
  end
  if not place then
    for _, l in ipairs(d) do
      for _, g in ipairs(type(l.gateways) == "table" and l.gateways or {}) do
        for _, s in ipairs(type(g.temperatureControlSystems) == "table" and g.temperatureControlSystems or {}) do
          place = place or tostring(pick(l, "locationInfo.locationId"))
          modes[s.systemId] = {}
          for _, m in ipairs(type(s.allowedSystemModes) == "table" and s.allowedSystemModes or {}) do if MODE[m.systemMode] then table.insert(modes[s.systemId], MODE[m.systemMode]) end end
          for _, z in ipairs(type(s.zones) == "table" and s.zones or {}) do limits[z.zoneId] = {pick(z, "setpointCapabilities.minHeatSetpoint") or 5, pick(z, "setpointCapabilities.maxHeatSetpoint") or 35, pick(z, "setpointCapabilities.valueResolution") or 0.5} end
        end
      end
    end
    if not place then return "no heating system in the account" end
    return kopplo.after(1, again)
  end
  if type(d.gateways) ~= "table" then return "not understood" end
  for _, g in ipairs(d.gateways) do
    for _, s in ipairs(type(g.temperatureControlSystems) == "table" and g.temperatureControlSystems or {}) do
      local many = "y" .. tostring(s.systemId):sub(-6) .. "_"
      if modes[s.systemId] and #modes[s.systemId] > 0 then
        show(many .. "mode", MODE[pick(s, "systemModeStatus.mode")] or "Unknown", {name = "The system runs", type = "select", options = modes[s.systemId], on_set = function(v)
          for m, name in pairs(MODE) do if name == v then put("temperatureControlSystem/" .. s.systemId .. "/mode", {systemMode = m, permanent = true}, "The system runs") end end
        end})
      end
      for _, z in ipairs(type(s.zones) == "table" and s.zones or {}) do
        local k, name, l = "z" .. tostring(z.zoneId):sub(-7) .. "_", z.name or "Zone", limits[z.zoneId] or {5, 35, 0.5}
        local about = {id = k:sub(1, -2), name = name}
        local there = pick(z, "temperatureStatus.isAvailable") == true
        show(k .. "contact", there, {name = "In contact", type = "binary_sensor", class = "connectivity", device = about})
        if there then show(k .. "temperature", pick(z, "temperatureStatus.temperature"), {name = "Temperature", unit = "°C", class = "temperature", device = about}) end
        local how, set = pick(z, "setpointStatus.setpointMode"), pick(z, "setpointStatus.targetHeatTemperature")
        show(k .. "set", set, {name = "Set temperature", unit = "°C", class = "temperature", type = "number", min = l[1], max = l[2], step = l[3], device = about, on_set = function(v) put("temperatureZone/" .. z.zoneId .. "/heatSetpoint", {setpointMode = "PermanentOverride", heatSetpointValue = v}, name) end})
        show(k .. "schedule", how == "FollowSchedule", {name = "Follows the schedule", type = "switch", device = about, on_set = function(v) put("temperatureZone/" .. z.zoneId .. "/heatSetpoint", v and {setpointMode = "FollowSchedule"} or {setpointMode = "PermanentOverride", heatSetpointValue = set}, name) end})
      end
      local w = s.dhw
      if type(w) == "table" and w.dhwId then
        if pick(w, "temperatureStatus.isAvailable") then show(many .. "water", pick(w, "temperatureStatus.temperature"), {name = "Hot water", unit = "°C", class = "temperature"}) end
        show(many .. "water_mode", pick(w, "stateStatus.mode") == "FollowSchedule" and "By the schedule" or pick(w, "stateStatus.state") == "On" and "On" or "Off", {name = "Hot water runs", type = "select", options = {"By the schedule", "On", "Off"}, on_set = function(v)
          put("domesticHotWater/" .. w.dhwId .. "/state", v == "By the schedule" and {mode = "FollowSchedule"} or {mode = "PermanentOverride", state = v}, "Hot water")
        end})
      end
    end
  end
end}
