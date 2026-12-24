--@use web
--@use words
local country = trim(kopplo.setting("country")):upper()
local region = "eic"
if ("AU BD CN HK ID IN JP KH KR LA LK MM MY NP NZ PH SG TH TW VN"):find(country, 1, true) then region = "kic"
elseif ("AG AR AW BB BO BR BS BZ CA CL CO CR CU DM DO EC GD GT GY HN HT JM KN LC MX NI PA PE PR PY SR SV TT US UY VC VE"):find(country, 1, true) then region = "aic" end
local base = "https://api-" .. region .. ".lgthinq.com/devices"
-- LG wants a name of its own for each hub, made from the token, and a new number for every question.
local client, count = "kopplo-" .. kopplo.hash("sha256", kopplo.setting("token"), nil, "hex"):sub(1, 24), 0
local function ask(r, done)
  count = count + 1
  local headers = {Authorization = "Bearer " .. trim(kopplo.setting("token")), ["x-country"] = country, ["x-client-id"] = client, ["x-api-key"] = "v6GFvkweNo7DK7yD3ylIZ9w52aKBU0eJ7wLXkSR3", ["x-service-phase"] = "OP",
    ["x-message-id"] = kopplo.base64(string.format("%010d%06d", kopplo.now() % 10000000000 // 1, count % 1000000)):gsub("[=+/]", ""):sub(1, 22)}
  for k, v in pairs(r.headers or {}) do headers[k] = v end
  request({url = r.url, json = r.json, headers = headers, max_body = 65536}, function(d, res)
    local code = d == nil and (kopplo.json_decode(res.body or "")) or nil
    code = type(code) == "table" and tostring(pick(code, "error.code")) or ""
    -- 1222: the appliance is not in contact with LG.
    if code == "1222" then return done({response = {}}, {status = 200, away = true}) end
    done(d, res)
  end)
end
local NAME = {currentJobMode = "Mode", currentState = "State", windStrength = "Fan", windStrengthLevel = "Fan", remainHour = false, remainMinute = false, totalHour = false, totalMinute = false, airConOperationMode = "On", airPurifierOperationMode = "On", dehumidifierOperationMode = "On", humidifierOperationMode = "On",
  currentTemperature = "Temperature", targetTemperature = "Set temperature", currentHumidity = "Humidity", targetHumidity = "Set humidity", remoteControlEnabled = "Remote control allowed", PM1 = "PM1", PM2 = "PM2.5", PM10 = "PM10", unit = false, locationName = false, cycleCount = "Number of washes", oder = "Smell", odor = "Smell", doorState = "Door"}
local UNIT = {currentTemperature = {"°C", "temperature"}, targetTemperature = {"°C", "temperature"}, currentHumidity = {"%", "humidity"}, targetHumidity = {"%", "humidity"}, humidity = {"%", "humidity"}, PM1 = {"µg/m³", "pm1"}, PM2 = {"µg/m³", "pm25"}, PM10 = {"µg/m³", "pm10"}}
-- Ovens and hobs are read, never written.
local function never(kind) return kind:find("OVEN") or kind:find("COOKTOP") end
local devices = {}
local function device(x, n)
  local id, info = tostring(x.deviceId), x.deviceInfo or {}
  local kind = tostring(info.deviceType or "")
  local k = key_of("l" .. id:gsub("%-", ""):sub(-6)) .. "_"
  local about = {id = k:sub(1, -2), name = info.alias or "LG", model = info.modelName}
  local profile, again
  local function send(body, place, name)
    if place then body.location = {locationName = place} end
    order({url = base .. "/" .. id .. "/control", json = body, headers = {["x-conditional-control"] = "true"}}, name, again, ask)
  end
  -- One part of the appliance: its values, with the profile telling which there are and what may be written.
  local function part(p, s, place)
    local e = place and place ~= "MAIN" and key_of(place) .. "_" or ""
    local tail = e ~= "" and ", " .. said(place):lower() or ""
    for section, fields in pairs(p) do
      if type(fields) == "table" and section ~= "temperatureInUnits" and section ~= "timer" and section ~= "sleepTimer" then
        local list = #fields > 0 and fields or {fields}
        for i, one in ipairs(list) do
          local where = one.locationName
          local values = s[section]
          if #fields > 0 then
            values = nil
            for _, v in ipairs(type(s[section]) == "table" and s[section] or {}) do if v.locationName == where then values = v end end
          end
          for field, about_it in pairs(one) do
            if type(about_it) == "table" and type(about_it.mode) == "table" and NAME[field] ~= false then
              local name, unit = NAME[field] or said(field), UNIT[field] or {}
              local key = k .. e .. (where and key_of(where) .. "_" or "") .. key_of(NAME[field] or said(field))
              local v = type(values) == "table" and values[field]
              if v == false and about_it.type ~= "boolean" then v = nil end
              local may, w = false, type(about_it.value) == "table" and about_it.value.w or nil
              for _, m in ipairs(about_it.mode) do may = may or m == "w" end
              if never(kind) or v == nil then may = false end
              local more = {name = name .. tail .. (where and ", " .. said(where):lower() or ""), unit = unit[1], class = unit[2], device = about}
              local function write(x)
                local body = {[section] = {[field] = x}}
                if where then body[section].locationName = where end
                if section == "temperature" then body[section].unit = "C" end
                send(body, place, more.name)
              end
              if v == "POWER_ON" or v == "POWER_OFF" then
                if may then more.type, more.on_set = "switch", function(on) write(on and "POWER_ON" or "POWER_OFF") end elseif field ~= "currentState" then more.type = "binary_sensor" end
                if field == "currentState" then v = said(v) else v = v == "POWER_ON" end
              elseif type(v) == "boolean" then
                more.type = may and "switch" or "binary_sensor"
                if may then more.on_set = write end
              elseif type(v) == "number" then
                if may and type(w) == "table" and tonumber(w.min) and tonumber(w.max) then more.type, more.min, more.max, more.step, more.on_set = "number", w.min, w.max, w.step or 1, function(x) write(x == x // 1 and x // 1 or x) end end
              elseif type(v) == "string" then
                more.unit, more.class = nil, nil
                if may and type(w) == "table" and #w > 1 then
                  local options, back = choice(w)
                  more.type, more.options, more.on_set = "select", options, function(x) write(back[x]) end
                end
                v = said(v)
              else v = nil end
              show(key:sub(1, 32), v, more)
            end
          end
        end
      end
    end
    local t = s.timer
    if type(t) == "table" and tonumber(t.remainMinute) then show(k .. e .. "left", (tonumber(t.remainHour) or 0) * 60 + t.remainMinute, {name = "Time left" .. tail, unit = "min", class = "duration", device = about}) end
  end
  again = poll{who = "LG", denied = "LG refuses the token", first = 2 + n * 3, ask = ask, request = function() return {url = base .. "/" .. id .. (profile and "/state" or "/profile")} end, use = function(d, res)
    local r = d.response
    if type(r) ~= "table" then return "not understood" end
    if not profile then
      if res.away or type(r.property) ~= "table" then return res.away and "the appliance is away" or "not understood" end
      profile = #r.property > 0 and r.property or {r.property}
      kopplo.after(1, again)
      return
    end
    show(k .. "contact", not res.away, {name = "In contact", type = "binary_sensor", class = "connectivity", device = about})
    local states = #r > 0 and r or {r}
    for i, p in ipairs(profile) do
      local place = pick(p, "location.locationName")
      local s = states[i] or {}
      for _, one in ipairs(states) do local here = pick(one, "location.locationName") if here and type(place) == "string" and here == place then s = one end end
      if type(s) == "table" then part(p, s, pick(s, "location.locationName")) end
    end
  end}
end
poll{who = "LG", denied = "LG refuses the token", ask = ask, url = base, every = 3600, keys = {}, use = function(d)
  if type(d.response) ~= "table" then return "not understood" end
  local n = 0
  for _, x in ipairs(d.response) do if x.deviceId and not devices[x.deviceId] then devices[x.deviceId], n = true, n + 1 device(x, n) end end
end}
