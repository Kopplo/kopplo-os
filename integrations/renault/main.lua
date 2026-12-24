--@use web
-- The keys of the apps, the same for everybody, as Home Assistant's integration has them.
local GIGYA, GIGYA_KEY = "https://accounts.eu1.gigya.com/", "3_VgdkgtIRH3AdHvJm-cjV2ug2EFE0lxt0IJzMC4MFqZjFpn_GYFXVdNZ19L7wZX0N"
local KAMEREON, KAMEREON_KEY = "https://api-wired-prod-1-euw1.wrd-aws.com/commerce/v1/", "YjkKtHmGfaceeuExUDKGxrLZGGvtVS0J"
local country = "country=" .. trim(kopplo.setting("country")):upper()
local login, person, jwt, ends, account, locked = nil, nil, nil, 0, nil, 0
local function enc(s) return (tostring(s):gsub("[^%w%-_.~]", function(c) return string.format("%%%02X", c:byte()) end)) end
local function gigya(what, fields, use, done)
  local body = "ApiKey=" .. GIGYA_KEY
  for k, v in pairs(fields) do body = body .. "&" .. k .. "=" .. enc(v) end
  request({url = GIGYA .. what, body = body, headers = {["Content-Type"] = "application/x-www-form-urlencoded"}}, function(d, res)
    if d and tonumber(d.errorCode) == 0 and use(d) then return done() end
    local code = d and tonumber(d.errorCode)
    if code and code ~= 0 then
      login, person, jwt = nil, nil, nil
      if code == 403042 or code == 401042 then locked = kopplo.now() + 1800 return done{status = 401} end     -- wrong password: not again at once
      return done{status = 0, error = code == 403101 and "the account asks for a second step at login" or tostring(d.errorMessage or code)}
    end
    done{status = res.status == 200 and 0 or res.status, error = res.error or "not understood"}
  end)
end
local function ready(done)
  if kopplo.now() < locked then return done{status = 401} end
  if not login then
    return gigya("accounts.login", {loginID = trim(kopplo.setting("user")), password = kopplo.setting("password")}, function(d) login = pick(d, "sessionInfo.cookieValue") return login end, function(e) if e then return done(e) end ready(done) end)
  elseif not person then
    return gigya("accounts.getAccountInfo", {login_token = login}, function(d) person = pick(d, "data.personId") return person end, function(e) if e then return done(e) end ready(done) end)
  elseif not jwt or kopplo.now() > ends then
    return gigya("accounts.getJWT", {login_token = login, fields = "data.personId,data.gigyaDataCenter", expiration = 900}, function(d) jwt, ends = d.id_token, kopplo.now() + 840 return jwt end, function(e) if e then return done(e) end ready(done) end)
  end
  done()
end
local function ask(r, done)
  ready(function(e)
    if e then return done(nil, e) end
    local copy = {}
    for k, v in pairs(r) do copy[k] = v end
    copy.url = KAMEREON .. r.url .. "?" .. country
    copy.headers = {apikey = KAMEREON_KEY, ["x-gigya-id_token"] = jwt, ["Content-Type"] = "application/vnd.api+json"}
    request(copy, function(d, res) if res.status == 401 then jwt = nil end done(d, res) end)
  end)
end
local PLUG = {[0] = "Not plugged in", [1] = "Plugged in", [3] = "Plugged in, waiting", [-1] = "Error"}
local CHARGE = {["0.0"] = "Not charging", ["0.1"] = "Waiting for the planned time", ["0.2"] = "Charged", ["0.3"] = "Waiting for current", ["0.4"] = "Flap open", ["1.0"] = "Charging", ["-1.0"] = "Error", ["-1.1"] = "Not available"}
local known = {}
local function car(v, n)
  local k = key_of("r" .. v.vin:sub(-6)) .. "_"
  local about = {id = k:sub(1, -2), name = pick(v, "vehicleDetails.model.label") or "Renault", model = pick(v, "vehicleDetails.model.label")}
  local base = "accounts/" .. account .. "/kamereon/kca/car-adapter/"
  local function part(i, path, list, extra)
    local keys, lacks = {}, false
    for _, x in ipairs(list) do keys[k .. x[2]] = true end
    return poll{who = "Renault", keys = keys, first = n * 4 + i, request = function() return {url = base .. path, skip = lacks} end,
      ask = function(r, done)
        ask(r, function(d, res)
          if res.status == 403 or res.status == 404 or res.status == 501 then lacks = true return done({}, {status = 200}) end      -- this model has no such values
          done(d, res)
        end)
      end, use = function(d)
        local a = pick(d, "data.attributes")
        if lacks then return end
        if type(a) ~= "table" then return "not understood" end
        show_all(a, list, k, about)
        if extra then extra(a) end
      end}
  end
  local at = "/cars/" .. v.vin .. "/"
  local battery
  battery = part(0, "v2" .. at .. "battery-status", {{"batteryLevel", "battery", "Battery", "%", "battery"}, {"batteryAutonomy", "range", "Range", "km", "distance"}, {"batteryAvailableEnergy", "energy", "Energy in the battery", "kWh", "energy_storage"}, {"batteryTemperature", "battery_temperature", "Temperature of the battery", "°C", "temperature"},
    {"plugStatus", "plug", "Plug", nil, nil, function(x) return PLUG[x] or "Unknown" end}, {"chargingStatus", "charging", "Charging", nil, nil, function(x) return CHARGE[string.format("%.1f", x)] or "Unknown" end}, {"chargingRemainingTime", "left", "Time until full", "min", "duration"}}, function()
    show(k .. "start", true, {name = "Start charging", type = "button", device = about, on_set = function() order({url = base .. "v1" .. at .. "actions/charging-start", json = {data = {type = "ChargingStart", attributes = {action = "start"}}}}, "Start charging", battery, ask) end})
    show(k .. "preheat", true, {name = "Preheat", type = "button", device = about, on_set = function() order({url = base .. "v1" .. at .. "actions/hvac-start", json = {data = {type = "HvacStart", attributes = {action = "start", targetTemperature = kopplo.setting("temperature")}}}}, "Preheat", nil, ask) end})
  end)
  part(1, "v1" .. at .. "cockpit", {{"totalMileage", "odometer", "Driven in total", "km", "distance", function(x) return x // 1 end}, {"fuelAutonomy", "fuel_range", "Range on fuel", "km", "distance"}, {"fuelQuantity", "fuel", "Fuel", "L", "volume_storage"}})
  part(2, "v1" .. at .. "hvac-status", {{"externalTemperature", "outside", "Temperature outside", "°C", "temperature"}})
end
poll{who = "Renault", every = 3600, keys = {}, ask = function(r, done)
  ready(function(e)
    if e then return done(nil, e) end
    if account then r.url = "accounts/" .. account .. "/vehicles" return ask(r, done) end
    ask({url = "persons/" .. person}, function(d, res)
      for _, a in ipairs(d and type(d.accounts) == "table" and d.accounts or {}) do
        if (a.accountType == "MYRENAULT" or a.accountType == "MYDACIA") and a.accountStatus == "ACTIVE" then account = a.accountId end
      end
      if not account then return done(nil, d and {status = 0, error = "no car in the account"} or res) end
      r.url = "accounts/" .. account .. "/vehicles"
      ask(r, done)
    end)
  end)
end, request = function() return {url = ""} end, use = function(d)
  if type(d.vehicleLinks) ~= "table" then return "not understood" end
  local n = 0
  for _, v in ipairs(d.vehicleLinks) do if v.vin and not known[v.vin] then known[v.vin], n = true, n + 1 car(v, n) end end
end}
