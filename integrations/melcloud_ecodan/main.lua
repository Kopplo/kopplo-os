local BASE = "https://app.melcloud.com/Mitsubishi.Wifi.Client"
local key
local pause_until, busy, failures = 0, false, 0

local function sensor(k, name, unit, class) kopplo.entity{key = k, name = name, unit = unit, class = class} end
sensor("mode", "Works on")
sensor("outdoor", "Outdoor temperature", "°C", "temperature")
sensor("supply", "Supply line", "°C", "temperature")
sensor("return_line", "Return line", "°C", "temperature")
sensor("supply_target", "Supply line, set to", "°C", "temperature")
sensor("hot_water", "Hot water", "°C", "temperature")
sensor("hot_water_target", "Hot water, set to", "°C", "temperature")
sensor("room", "Room", "°C", "temperature")
sensor("room_target", "Room, set to", "°C", "temperature")
local MODE = {[0] = "Idle", "Hot water", "Heating", "Cooling", "Defrosting", "Standby", "Legionella protection"}
local KEYS = {"mode", "outdoor", "supply", "return_line", "supply_target", "hot_water", "hot_water_target", "room", "room_target"}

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
      stop("MELCloud does not accept the login. Check the e-mail and the password.", nil, 3600)
    end)
end

local function find(list)
  local first
  local function look(devices)
    for _, d in ipairs(devices or {}) do
      if type(d.Device) == "table" and d.Device.DeviceType == 1 then first = first or d.Device end      -- air to water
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

local function read(again)
  kopplo.http({url = BASE .. "/User/ListDevices", timeout = 30, max_body = 200000, headers = {["X-MitsContextKey"] = key, Accept = "application/json"}}, function(res)
    if res.status == 401 or res.status == 403 or res.status == 200 and res.body:sub(1, 1) ~= "[" then
      key = nil
      if again then return stop("MELCloud does not let us in: %s", res.status) end
      return log_in(function() read(true) end)
    end
    local list = res.status == 200 and kopplo.json_decode(res.body)
    res.body = nil
    if type(list) ~= "table" then return stop("No contact with MELCloud: %s", res.error or res.status) end
    local d = find(list)
    if not d then return stop("There is no Ecodan heat pump in this account", nil, 3600) end
    kopplo.update("mode", d.Power == false and "Off" or MODE[d.OperationMode] or "Unknown")
    kopplo.update("outdoor", d.OutdoorTemperature)
    kopplo.update("supply", d.FlowTemperature or d.FlowTemperatureZone1)
    kopplo.update("return_line", d.ReturnTemperature or d.ReturnTemperatureZone1)
    kopplo.update("supply_target", d.SetHeatFlowTemperatureZone1)
    kopplo.update("hot_water", d.TankWaterTemperature)
    kopplo.update("hot_water_target", d.SetTankWaterTemperature)
    local room = d.RoomTemperatureZone1
    if room and room < -30 then room = nil end          -- no room sensor
    kopplo.update("room", room)
    kopplo.update("room_target", room and d.SetTemperatureZone1)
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
