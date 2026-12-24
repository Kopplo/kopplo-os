--@use web
local host = "http://" .. trim(kopplo.setting("address"))
local again
local function port(d, key, id, name)
  if d[key] ~= nil then show(id, d[key] == 1, {name = name, type = "switch", class = "outlet", on_set = function(on) order({url = host .. "/state", json = {[key] = on and 1 or 0}}, name, again) end}) end
end
again = poll{who = "The Yeti", url = host .. "/state", use = function(d)
  if d.socPercent == nil then return "not understood" end
  show_all(d, {{"socPercent", "soc", "Charge", "%", "battery"}, {"wattsIn", "power_in", "Power in", "W", "power"}, {"wattsOut", "power_out", "Power out", "W", "power"}, {"ampsIn", "current_in", "Current in", "A", "current"}, {"ampsOut", "current_out", "Current out", "A", "current"},
    {"whOut", "energy_out", "Energy out", "Wh"}, {"whStored", "stored", "Energy stored", "Wh"}, {"volts", "voltage", "Voltage", "V", "voltage"}, {"temperature", "temperature", "Temperature", "°C", "temperature"}, {"wifiStrength", "signal", "Wi-Fi signal", "dBm", "signal_strength"}})
  show("charging", d.isCharging == 1, {name = "Charging", type = "binary_sensor", class = "battery_charging"})
  local left = d.timeToEmptyFull
  show("left", type(left) == "number" and left >= 0 and left or nil, {name = "Time to empty or full", unit = "min", class = "duration"})
  port(d, "v12PortStatus", "port_12v", "12 V outlet")
  port(d, "usbPortStatus", "port_usb", "USB outlets")
  port(d, "acPortStatus", "port_ac", "Mains outlet")
end}
