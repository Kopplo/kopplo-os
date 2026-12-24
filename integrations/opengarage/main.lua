--@use web
local host = "http://" .. trim(kopplo.setting("address"))
local key, again = trim(kopplo.setting("key")), nil
local function act(what, name) order({url = host .. "/cc?dkey=" .. key:gsub("[^%w]", function(c) return string.format("%%%02X", c:byte()) end) .. "&" .. what .. "=1"}, name, again) end
again = poll{who = "The OpenGarage", url = host .. "/jc", use = function(d)
  if d.door == nil then return "not understood" end
  show("open", d.door ~= 0, {name = "Door open", type = "switch", class = "garage_door", on_set = function(v)
    if not v then return act("close", "Close the door") end
    if option("allow_open") then return act("open", "Open the door") end
    kopplo.log("Opening is not allowed in the settings of this integration")
    again()
  end})
  if d.vehicle == 0 or d.vehicle == 1 then show("car", d.vehicle == 1, {name = "Car is there", type = "binary_sensor", class = "occupancy"}) end
  show("distance", d.dist, {name = "Distance", unit = "cm", class = "distance"})
  show("temperature", d.temp, {name = "Temperature", unit = "°C", class = "temperature"})
  show("humidity", d.humid, {name = "Humidity", unit = "%", class = "humidity"})
  show("signal", d.rssi, {name = "Wi-Fi signal", unit = "dBm", class = "signal_strength"})
end}
