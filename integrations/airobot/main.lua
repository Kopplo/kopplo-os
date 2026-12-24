--@use web
local host = "http://" .. trim(kopplo.setting("address"))
host = host .. "/api/thermostat"
local headers = {Authorization = "Basic " .. kopplo.base64(trim(kopplo.setting("user")) .. ":" .. trim(kopplo.setting("password")))}
local denied, set = "The thermostat refuses the password", nil
local NOT = {[32767] = true, [65535] = true}
local function tenth(x) return not NOT[x] and x / 10 or nil end
local function whole(x) return not NOT[x] and x or nil end
poll{who = "The thermostat", denied = denied, url = host .. "/getStatuses", headers = headers, use = function(d)
  if not tonumber(d.TEMP_AIR) then return "not understood" end
  show("temperature", tenth(d.TEMP_AIR), {name = "Air temperature", unit = "°C", class = "temperature"})
  if d.HUM_AIR and tenth(d.HUM_AIR) then show("humidity", tenth(d.HUM_AIR), {name = "Humidity", unit = "%", class = "humidity"}) end
  if d.TEMP_FLOOR and tenth(d.TEMP_FLOOR) then show("floor", tenth(d.TEMP_FLOOR), {name = "Floor temperature", unit = "°C", class = "temperature"}) end
  if d.CO2 and whole(d.CO2) then show("co2", d.CO2, {name = "Carbon dioxide", unit = "ppm", class = "carbon_dioxide"}) end
  local f = pick(d, "STATUS_FLAGS.1") or {}
  show("heating", f.HEATING_ON == 1, {name = "Heating", type = "binary_sensor", class = "heat"})
  show("window", f.WINDOW_OPEN_DETECTED == 1, {name = "Open window", type = "binary_sensor", class = "window"})
  show("heated", tonumber(d.HEATING_UPTIME) and d.HEATING_UPTIME // 3600, {name = "Hours of heating", unit = "h", class = "duration"})
  show("error", tonumber(d.ERRORS), {name = "Error code"})
end}
set = poll{who = "The thermostat", denied = denied, url = host .. "/getSettings", headers = headers, first = 4, keys = {set = true, set_away = true, mode = true, boost = true, child_lock = true, slack = true}, use = function(d)
  if not tonumber(d.SETPOINT_TEMP) then return "not understood" end
  local function send(json, name) order({url = host .. "/setSettings", headers = headers, json = json}, name, set) end
  show("set", d.SETPOINT_TEMP / 10, {name = "Set temperature at home", unit = "°C", class = "temperature", type = "number", min = 5, max = 35, step = 0.1, on_set = function(v) send({SETPOINT_TEMP = math.floor(v * 10 + 0.5)}, "Set temperature at home") end})
  show("set_away", d.SETPOINT_TEMP_AWAY and d.SETPOINT_TEMP_AWAY / 10, {name = "Set temperature when away", unit = "°C", class = "temperature", type = "number", min = 5, max = 35, step = 0.1, on_set = function(v) send({SETPOINT_TEMP_AWAY = math.floor(v * 10 + 0.5)}, "Set temperature when away") end})
  show("slack", d.HYSTERESIS_BAND and d.HYSTERESIS_BAND / 10, {name = "Slack around the set temperature", unit = "°C", type = "number", min = 0, max = 0.5, step = 0.1, on_set = function(v) send({HYSTERESIS_BAND = math.floor(v * 10 + 0.5)}, "Slack") end})
  show("mode", d.MODE == 2 and "Away" or "Home", {name = "Home or away", type = "select", options = {"Home", "Away"}, on_set = function(v) send({MODE = v == "Away" and 2 or 1}, "Home or away") end})
  local f = pick(d, "SETTING_FLAGS.1") or {}
  show("boost", f.BOOST_ENABLED == 1, {name = "Boost", type = "switch", on_set = function(v) send({SETTING_FLAGS = {{BOOST_ENABLED = v and 1 or 0}}}, "Boost") end})
  show("child_lock", f.CHILDLOCK_ENABLED == 1, {name = "Child lock", type = "switch", on_set = function(v) send({SETTING_FLAGS = {{CHILDLOCK_ENABLED = v and 1 or 0}}}, "Child lock") end})
end}
