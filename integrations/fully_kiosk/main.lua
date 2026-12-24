--@use web
local function enc(s) return (tostring(s):gsub("[^%w%-_.~]", function(c) return string.format("%%%02X", c:byte()) end)) end
local base, again = "http://" .. trim(kopplo.setting("address")) .. ":2323/?type=json&password=" .. enc(kopplo.setting("password")) .. "&cmd=", nil
local function run(cmd, name) order({url = base .. cmd}, name, again) end
again = poll{who = "The tablet", url = base .. "deviceInfo", use = function(d)
  if d.status == "Error" then return tostring(d.statustext) end
  if d.screenOn == nil and d.batteryLevel == nil then return "not understood" end
  show("screen", d.screenOn, {name = "Screen", type = "switch", on_set = function(v) run(v and "screenOn" or "screenOff", "Screen") end})
  show("saver", d.isInScreensaver, {name = "Screensaver", type = "switch", on_set = function(v) run(v and "startScreensaver" or "stopScreensaver", "Screensaver") end})
  show("brightness", d.screenBrightness, {name = "Brightness", type = "number", min = 0, max = 255, step = 1, on_set = function(v) run("setStringSetting&key=screenBrightness&value=" .. math.floor(v), "Brightness") end})
  show_all(d, {{"batteryLevel", "battery", "Battery", "%", "battery"}, {"batteryTemperature", "battery_temperature", "Battery temperature", "°C", "temperature"}, {"plugged", "charging", "Charging", nil, "battery_charging", type = "binary_sensor"}, {"kioskMode", "kiosk", "Kiosk mode", type = "binary_sensor"},
    {"internalStorageFreeSpace", "storage", "Free storage", "GB", "data_size", 1e-9}, {"ramFreeMemory", "memory", "Free memory", "MB", "data_size", 1e-6}, {"foregroundApp", "app", "App in front"}, {"currentPage", "now", "Page shown"}})
  show("page", "", {name = "Go to page", type = "text", on_set = function(v) if v:find("^https?://") then run("loadUrl&url=" .. enc(v), "Go to page") elseif v ~= "" then kopplo.log("A page must begin with http:// or https://") end end})
  show("say", "", {name = "Say", type = "text", on_set = function(v) if v ~= "" then run("textToSpeech&text=" .. enc(v), "Say") end end})
  for _, b in ipairs{{"start_page", "Start page", "loadStartUrl"}, {"front", "Bring to front", "toForeground"}, {"restart_app", "Restart the app", "restartApp"}} do show(b[1], true, {name = b[2], type = "button", on_set = function() run(b[3], b[2]) end}) end
end}
