--@use web
local mac, pin, again = trim(kopplo.setting("mac")):gsub("[^%x]", ""):upper(), trim(kopplo.setting("pin")), nil
local url = "https://api.fumis.si/v1/status"
local function send(c, name) order({url = url, headers = {username = mac, password = pin}, json = {unit = {id = mac, type = 0, pin = pin}, apiVersion = "1", controller = c}}, name, again) end
local STATE = {[0] = "Off", [1] = "Off after a cold start", [2] = "Off after burning wood", [10] = "Warming up", [20] = "Lighting", [21] = "Lighting", [30] = "Burning", [40] = "Saving", [50] = "Cooling down"}
local H = {unit = "h", class = "duration"}
again = poll{who = "Fumis", denied = "Fumis refuses the MAC address or the PIN", url = url, headers = {username = mac, password = pin}, use = function(d)
  local c = d.controller
  if type(c) ~= "table" then return "not understood" end
  show("on", c.command == 2, {name = "On", type = "switch", on_set = function(v) send({command = v and 2 or 1, type = 0}, "On") end})
  if c.status then show("state", STATE[c.status] or (c.status > 40 and c.status < 60 and "Cooling down") or "State " .. math.floor(c.status), {name = "State"}) end
  for _, t in ipairs(type(c.temperatures) == "table" and c.temperatures or {}) do
    if t.onMainScreen then
      show("temperature", t.actual, {name = "Room temperature", unit = "°C", class = "temperature"})
      local id = t.id
      show("set", t.set, {name = "Set temperature", unit = "°C", class = "temperature", type = "number", min = 10, max = 35, step = 0.5, on_set = function(v) send({temperatures = {{set = v, id = id}}, type = 0}, "Set temperature") end})
    elseif t.actualType == 10 then show("chamber", t.actual, {name = "Combustion chamber", unit = "°C", class = "temperature"}) end
  end
  show("level", pick(c, "power.setPower"), {name = "Power level", type = "number", min = 1, max = 5, step = 1, on_set = function(v) send({power = {setPower = math.floor(v)}}, "Power level") end})
  show("power", pick(c, "power.kw"), {name = "Heating power", unit = "kW", class = "power"})
  if type(c.ecoMode) == "table" and c.ecoMode.ecoModeSetType ~= 0 then show("eco", c.ecoMode.ecoModeEnable == 1, {name = "Saving mode", type = "switch", on_set = function(v) send({ecoMode = {ecoModeEnable = v and 1 or 0}}, "Saving mode") end}) end
  show("timer", c.timerEnable == true, {name = "Week timer", type = "switch", on_set = function(v) send({timerEnable = v}, "Week timer") end})
  local fuel = pick(c, "fuels.1.quantity")
  if type(fuel) == "number" then show("fuel", math.floor(fuel * 100 + 0.5), {name = "Fuel left", unit = "%"}) end
  local s = type(c.statistic) == "table" and c.statistic or {}
  if s.heatingTime then show("burning_time", math.floor(s.heatingTime / 360) / 10, {name = "Time burning", unit = "h", class = "duration"}) end
  show("service", (tonumber(c.timeToService) or -1) >= 0 and c.timeToService or nil, {name = "Time to service", unit = "h", class = "duration"})
  show("starts", s.igniterStarts, {name = "Times lit"})
  show("misfires", s.misfires, {name = "Failed starts"})
  show("overheated", s.overheatings, {name = "Times overheated"})
  show("fault", c.error and c.error ~= 0, {name = "Fault", type = "binary_sensor", class = "problem"})
  show("fault_code", c.error, {name = "Fault code"})
  show("alert", c.alert and c.alert ~= 0, {name = "Notice", type = "binary_sensor", class = "problem"})
end}
