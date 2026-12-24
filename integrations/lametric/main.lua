--@use web
local base = "https://" .. trim(kopplo.setting("address")) .. ":4343/api/v2/device"
local head, again = {Authorization = "Basic " .. kopplo.base64("dev:" .. trim(kopplo.setting("key")))}, nil
local function send(path, method, what, name) order({url = base .. path, method = method, headers = head, own_certificate = true, json = what}, name, again) end
again = poll{who = "The clock", denied = "The clock refuses the key", url = base, headers = head, own_certificate = true, use = function(d)
  if not d.audio and not d.display then return "not understood" end
  show("message", "", {name = "Show a message", type = "text", on_set = function(text) if text ~= "" then send("/notifications", "POST", {model = {frames = {{text = text:sub(1, 300)}}}}, "Show a message") end end})
  show("volume", pick(d, "audio.volume"), {name = "Volume", unit = "%", type = "number", min = 0, max = 100, step = 1, on_set = function(v) send("/audio", "PUT", {volume = math.floor(v)}, "Volume") end})
  show("brightness", pick(d, "display.brightness"), {name = "Brightness", unit = "%", type = "number", min = 2, max = 100, step = 1, on_set = function(v) send("/display", "PUT", {brightness = math.floor(v), brightness_mode = "manual"}, "Brightness") end})
  if pick(d, "display.brightness_mode") then show("auto", d.display.brightness_mode == "auto", {name = "Brightness by itself", type = "switch", on_set = function(v) send("/display", "PUT", {brightness_mode = v and "auto" or "manual"}, "Brightness by itself") end}) end
  if d.bluetooth and d.bluetooth.available then show("bluetooth", d.bluetooth.active == true, {name = "Bluetooth", type = "switch", on_set = function(v) send("/bluetooth", "PUT", {active = v}, "Bluetooth") end}) end
  if d.mode then show("mode", d.mode, {name = "Mode", type = "select", options = {"auto", "kiosk", "manual", "schedule"}, on_set = function(v) send("", "PUT", {mode = v}, "Mode") end}) end
  show("wifi", pick(d, "wifi.strength"), {name = "Wi-Fi", unit = "%"})
end}
