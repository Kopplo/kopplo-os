--@use web
local base = "https://" .. trim(kopplo.setting("address")):gsub(":%d+$", "") .. ":8443/v1/"
local token, secret, code = kopplo.kept("token"), nil, nil
local again
local function head() return {Authorization = "Bearer " .. token} end
local function url_safe(s) return (kopplo.base64(s):gsub("+", "-"):gsub("/", "_"):gsub("=", "")) end
local function yes(x) return x == true end

-- The hub wants to see a secret that only we know, and that its button is pressed.
local function pair()
  if not code then
    secret = url_safe(kopplo.random(48)) .. url_safe(kopplo.random(48))
    return {url = base .. "oauth/authorize?audience=homesmart.local&response_type=code&code_challenge=" .. url_safe(kopplo.hash("sha256", secret)) .. "&code_challenge_method=S256", own_certificate = true}
  end
  return {url = base .. "oauth/token", own_certificate = true, headers = {["Content-Type"] = "application/x-www-form-urlencoded"},
    body = "code=" .. code .. "&name=Kopplo-OS&grant_type=authorization_code&code_verifier=" .. secret}
end

local LIST = {
  {"currentTemperature", "_temperature", "Temperature", "°C", "temperature"}, {"currentRH", "_humidity", "Humidity", "%", "humidity"},
  {"currentPM25", "_pm25", "PM2.5", "µg/m³", "pm25"}, {"currentCO2", "_co2", "CO2", "ppm", "carbon_dioxide"}, {"vocIndex", "_voc", "VOC index"},
  {"illuminance", "_illuminance", "Light", "lx", "illuminance"},
  {"isDetected", "_motion", "Motion", nil, "motion", yes, type = "binary_sensor"}, {"isOpen", "_open", "Open", nil, "door", yes, type = "binary_sensor"}, {"waterLeakDetected", "_leak", "Leak", nil, "moisture", yes, type = "binary_sensor"},
  {"currentActivePower", "_power", "Power", "W", "power"}, {"totalEnergyConsumed", "_energy", "Energy", "kWh", "energy"}, {"currentVoltage", "_voltage", "Voltage", "V", "voltage"},
  {"filterAlarmStatus", "_filter", "Change the filter", nil, "problem", yes, type = "binary_sensor"}, {"batteryPercentage", "_battery", "Battery", "%", "battery"},
}
local FAN = {off = "Off", low = "Low", medium = "Medium", high = "High", auto = "Automatic"}
local function set(id, name, make) return function(v)
  order({url = base .. "devices/" .. id, method = "PATCH", headers = head(), own_certificate = true, json = {{attributes = make(v)}}}, name, again)
end end
local function one(x)
  local a = x.attributes
  if type(x.id) ~= "string" or type(a) ~= "table" or x.deviceType == "gateway" then return end
  local id, away = key_of("d" .. x.id:gsub("%-", ""):sub(1, 8) .. (x.id:match("_%d+$") or "")), x.isReachable == false
  local device = {id = id, name = a.customName ~= "" and a.customName or a.model or x.deviceType, model = a.model, room = type(x.room) == "table" and x.room.name or nil}
  local function put(k, v, about) about.device = device show(id .. k, not away and v or nil, about) end
  if type(a.isOn) == "boolean" then
    show(id, a.isOn and not away, {name = x.deviceType == "light" and "Light" or "On", type = "switch", device = device, on_set = set(x.id, "On", function(v) return {isOn = v} end)})
  end
  put("_level", tonumber(a.lightLevel), {name = "Brightness", unit = "%", type = "number", min = 1, max = 100, step = 1, on_set = set(x.id, "Brightness", function(v) return {lightLevel = math.floor(v)} end)})
  local warm, cold = tonumber(a.colorTemperatureMax), tonumber(a.colorTemperatureMin)       -- the hub has them the wrong way round
  if warm and cold and warm ~= cold then
    put("_colour", tonumber(a.colorTemperature), {name = "Colour temperature", unit = "K", type = "number", min = math.min(warm, cold), max = math.max(warm, cold), step = 50, on_set = set(x.id, "Colour temperature", function(v) return {colorTemperature = math.floor(v)} end)})
  end
  put("_closed", tonumber(a.blindsCurrentLevel), {name = "Closed", unit = "%", type = "number", min = 0, max = 100, step = 1, on_set = set(x.id, "Closed", function(v) return {blindsTargetLevel = math.floor(v)} end)})
  put("_fan", FAN[a.fanMode], {name = "Fan", type = "select", options = {"Off", "Low", "Medium", "High", "Automatic"}, on_set = set(x.id, "Fan", function(v) for k, t in pairs(FAN) do if t == v then return {fanMode = k} end end end)})
  local kept = {}
  for _, v in ipairs(LIST) do if v[1] ~= "batteryPercentage" or not away then kept[#kept + 1] = v end end
  show_all(away and {} or a, kept, id, device)
end
again = poll{who = "The hub", denied = "Press the button under the DIRIGERA hub", refused = function() if token then token = nil kopplo.keep("token", nil) end end, request = function()
  if not token then return pair() end
  return {url = base .. "devices", headers = head(), own_certificate = true, max_body = 262144}
end, use = function(d)
  if not token then
    if type(d.code) == "string" and not code then
      code = d.code:gsub("[^%w%-_.]", "")
      -- The button has to be pressed before we ask for the token; it is asked for a minute, then with a new code.
      for seconds = 5, 55, 5 do kopplo.after(seconds, function() if code then again() end end) end
      kopplo.after(60, function() code = nil end)
      return "press the button under it"
    end
    if type(d.access_token) ~= "string" then return "not understood" end
    token, code, secret = d.access_token, nil, nil
    kopplo.keep("token", token)
    kopplo.after(1, again)
    return
  end
  if not d[1] then return "not understood" end
  for _, x in ipairs(d) do if type(x) == "table" then one(x) end end
end}
