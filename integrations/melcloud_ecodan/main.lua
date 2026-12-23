local BASE = "https://app.melcloud.com/Mitsubishi.Wifi.Client"
local key
local pause_until, busy, failures = 0, false, 0

local function sensor(k, name, unit, class) kopplo.entity{key = k, name = name, unit = unit, class = class} end
sensor("mode", "Works on")
sensor("outdoor", "Outdoor temperature", "°C", "temperature")
sensor("supply", "Supply line", "°C", "temperature")
sensor("return_line", "Return line", "°C", "temperature")
sensor("hot_water", "Hot water", "°C", "temperature")
local MODE = {[0] = "Idle", "Hot water", "Heating", "Cooling", "Defrosting", "Standby", "Legionella protection"}
local METHOD = {[0] = "Room temperature", "Fixed supply temperature", "Weather curve", "Cooling by room temperature", "Cooling by supply temperature"}
local KEYS = {"mode", "outdoor", "supply", "return_line", "hot_water"}
local device, known, read = nil, {}, nil

-- Some pumps have a room sensor or a second heating circuit, others not. So these come when they are first seen.
local function put(e, value)
  if value == nil then return end
  if not known[e.key] then
    known[e.key] = true
    KEYS[#KEYS + 1] = e.key
    kopplo.entity(e)
  end
  kopplo.update(e.key, value)
end

local function stop(text, value, seconds)
  busy, failures = false, failures + 1
  pause_until = kopplo.now() + (seconds or math.min(3600, 300 * failures))
  if seconds or failures >= 3 then
    for _, k in ipairs(KEYS) do kopplo.update(k, nil) end
    kopplo.status(text, value)
  end
end

local function log_in(done)
  kopplo.http({url = BASE .. "/Login/ClientLogin", method = "POST", timeout = 20, headers = {["Content-Type"] = "application/json", Accept = "application/json"},
    body = kopplo.json_encode{Email = kopplo.setting("user"), Password = kopplo.setting("password"), Language = 0, AppVersion = "1.34.12.0", Persist = true}}, function(res)
      local d = res.status == 200 and kopplo.json_decode(res.body)
      if not d then return stop("No contact with MELCloud: %s", res.error or res.status) end
      key = type(d.LoginData) == "table" and d.LoginData.ContextKey
      if key then return done() end
      if not d.ErrorId then return stop("No contact with MELCloud: %s", res.status) end
      stop("MELCloud does not accept the login. Check the e-mail and the password.", nil, 3600)
    end)
end

-- MELCloud wants the whole state back with the changes in it, and a flag for each of them.
local waiting, timer = {}, nil
local function send(again)
  timer = nil
  local mine = waiting
  if not key then
    return log_in(function() send(true) end)
  end
  waiting = {}
  local function failed(res)
    kopplo.status("MELCloud did not accept the change: %s", res.error or res.status)
    pause_until = 0
    kopplo.after(5, function() read() end)
  end
  local headers = {["X-MitsContextKey"] = key, Accept = "application/json", ["Content-Type"] = "application/json"}
  kopplo.http({url = BASE .. "/Device/Get?id=" .. device.id .. "&buildingID=" .. device.building, timeout = 30, headers = headers}, function(res)
    local now = res.status == 200 and kopplo.json_decode(res.body)
    if (res.status == 401 or res.status == 403) and not again then
      key = nil
      for k, v in pairs(mine) do if waiting[k] == nil then waiting[k] = v end end
      return send(true)
    end
    if type(now) ~= "table" or not now.DeviceID then return failed(res) end
    local state, flags = {}, 0
    for k, v in pairs(now) do if type(v) ~= "table" then state[k] = v end end
    for k, v in pairs(mine) do state[k], flags = v[1], flags | v[2] end
    state.EffectiveFlags, state.HasPendingCommand = flags, true
    kopplo.http({url = BASE .. "/Device/SetAtw", method = "POST", timeout = 30, headers = headers, body = kopplo.json_encode(state)}, function(answer)
      if answer.status ~= 200 then return failed(answer) end
      kopplo.status()
      pause_until = kopplo.now() + 90                   -- the pump fetches it once a minute; until then MELCloud tells the old values
      kopplo.after(95, function() if not busy then busy = true read() end end)
    end)
  end)
end
local function change(field, flag, convert)
  return function(value)
    waiting[field] = {convert and convert(value) or value, flag}
    if timer then kopplo.cancel(timer) end
    timer = kopplo.after(2, send)                      -- several presses on + make one change
  end
end
local function half(v) return math.floor(v * 2 + 0.5) / 2 end
local function set_method(name)
  for n, m in pairs(METHOD) do if m == name then change("OperationModeZone1", 0x08)(n) end end
end

local function find(list)
  local first
  local function look(devices)
    for _, d in ipairs(devices or {}) do
      if type(d.Device) == "table" and d.Device.DeviceType == 1 then first = first or d end             -- air to water
    end
  end
  for _, building in ipairs(list) do
    local s = building.Structure or {}
    look(s.Devices)
    for _, area in ipairs(s.Areas or {}) do look(area.Devices) end
    for _, floor in ipairs(s.Floors or {}) do
      look(floor.Devices)
      for _, area in ipairs(floor.Areas or {}) do look(area.Devices) end
    end
  end
  return first
end

read = function(again)
  kopplo.http({url = BASE .. "/User/ListDevices", timeout = 30, max_body = 200000, headers = {["X-MitsContextKey"] = key, Accept = "application/json"}}, function(res)
    if res.status == 401 or res.status == 403 or res.status == 200 and res.body:sub(1, 1) ~= "[" then
      key = nil
      if again then return stop("MELCloud does not let us in: %s", res.status) end
      return log_in(function() read(true) end)
    end
    local list = res.status == 200 and kopplo.json_decode(res.body)
    res.body = nil
    if type(list) ~= "table" then return stop("No contact with MELCloud: %s", res.error or res.status) end
    local found = find(list)
    if not found then return stop("There is no Ecodan heat pump in this account", nil, 900) end
    local d = found.Device
    device = {id = found.DeviceID or d.DeviceID, building = found.BuildingID}
    kopplo.update("mode", d.Power == false and "Off" or MODE[d.OperationMode] or "Unknown")
    kopplo.update("outdoor", d.OutdoorTemperature)
    kopplo.update("supply", d.FlowTemperature or d.FlowTemperatureZone1)
    kopplo.update("return_line", d.ReturnTemperature or d.ReturnTemperatureZone1)
    kopplo.update("hot_water", d.TankWaterTemperature)
    local can = device.id and device.building and true
    local function number(key, name, value, min, max, field, flag)
      put({key = key, name = name, unit = "°C", class = "temperature", type = can and "number" or "sensor", min = min, max = max, step = 0.5, on_set = can and change(field, flag, half) or nil}, value)
    end
    put({key = "power", name = "Heat pump on", type = can and "switch" or "binary_sensor", on_set = can and change("Power", 0x01) or nil}, d.Power)
    number("hot_water_target", "Hot water, set to", d.SetTankWaterTemperature, 40, d.MaxTankTemperature or 60, "SetTankWaterTemperature", 0x1000000000020)
    put({key = "hot_water_now", name = "Heat water now", type = can and "switch" or "binary_sensor", on_set = can and change("ForcedHotWaterMode", 0x10000) or nil}, d.ForcedHotWaterMode)
    local options = {}
    if d.CanHeat ~= false then options = {METHOD[0], METHOD[1], METHOD[2]} end
    if d.CanCool then options[#options + 1], options[#options + 2] = METHOD[3], METHOD[4] end
    put({key = "method", name = "Heats by", type = can and "select" or "sensor", options = can and options or nil, on_set = can and set_method or nil}, METHOD[d.OperationModeZone1])
    number("supply_target", "Supply line, set to", d.SetHeatFlowTemperatureZone1, 25, d.MaxSetTemperature and math.max(25, math.min(60, d.MaxSetTemperature)) or 60, "SetHeatFlowTemperatureZone1", 0x1000000000000)
    for zone = 1, d.HasZone2 and 2 or 1 do
      local room, more = d["RoomTemperatureZone" .. zone], zone == 2 and " 2" or ""
      if room and room > -30 then                       -- otherwise there is no room sensor
        local key = zone == 2 and "room2" or "room"
        put({key = key, name = "Room" .. more, unit = "°C", class = "temperature"}, room)
        number(key .. "_target", "Room" .. more .. ", set to", d["SetTemperatureZone" .. zone], 10, 30, "SetTemperatureZone" .. zone, zone == 2 and 0x800000200 or 0x200000080)
      end
    end
    busy, failures = false, 0
    kopplo.status()
  end)
end

local function poll()
  if busy or not kopplo.now() or kopplo.now() < pause_until then return end
  busy = true
  if key then read() else log_in(read) end
end
kopplo.after(2, poll)
kopplo.every(kopplo.setting("interval") * 60, poll)
