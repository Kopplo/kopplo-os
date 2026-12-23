-- OCPP 1.6 with JSON: the charger opens a WebSocket to the hub and both ask each other:
-- [2, number, action, {...}] is a question, [3, number, {...}] its answer and [4, number, error, ...] a refusal.
local PORT, MINE = math.floor(kopplo.setting("port") or 9000), "KOPPLO"
local cards, password = kopplo.setting("cards") ~= false, kopplo.setting("password") or ""
local most = math.floor(kopplo.setting("max_current") or 16)
local allowed = {}
for name in (kopplo.setting("chargers") or ""):gmatch("[^,]+") do
  name = name:match("^%s*(.-)%s*$")
  if name ~= "" then allowed[name] = true end
end
local visitors, chargers, strangers, server = {}, {}, {}, nil

local function iso(t)
  local days, s = t // 86400, t % 86400
  local z = days + 719468
  local era = z // 146097
  local doe = z - era * 146097
  local yoe = (doe - doe // 1460 + doe // 36524 - doe // 146096) // 365
  local doy = doe - (365 * yoe + yoe // 4 - yoe // 100)
  local mp = (5 * doy + 2) // 153
  local month = mp < 10 and mp + 3 or mp - 9
  return string.format("%04d-%02d-%02dT%02d:%02d:%02dZ", yoe + era * 400 + (month <= 2 and 1 or 0), month, doy - (153 * mp + 2) // 5 + 1, s // 3600, s % 3600 // 60, s % 60)
end
local function report()
  for id, c in pairs(chargers) do if c.away then return kopplo.status("No contact with %s", id) end end
  if strangers[1] then return kopplo.status("%s wants to connect. Choose it in the settings to allow it", strangers[#strangers]) end
  if next(chargers) == nil then return kopplo.status("Waiting for a charger. In the charger, set the OCPP address to ws:// and the hub's own address, then :%s/", tostring(PORT)) end
  kopplo.status()
end

-- What the charger does not tell again after a restart of the hub: the limit, and where this charge began.
local memory = kopplo.json_decode(kopplo.kept("memory") or "{}") or {}
local function remember(c, n, what, v)
  local k = c.key .. "/" .. n .. what
  if memory[k] ~= v then memory[k] = v kopplo.keep("memory", kopplo.json_encode(memory)) end
end
local function offer()
  local list = {}
  for name in pairs(allowed) do list[#list + 1] = {name, name} end
  for _, name in ipairs(strangers) do list[#list + 1] = {name, name .. ", wants to connect"} end
  kopplo.offer("chargers", list)
end

-- ------------------------------------------------ what we ask. One question at a time, as the standard says.
local function next_question(c)
  if c.asking or not c.number or #c.queue == 0 then return end
  local q = table.remove(c.queue, 1)
  c.count = (c.count or 0) + 1
  q.id = "k" .. c.count
  c.asking = q
  kopplo.send(c.number, '[2,"' .. q.id .. '","' .. q.action .. '",' .. (next(q.body) == nil and "{}" or kopplo.json_encode(q.body)) .. "]", 1)
  q.timer = kopplo.after(30, function() c.asking = nil kopplo.log(c.id, "no answer to", q.action) next_question(c) end)
end
local function ask(c, action, body, fn)
  if not c.number then return kopplo.log(c.id, "is not connected") end
  if #c.queue < 20 then c.queue[#c.queue + 1] = {action = action, body = body, fn = fn} end
  next_question(c)
end
local function command(c, action, body)
  ask(c, action, body, function(a)
    if a.status and a.status ~= "Accepted" and a.status ~= "Scheduled" then kopplo.log(c.id, action, "was not accepted:", a.status) end
    if a.status == "Rejected" and body.csChargingProfiles then remember(c, body.connectorId, "limit", nil) kopplo.update(c.key .. "_limit" .. (body.connectorId > 1 and "_" .. body.connectorId or ""), nil) end
  end)
end

-- ------------------------------------------------ values
local STATES = {Available = "Available", Preparing = "Car connected", Charging = "Charging", SuspendedEVSE = "Paused by the charger", SuspendedEV = "Paused by the car", Finishing = "Finished", Reserved = "Reserved", Unavailable = "Not in use", Faulted = "Fault"}
local function key(c, o, name) return c.key .. "_" .. name .. (o.n > 1 and "_" .. o.n or "") end
local function value(c, o, name, title, unit, class, v)
  local k = key(c, o, name)
  if not c.known[k] then
    c.known[k] = true
    kopplo.entity{key = k, name = title .. (o.n > 1 and " " .. o.n or ""), unit = unit, class = class, device = c.device}
  end
  kopplo.update(k, v)
end
local function outlet(c, n)
  n = math.max(1, math.floor(tonumber(n) or 1))
  if n > 4 then n = 4 end
  local o = c.outlets[n]
  if o then return o end
  o = {n = n}
  c.outlets[n] = o
  local more = n > 1 and " " .. n or ""
  local k = key(c, o, "charging")
  if not c.known[k] then
    c.known[k] = true
    kopplo.entity{key = k, name = "Charging" .. more, type = "switch", device = c.device, on_set = function(on)
      if on then command(c, "RemoteStartTransaction", {connectorId = n, idTag = MINE})
      elseif c.outlets[n].transaction then command(c, "RemoteStopTransaction", {transactionId = c.outlets[n].transaction})
      else kopplo.log(c.id, "is not charging") end
    end}
    o.limit = function(a)
      command(c, "SetChargingProfile", {connectorId = n, csChargingProfiles = {chargingProfileId = n, stackLevel = 0, chargingProfilePurpose = "TxDefaultProfile", chargingProfileKind = "Relative",
        chargingSchedule = {chargingRateUnit = "A", chargingSchedulePeriod = {{startPeriod = 0, limit = a}}}}})
      remember(c, n, "limit", a)
      kopplo.update(key(c, o, "limit"), a)
    end
    kopplo.entity{key = key(c, o, "limit"), name = "Current limit" .. more, type = "number", unit = "A", class = "current", min = 6, max = most, step = 1, device = c.device, on_set = o.limit}
  end
  return o
end
local function charging(c, o) kopplo.update(key(c, o, "charging"), o.transaction ~= nil) end

local function meter(c, o, list)
  for _, m in ipairs(type(list) == "table" and list or {}) do
    local sum, found = 0, false
    for _, s in ipairs(type(m.sampledValue) == "table" and m.sampledValue or {}) do
      local what, v, phase = s.measurand or "Energy.Active.Import.Register", tonumber(s.value), s.phase and tostring(s.phase):match("^L(%d)")
      if v then
        if what == "Energy.Active.Import.Register" and not s.phase then
          v = s.unit == "kWh" and v or v / 1000
          value(c, o, "energy", "Energy", "kWh", "energy", v)
          if o.begin and v >= o.begin then value(c, o, "session", "This charge", "kWh", "energy", tonumber(string.format("%.3f", v - o.begin))) end
        elseif what == "Power.Active.Import" then
          v = s.unit == "kW" and v * 1000 or v
          if s.phase then sum, found = sum + v, found ~= "all" and "phases" or found else sum, found = v, "all" value(c, o, "power", "Power", "W", "power", v) end
        elseif what == "Current.Import" and (phase or not s.phase) then value(c, o, "current" .. (phase and "_l" .. phase or ""), "Current" .. (phase and " L" .. phase or ""), "A", "current", v)
        elseif what == "Voltage" and (phase or not s.phase) and not tostring(s.phase):find("-L", 1, true) then value(c, o, "voltage" .. (phase and "_l" .. phase or ""), "Voltage" .. (phase and " L" .. phase or ""), "V", "voltage", v)
        elseif what == "SoC" then value(c, o, "soc", "Car battery", "%", "battery", v) end
      end
    end
    if found == "phases" then value(c, o, "power", "Power", "W", "power", sum) end
  end
end

-- ------------------------------------------------ what the charger tells and asks
local function tag(p) return {status = (cards or p.idTag == MINE) and "Accepted" or "Invalid"} end
local ACTIONS = {}
function ACTIONS.BootNotification(c, p)
  c.device.model = ((p.chargePointVendor or "") .. " " .. (p.chargePointModel or "")):sub(1, 60)
  local now = kopplo.now()
  if not now then return {status = "Pending", currentTime = "2026-01-01T00:00:00Z", interval = 30} end
  kopplo.after(2, function() if c.number then c.start() end end)
  return {status = "Accepted", currentTime = iso(now), interval = 300}
end
function ACTIONS.Heartbeat() return {currentTime = iso(kopplo.now() or 1767225600)} end
function ACTIONS.Authorize(_, p) return {idTagInfo = tag(p)} end
function ACTIONS.StatusNotification(c, p)
  if (tonumber(p.connectorId) or 0) == 0 then return {} end
  local o = outlet(c, p.connectorId)
  value(c, o, "state", "State", nil, nil, STATES[p.status])
  if p.status == "Available" or p.status == "Preparing" then
    o.transaction = nil
    if c.known[key(c, o, "power")] then kopplo.update(key(c, o, "power"), 0) end
  end
  charging(c, o)
  return {}
end
function ACTIONS.StartTransaction(c, p)
  local o, info = outlet(c, p.connectorId), tag(p)
  local id = (kopplo.now() or 1) & 0x3FFFFFFF
  if info.status == "Accepted" then
    o.transaction, o.begin = id, tonumber(p.meterStart) and tonumber(p.meterStart) / 1000
    remember(c, o.n, "begin", o.begin and {id, o.begin})
    if o.begin then
      value(c, o, "energy", "Energy", "kWh", "energy", o.begin)
      value(c, o, "session", "This charge", "kWh", "energy", 0)
    end
  end
  charging(c, o)
  return {transactionId = id, idTagInfo = info}
end
function ACTIONS.StopTransaction(c, p)
  for _, o in pairs(c.outlets) do
    if o.transaction == math.tointeger(p.transactionId) then
      local e = tonumber(p.meterStop)
      if e then
        value(c, o, "energy", "Energy", "kWh", "energy", e / 1000)
        if o.begin then value(c, o, "session", "This charge", "kWh", "energy", tonumber(string.format("%.3f", e / 1000 - o.begin))) end
      end
      o.transaction, o.begin = nil, nil
      if c.known[key(c, o, "power")] then kopplo.update(key(c, o, "power"), 0) end
      charging(c, o)
    end
  end
  return {idTagInfo = tag(p)}
end
function ACTIONS.MeterValues(c, p)
  local o = outlet(c, p.connectorId)
  local id = math.tointeger(p.transactionId)
  if id and id > 0 and o.transaction ~= id then         -- it began before the hub was started
    local b = memory[c.key .. "/" .. o.n .. "begin"]
    o.transaction, o.begin = id, b and b[1] == id and b[2] or nil
    charging(c, o)
  end
  meter(c, o, p.meterValue)
  return {}
end
function ACTIONS.DataTransfer() return {status = "UnknownVendorId"} end
function ACTIONS.FirmwareStatusNotification() return {} end
function ACTIONS.DiagnosticsStatusNotification() return {} end

local function message(c, data)
  local m = kopplo.json_decode(data)
  if type(m) ~= "table" or type(m[2]) ~= "string" then return kopplo.log(c.id, "sent something that is not OCPP") end
  if m[1] == 2 then
    local id = kopplo.json_encode(m[2])
    local f = ACTIONS[m[3]]
    if not f then return kopplo.send(c.number, "[4," .. id .. ',"NotImplemented","",{}]', 1) end
    local ok, a = pcall(f, c, type(m[4]) == "table" and m[4] or {})
    if not ok then
      kopplo.log(c.id, m[3], a)
      return kopplo.send(c.number, "[4," .. id .. ',"InternalError","",{}]', 1)
    end
    kopplo.send(c.number, "[3," .. id .. "," .. (next(a) == nil and "{}" or kopplo.json_encode(a)) .. "]", 1)
  elseif c.asking and c.asking.id == m[2] then
    local q = c.asking
    c.asking = nil
    kopplo.cancel(q.timer)
    if q.fn then q.fn(m[1] == 3 and type(m[3]) == "table" and m[3] or {status = tostring(m[3])}) end
    next_question(c)
  end
end

local function welcome(number, id)
  local c = chargers[id]
  if not c then
    local sum = 5381
    for i = 1, #id do sum = (sum * 33 + id:byte(i)) & 0xFFFFFF end
    c = {id = id, key = string.format("c%06x", sum), outlets = {}, known = {}}
    c.device = {id = c.key, name = id:sub(1, 60)}
    chargers[id] = c
  end
  if c.number then visitors[c.number] = nil kopplo.disconnect(c.number) end      -- the old connection of the same charger
  if c.timer then kopplo.cancel(c.timer) c.timer = nil end
  c.number, c.queue, c.asking, c.away = number, {}, nil, nil
  visitors[number] = c
  c.start = function()
    c.started = number
    ask(c, "ChangeConfiguration", {key = "MeterValueSampleInterval", value = "30"})
    ask(c, "ChangeConfiguration", {key = "MeterValuesSampledData", value = "Energy.Active.Import.Register,Power.Active.Import,Current.Import,Voltage,SoC"})
    ask(c, "TriggerMessage", {requestedMessage = "StatusNotification"})
    ask(c, "TriggerMessage", {requestedMessage = "MeterValues"})
    for n = 1, 4 do
      local a = memory[c.key .. "/" .. n .. "limit"]
      if a then outlet(c, n).limit(math.min(a, most)) end
    end
  end
  kopplo.after(15, function() if c.number == number and c.started ~= number then c.start() end end)      -- after a lost connection there is no greeting
  report()
end
local function left(c)
  c.number, c.asking = nil, nil
  c.timer = kopplo.after(120, function()
    c.timer, c.away = nil, true
    for k in pairs(c.known) do kopplo.update(k, nil) end
    kopplo.update(c.key .. "_limit", nil)
    report()
  end)
end

local function listen()
  server = kopplo.listen({port = PORT, websocket = true, protocol = "ocpp1.6"}, function(number, event, data)
    local c = visitors[number]
    if event == "open" then
      local path, address, login = data:match("^(.-)\n(.-)\n(.*)$")
      local id = (path:match("([^/?]+)/?%??[^/]*$") or ""):gsub("%%(%x%x)", function(h) return string.char(tonumber(h, 16)) end):gsub("%c", "")
      if not allowed[id] then
        kopplo.disconnect(number)
        id = (id ~= "" and id or address):gsub(",", " "):sub(1, 60)
        for _, name in ipairs(strangers) do if name == id then return end end
        if #strangers >= 10 then table.remove(strangers, 1) end
        strangers[#strangers + 1] = id
        offer()
        return report()
      end
      if password ~= "" and login ~= "Basic " .. kopplo.base64(id .. ":" .. password) then
        kopplo.disconnect(number)
        return kopplo.status("%s has another password", id)
      end
      welcome(number, id)
    elseif event == "data" then if c then message(c, data) end
    elseif c then
      visitors[number] = nil
      left(c)
    elseif number == server then                        -- the port itself
      kopplo.status("Port %s is used by something else", tostring(PORT))
      kopplo.after(60, listen)
    end
  end)
end
listen()
offer()
report()
