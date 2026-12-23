local INTERVAL = 600                                      -- the devices send every fifth minute or more seldom
local token, expires, account, names, known, fails = nil, 0, nil, nil, {}, 0
local SENSOR = {
  radonShortTermAvg = {"radon", "radon", "Bq/m³", "radon"}, co2 = {"co2", "carbon dioxide", "ppm", "carbon_dioxide"}, temp = {"temperature", "temperature", "°C", "temperature"},
  humidity = {"humidity", "humidity", "%", "humidity"}, pressure = {"pressure", "air pressure", "hPa", "atmospheric_pressure"}, voc = {"voc", "chemicals (VOC)", "ppb", "volatile_organic_compounds_parts"},
  pm1 = {"pm1", "particles PM1", "µg/m³", "pm1"}, pm25 = {"pm25", "particles PM2.5", "µg/m³", "pm25"}, sla = {"sound", "sound level", "dB", "sound_pressure"},
  lux = {"light", "light", "lx", "illuminance"}, mold = {"mold", "mould risk"}}
local function escape(s) return (s:gsub("[^%w%-_%.~]", function(c) return string.format("%%%02X", c:byte()) end)) end

local step
local function failed(text, value)
  fails = fails + 1
  kopplo.status(text, value)
  if fails == 3 then for key in pairs(known) do kopplo.update(key, nil) end end
  kopplo.after(math.min(3600, 60 * 2 ^ fails), step)
end
local function put(device, part, name, unit, class, value)
  if type(value) ~= "number" then return end
  local key = "a" .. device .. "_" .. part
  if not known[key] then
    known[key] = true
    kopplo.entity{key = key, name = name, device = {id = "a" .. device, name = names[device] or "Airthings"}, unit = unit, class = class}
  end
  kopplo.update(key, value)
end
local function get(path, done)
  kopplo.http({url = "https://consumer-api.airthings.com/v1/" .. path, timeout = 20, max_body = 60000, headers = {Authorization = "Bearer " .. token}}, function(res)
    local d = res.status == 200 and kopplo.json_decode(res.body)
    if type(d) == "table" and next(d) then return done(d) end
    if res.status == 401 then token = nil end
    failed(res.status == 429 and "Airthings asks us to wait" or "No contact with Airthings: %s", res.error or res.status)
  end)
end

step = function()
  if not token or kopplo.now() > expires then
    local body = "grant_type=client_credentials&client_id=" .. escape(kopplo.setting("client")) .. "&client_secret=" .. escape(kopplo.setting("secret"))
    return kopplo.http({url = "https://accounts-api.airthings.com/v1/token", method = "POST", timeout = 20, max_body = 8192, body = body, headers = {["Content-Type"] = "application/x-www-form-urlencoded"}}, function(res)
      local d = res.status == 200 and kopplo.json_decode(res.body)
      if type(d) ~= "table" or not d.access_token then
        if res.status >= 400 and res.status < 404 then return failed("Airthings does not accept the client ID or the secret") end
        return failed("No contact with Airthings: %s", res.error or res.status)
      end
      token, expires = d.access_token, kopplo.now() + (tonumber(d.expires_in) or 3600) - 60
      step()
    end)
  end
  if not account then
    return get("accounts", function(d)
      account = type(d.accounts) == "table" and d.accounts[1] and d.accounts[1].id
      if not account then return failed("There is no account behind this client ID") end
      step()
    end)
  end
  if not names then
    return get("accounts/" .. account .. "/devices", function(d)
      names = {}
      for _, x in ipairs(d.devices or {}) do names[tostring(x.serialNumber)] = x.name end
      step()
    end)
  end
  get("accounts/" .. account .. "/sensors?unit=metric&pageNumber=1", function(d)
    fails = 0
    kopplo.status()
    for _, r in ipairs(d.results or {}) do
      local device = tostring(r.serialNumber)
      for _, x in ipairs(r.sensors or {}) do
        local s = SENSOR[x.sensorType]
        if s then put(device, s[1], s[2], s[3], s[4], x.value) end
      end
      put(device, "battery", "battery", "%", "battery", r.batteryPercentage)
    end
    kopplo.after(INTERVAL, step)
  end)
end
kopplo.after(1, step)
