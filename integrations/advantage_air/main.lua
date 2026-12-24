--@use web
local base, again = "http://" .. trim(kopplo.setting("address")) .. ":2025/", nil
local function enc(s) return (s:gsub("[^%w%-_.~]", function(c) return string.format("%%%02X", c:byte()) end)) end
local function send(path, what, name) order({url = base .. path .. "?json=" .. enc(kopplo.json_encode(what))}, name, again, function(r, done) request(r, function(d, res)
  if d and d.ack == false then res = {status = 409, error = tostring(d.reason)} end
  done(d, res)
end) end) end
local MODES, FANS = {cool = "Cool", heat = "Heat", vent = "Fan only", dry = "Dry", myauto = "Automatic"}, {low = "Low", medium = "Medium", high = "High", auto = "Automatic"}
local function key(map, name) for k, v in pairs(map) do if v == name then return k end end end
again = poll{who = "The tablet", url = base .. "getSystemData", timeout = 8, max_body = 131072, use = function(d)
  if type(d.aircons) ~= "table" and type(d.myLights) ~= "table" then return "not understood" end
  for id, ac in pairs(type(d.aircons) == "table" and d.aircons or {}) do
    local i, dev = ac.info or {}, {id = id, name = ac.info and ac.info.name or id}
    local function set(what, name) send("setAircon", {[id] = {info = what}}, name) end
    local function put(k, value, about) about.device = dev show(id .. "_" .. k, value, about) end
    put("on", i.state == "on", {name = "On", type = "switch", on_set = function(v) set({state = v and "on" or "off"}, "On") end})
    put("mode", MODES[i.mode], {name = "Mode", type = "select", options = i.myAutoModeEnabled ~= nil and {"Cool", "Heat", "Fan only", "Dry", "Automatic"} or {"Cool", "Heat", "Fan only", "Dry"}, on_set = function(v) set({mode = key(MODES, v)}, "Mode") end})
    put("fan", FANS[i.fan == "autoAA" and "auto" or i.fan], {name = "Fan", type = "select", options = {"Low", "Medium", "High", "Automatic"}, on_set = function(v) set({fan = key(FANS, v)}, "Fan") end})
    put("target", i.setTemp, {name = "Wanted temperature", unit = "°C", class = "temperature", type = "number", min = 16, max = 32, step = 1, on_set = function(v) set({setTemp = math.floor(v)}, "Wanted temperature") end})
    put("filter", i.filterCleanStatus and i.filterCleanStatus ~= 0, {name = "Clean the filter", type = "binary_sensor", class = "problem"})
    if i.freshAirStatus and i.freshAirStatus ~= "none" then put("fresh", i.freshAirStatus == "on", {name = "Fresh air", type = "switch", on_set = function(v) set({freshAirStatus = v and "on" or "off"}, "Fresh air") end}) end
    for z, x in pairs(type(ac.zones) == "table" and ac.zones or {}) do
      local k, zone = id .. "_" .. z, {id = id .. "_" .. z, name = x.name or z}
      local function tell(what, name) send("setAircon", {[id] = {zones = {[z] = what}}}, name) end
      show(k .. "_open", x.state == "open", {name = "Open", type = "switch", device = zone, on_set = function(v) tell({state = v and "open" or "close"}, "Open") end})
      if x.type and x.type ~= 0 then
        show(k .. "_temperature", x.measuredTemp, {name = "Temperature", unit = "°C", class = "temperature", device = zone})
        show(k .. "_target", x.setTemp, {name = "Wanted temperature", unit = "°C", class = "temperature", type = "number", min = 16, max = 32, step = 1, device = zone, on_set = function(v) tell({setTemp = math.floor(v)}, "Wanted temperature") end})
      else
        show(k .. "_damper", x.value, {name = "Damper", unit = "%", type = "number", min = 5, max = 100, step = 5, device = zone, on_set = function(v) tell({value = math.floor(v), state = "open"}, "Damper") end})
      end
    end
  end
  for id, x in pairs(pick(d, "myLights.lights") or {}) do
    local lamp = {id = "light_" .. id, name = x.name or id}
    show("light_" .. id, x.state == "on", {name = "Lamp", type = "switch", class = "light", device = lamp, on_set = function(v) send("setLights", {[id] = {id = id, state = v and "on" or "off"}}, "Lamp") end})
    if x.value then show("light_" .. id .. "_level", x.value, {name = "Brightness", unit = "%", type = "number", min = 0, max = 100, step = 1, device = lamp, on_set = function(v) send("setLights", {[id] = {id = id, state = v > 0 and "on" or "off", value = math.floor(v)}}, "Brightness") end}) end
  end
  for id, x in pairs(pick(d, "myThings.things") or {}) do
    -- Blinds and relays are changed here; garage doors only show how they stand.
    local own = {id = "thing_" .. id, name = x.name or id}
    if x.buttonType == "upDown" or x.buttonType == "onOff" then show("thing_" .. id, x.value == 100, {name = x.buttonType == "upDown" and "Open" or "On", type = "switch", device = own, on_set = function(v) send("setThings", {[id] = {id = id, value = v and 100 or 0}}, x.name) end})
    else show("thing_" .. id, x.value == 100, {name = "Open", type = "binary_sensor", class = "opening", device = own}) end
  end
end}
