--@use web
local base, again = "http://" .. trim(kopplo.setting("address")) .. "/station/", nil
local STATUS = {[65] = "No car", [66] = "Waiting", [67] = "Charging", [68] = "Needs ventilation", [69] = "Pilot fault", [70] = "Station fault", [72] = "Ground fault", [83] = "Outside the allowed hours", [84] = "High price hours"}
local function send(path, what, name) order({url = base .. path, method = what and "POST" or "GET", json = what}, name, again) end
again = poll{who = "The charging station", url = base .. "get/info", use = function(d)
  if d.status == nil then return "not understood" end
  show("status", STATUS[d.status] or "Unknown", {name = "Status"})
  show("power", d.status == 67 and (d.current or 0) * (d.voltageIn or 240) or 0, {name = "Power", unit = "W", class = "power"})
  show_all(d, {{"energySession", "session", "Energy this time", "kWh", "energy"}, {"energyTotal", "energy", "Energy in total", "kWh", "energy"}, {"current", "current", "Current", "A", "current"}, {"voltageIn", "voltage", "Voltage in", "V", "voltage"}, {"voltageOut", "voltage_out", "Voltage out", "V", "voltage"},
    {"isBatteryProtected", "saving", "Protecting the car's battery", type = "binary_sensor"}, {"inSharingMode", "sharing", "Shares power with another", type = "binary_sensor"}, {"conflictInSharingConfig", "conflict", "Conflict in the sharing", nil, "problem", type = "binary_sensor"}, {"rssi", "signal", "Signal", "dBm", "signal_strength"}})
  local most = d.maxStationCurrent or 32
  if d.maxCurrent then show("limit", d.maxCurrent, {name = "Highest current", unit = "A", class = "current", type = "number", min = 8, max = most, step = 1, on_set = function(v)
    if d.inSharingMode then return kopplo.log("The current cannot be changed while the station shares power") end
    send("control/partage", {stationNumber = 1, current = math.floor(v)}, "Highest current")
  end}) end
  show("auto", d.auto_charge == true, {name = "Charge by itself", type = "switch", on_set = function(v) send("set/automatic", {activated = v}, "Charge by itself") end})
  show("charge", d.isSessionActive == true, {name = "Charge", type = "switch", on_set = function(v)
    if d.auto_charge then return kopplo.log("Switch off \"Charge by itself\" first") end
    send(v and "control/start" or "control/stop", nil, "Charge")
  end})
end}
