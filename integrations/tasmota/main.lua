local control, password = kopplo.setting("control"), kopplo.setting("password")
local devices, queue, busy = {}, {}, false
for a in kopplo.setting("addresses"):gmatch("[%d%.]+") do
  if #devices < 8 then devices[#devices + 1] = {host = a, fails = 0, known = {}} end
end
local function escape(s) return (s:gsub("[^%w]", function(c) return string.format("%%%02X", c:byte()) end)) end
local login = password and password ~= "" and "user=admin&password=" .. escape(password) .. "&" or ""

-- One question at a time, for all devices together.
local function run()
  local q = table.remove(queue, 1)
  busy = q ~= nil
  if not q then return end
  kopplo.http({url = "http://" .. q.host .. "/cm?" .. login .. "cmnd=" .. escape(q.command), timeout = 6, max_body = 16384}, function(res)
    local d = res.status == 200 and kopplo.json_decode(res.body)
    run()
    q.done(type(d) == "table" and d or nil, res)
  end)
end
local function ask(host, command, done)
  queue[#queue + 1] = {host = host, command = command, done = done}
  if not busy then run() end
end

local poll
local function put(d, part, name, unit, class, value, relay)
  if value == nil then return end
  local key = d.key .. "_" .. part
  if not d.known[key] then
    d.known[key] = true
    local e = {key = key, name = d.name .. ", " .. name, unit = unit, class = class}
    if relay then
      e.type = "binary_sensor"
      if control then
        e.type = "switch"
        e.on_set = function(on) ask(d.host, relay .. (on and " On" or " Off"), function() poll(d) end) end
      end
    end
    kopplo.entity(e)
  end
  kopplo.update(key, value)
end

local function report()
  for _, d in ipairs(devices) do if d.problem then return kopplo.status(d.problem, d.host) end end
  kopplo.status()
end

poll = function(d)
  if d.waiting then return end
  d.waiting = true
  ask(d.host, "Status 0", function(s, res)
    d.waiting = false
    local mac = s and type(s.StatusNET) == "table" and tostring(s.StatusNET.Mac):gsub(":", ""):lower()
    if not mac then
      d.fails = d.fails + 1
      if res.status == 401 or (s and s.WARNING) then d.problem = "%s does not accept the password"
      elseif d.fails >= 3 then
        d.problem = "%s does not answer"
        for key in pairs(d.known) do kopplo.update(key, nil) end
      end
      return report()
    end
    d.fails, d.problem = 0, nil
    if not d.key then
      d.key = "t" .. mac:sub(-6)
      local names = type(s.Status) == "table" and s.Status.FriendlyName
      d.name = type(names) == "table" and names[1] or s.Status and s.Status.DeviceName or "Tasmota"
    end
    local state, sns = s.StatusSTS or {}, s.StatusSNS or {}
    if state.POWER then put(d, "switch", "switch", nil, nil, state.POWER == "ON", "Power") end
    for i = 1, 8 do
      local v = state["POWER" .. i]
      if v then put(d, "switch" .. i, "switch " .. i, nil, nil, v == "ON", "Power" .. i) end
    end
    for part, x in pairs(sns) do
      if part == "ENERGY" and type(x) == "table" then
        local one = function(v) return type(v) == "table" and v[1] or v end        -- meters with several channels give lists
        put(d, "power", "power", "W", "power", one(x.Power))
        put(d, "voltage", "voltage", "V", "voltage", one(x.Voltage))
        put(d, "today", "energy today", "kWh", "energy", one(x.Today))
        put(d, "total", "energy in total", "kWh", "energy", one(x.Total))
      elseif type(x) == "table" then
        local id = part:lower():gsub("[^%w]", "")
        put(d, id .. "_temperature", "temperature " .. part, "°" .. (sns.TempUnit or "C"), "temperature", x.Temperature)
        put(d, id .. "_humidity", "humidity " .. part, "%", "humidity", x.Humidity)
      end
    end
    report()
  end)
end

local function all() for _, d in ipairs(devices) do poll(d) end end
if #devices == 0 then kopplo.status("Write the addresses like 192.168.1.20, with commas between them") end
kopplo.after(1, all)
kopplo.every(kopplo.setting("interval"), all)
