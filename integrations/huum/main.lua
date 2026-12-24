--@use web
local base = "https://sauna.huum.eu/action/home/"
local head, again = {Authorization = "Basic " .. kopplo.base64(trim(kopplo.setting("user")) .. ":" .. kopplo.setting("password"))}, nil
local STATUS = {[230] = "Not connected", [231] = "Heating", [232] = "Off", [233] = "Used by somebody else", [400] = "Stopped for safety"}
again = poll{who = "Huum", url = base .. "status", headers = head, use = function(d)
  if not d.statusCode then return "not understood" end
  local c, hot, closed = type(d.saunaConfig) == "table" and d.saunaConfig or {}, d.statusCode == 231, d.door == true
  local want = d.targetTemperature
  local function start(t, name)
    if not option("allow_start") then return kopplo.log("Starting the sauna is not allowed in the settings of this integration") end
    if not closed then return kopplo.log("The sauna is not started while its door is open") end
    order({url = base .. "start", headers = head, json = {targetTemperature = math.floor(t), humidity = d.targetHumidity}}, name, again)
  end
  show("status", STATUS[d.statusCode] or "Unknown", {name = "Status"})
  show("temperature", tonumber(d.temperature), {name = "Temperature", unit = "°C", class = "temperature"})
  show("door", not closed, {name = "Door", type = "binary_sensor", class = "door"})
  if tonumber(d.measuredHumidity) then show("humidity", tonumber(d.measuredHumidity), {name = "Humidity", unit = "%", class = "humidity"}) end
  local set = tonumber(option("start_at")) or 80
  show("on", hot, {name = "Heating", type = "switch", on_set = function(v) if v then start(want or set, "Heating") else order({url = base .. "stop", method = "POST", headers = head}, "Heating", again) end end})
  show("target", want or set, {name = "Wanted temperature", unit = "°C", class = "temperature", type = "number", min = tonumber(c.minTemp) or 40, max = tonumber(c.maxTemp) or 110, step = 1, on_set = function(t)
    if hot then start(t, "Wanted temperature") else kopplo.log("The temperature can be changed while the sauna is heating. The start temperature is in the settings.") end
  end})
  if d.light ~= nil and (d.config == 2 or d.config == 3) then show("light", d.light == 1, {name = "Lamp", type = "switch", class = "light", on_set = function() order({url = base .. "light", headers = head}, "Lamp", again) end}) end
end}
