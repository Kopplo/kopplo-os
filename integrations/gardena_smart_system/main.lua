--@use oauth
local id = trim(kopplo.setting("id"))
local cloud = oauth{who = "Gardena", url = "https://api.authentication.husqvarnagroup.dev/v1/oauth2/token", id = id, secret = trim(kopplo.setting("secret")), send = {["X-Api-Key"] = id, ["Authorization-Provider"] = "husqvarna"}}
local base = "https://api.smart.gardena.dev/v2/"
local JSON = {["Content-Type"] = "application/vnd.api+json"}
local places, again = nil, nil
local function tell(service, kind, name, body) order({url = base .. "command/" .. service, method = "PUT", headers = JSON, json = {data = {id = "kopplo-" .. math.random(1000000), type = kind, attributes = body}}}, name, again, cloud) end
local WORDS = {CLOSED = "Closed", MANUAL_WATERING = "Watering by hand", SCHEDULED_WATERING = "Watering by schedule", OFF = "Off", FOREVER_ON = "On", TIME_LIMITED_ON = "On for a time", SCHEDULED_ON = "On by schedule",
  PAUSED = "Paused", OK_CUTTING = "Mowing", OK_CUTTING_TIMER_OVERRIDDEN = "Mowing", OK_SEARCHING = "Looking for the station", OK_LEAVING = "Leaving the station", OK_CHARGING = "Charging", PARKED_TIMER = "Parked by schedule", PARKED_PARK_SELECTED = "Parked", PARKED_AUTOTIMER = "Parked, the grass is short", STOPPED_IN_GARDEN = "Stopped in the garden", NONE = "None"}
local function word(v) return WORDS[v] or v end
local names = {}
local function use(d)
  if type(d.included) ~= "table" then return "not understood" end
  for _, x in ipairs(d.included) do if x.type == "COMMON" then names[x.id] = x.attributes or {} end end
  for _, x in ipairs(d.included) do
    local a, home = x.attributes or {}, pick(x, "relationships.device.data.id") or (x.id or ""):match("^[^:]+")
    local common = names[home] or {}
    local about = {id = key_of(home:sub(1, 8)), name = pick(common, "name.value") or "Gardena", model = pick(common, "modelType.value")}
    local k = about.id .. "_" .. ((x.id or ""):match(":(%d+)$") or "") .. "_"
    if x.type == "COMMON" then
      show_all(a, {{"batteryLevel.value", "battery", "Battery", "%", "battery"}, {"rfLinkLevel.value", "signal", "Signal", "%"}}, k, about)
      show(k .. "contact", pick(a, "rfLinkState.value") == "ONLINE", {name = "In contact", type = "binary_sensor", class = "connectivity", device = about})
    elseif x.type == "VALVE" then
      local name = pick(a, "name.value") or "Valve"
      show(k .. "valve", pick(a, "activity.value") ~= "CLOSED", {name = name, type = "switch", device = about, on_set = function(v)
        tell(x.id, "VALVE_CONTROL", name, v and {command = "START_SECONDS_TO_OVERRIDE", seconds = math.floor(kopplo.setting("minutes")) * 60} or {command = "STOP_UNTIL_NEXT_TASK"})
      end})
      show_all(a, {{"activity.value", "valve_state", name .. ", what it does", nil, nil, word}}, k, about)
    elseif x.type == "POWER_SOCKET" then
      show(k .. "plug", pick(a, "activity.value") ~= "OFF", {name = "On", type = "switch", device = about, on_set = function(v) tell(x.id, "POWER_SOCKET_CONTROL", "On", {command = v and "START_OVERRIDE" or "STOP_UNTIL_NEXT_TASK"}) end})
    elseif x.type == "SENSOR" then
      show_all(a, {{"soilHumidity.value", "soil", "Soil moisture", "%", "moisture"}, {"soilTemperature.value", "soil_temperature", "Soil temperature", "°C", "temperature"}, {"ambientTemperature.value", "temperature", "Temperature", "°C", "temperature"}, {"lightIntensity.value", "light", "Light", "lx", "illuminance"}}, k, about)
    elseif x.type == "MOWER" then
      show_all(a, {{"activity.value", "mower", "What it does", nil, nil, word}, {"operatingHours.value", "hours", "Hours in total", "h", "duration"}, {"lastErrorCode.value", "error", "Last fault"}}, k, about)
      for _, b in ipairs{{"start", "Follow the schedule", {command = "START_DONT_OVERRIDE"}}, {"mow", "Mow for three hours", {command = "START_SECONDS_TO_OVERRIDE", seconds = 10800}}, {"park", "Park until the next time", {command = "PARK_UNTIL_NEXT_TASK"}}, {"stay", "Park until told otherwise", {command = "PARK_UNTIL_FURTHER_NOTICE"}}} do
        show(k .. b[1], true, {name = b[2], type = "button", device = about, on_set = function() tell(x.id, "MOWER_CONTROL", b[2], b[3]) end})
      end
    end
  end
end
again = poll{who = "Gardena", ask = function(r, done)
  if places then return cloud(r, done) end
  cloud({url = base .. "locations", headers = JSON}, function(d, res)
    local first = d and pick(d, "data.1.id")
    if not first then return done(nil, d and {status = 0, error = "no garden in the account"} or res) end
    places = first
    r.url = base .. "locations/" .. first
    cloud(r, done)
  end)
end, request = function() return {url = base .. "locations/" .. (places or ""), headers = JSON, max_body = 200000} end, use = use}
