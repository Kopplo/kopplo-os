-- Generation 1 answers at /status, generation 2 and later at /rpc/Shelly.GetStatus.
local devices, queue, busy = {}, {}, false
for a in kopplo.setting("addresses"):gmatch("[%d%.]+") do
  if #devices < 8 then devices[#devices + 1] = {host = a, failures = 0, known = {}} end
end

-- One question at a time, for all devices together.
local function run()
  local q = table.remove(queue, 1)
  if not q then busy = false return end
  busy = true
  kopplo.http({url = "http://" .. q.host .. q.path, timeout = 6, max_body = 32768}, function(res)
    local d = res.status == 200 and kopplo.json_decode(res.body)
    run()
    q.done(type(d) == "table" and d or nil, res)
  end)
end
local function ask(host, path, done)
  queue[#queue + 1] = {host = host, path = path, done = done}
  if not busy then run() end
end

local function report()
  for _, d in ipairs(devices) do
    if d.problem then return kopplo.status(d.problem, d.host) end
  end
  kopplo.status()
end

local poll
-- Declares the value the first time it is seen, because every model has others.
local function put(d, part, name, unit, class, value, switch)
  if value == nil then return end
  local key = d.key .. "_" .. part
  if not d.known[key] then
    d.known[key] = true
    local e = {key = key, name = name, device = {id = d.key, name = d.name, model = d.model}, unit = unit, class = class}
    if type(value) == "boolean" then e.type = "binary_sensor" end
    if switch then
      e.type = "switch"
      e.on_set = function(on) ask(d.host, switch(on), function() poll(d) end) end
    end
    kopplo.entity(e)
  end
  kopplo.update(key, value)
end

local function numbered(name, id, many) return many and name .. " " .. (id + 1) or name end
-- Always in the same order, with what can be switched first.
local function order(s)
  local keys = {}
  for k in pairs(s) do keys[#keys + 1] = k end
  local function rank(k) return (k:match("^switch:") or k:match("^light:") or k:match("^cover:")) and "0" .. k or "1" .. k end
  table.sort(keys, function(a, b) return rank(a) < rank(b) end)
  return keys
end
local function count(s, kind)
  local n = 0
  for k in pairs(s) do if k:match("^" .. kind .. ":%d+$") then n = n + 1 end end
  return n
end

local function show_new(d, s)
  for _, k in ipairs(order(s)) do
    local c = s[k]
    local kind, id = k:match("^(%l[%l%d]*):(%d+)$")
    if kind and type(c) == "table" then
      id = tonumber(id)
      local many = count(s, kind) > 1
      local n = function(text) return numbered(text, id, many) end
      if kind == "switch" or kind == "light" then
        local method = kind == "switch" and "Switch" or "Light"
        put(d, kind .. id, n(kind == "switch" and "switch" or "light"), nil, nil, c.output, function(on)
          return "/rpc/" .. method .. ".Set?id=" .. id .. "&on=" .. tostring(on)
        end)
      elseif kind == "cover" then
        put(d, "cover" .. id, n("cover"), nil, nil, c.state)
        put(d, "cover" .. id .. "_position", n("position"), "%", nil, c.current_pos)
      elseif kind == "temperature" then put(d, "temperature" .. id, n("temperature"), "°C", "temperature", c.tC)
      elseif kind == "humidity" then put(d, "humidity" .. id, n("humidity"), "%", "humidity", c.rh)
      elseif kind == "devicepower" then put(d, "battery", "battery", "%", "battery", c.battery and c.battery.percent)
      elseif kind == "em" then
        put(d, "em" .. id .. "_power", n("power"), "W", "power", c.total_act_power)
        for _, p in ipairs{"a", "b", "c"} do
          put(d, "em" .. id .. "_power_" .. p, n("power") .. ", phase " .. p:upper(), "W", "power", c[p .. "_act_power"])
        end
      elseif kind == "em1" then put(d, "em1" .. id .. "_power", n("power"), "W", "power", c.act_power)
      elseif kind == "emdata" then
        put(d, "em" .. id .. "_energy", n("energy"), "kWh", "energy", c.total_act and c.total_act / 1000)
        put(d, "em" .. id .. "_returned", n("returned energy"), "kWh", "energy", c.total_act_ret and c.total_act_ret / 1000)
      elseif kind == "em1data" then
        put(d, "em1" .. id .. "_energy", n("energy"), "kWh", "energy", c.total_act_energy and c.total_act_energy / 1000)
      end
      if kind == "switch" or kind == "light" or kind == "cover" or kind == "pm1" then
        put(d, kind .. id .. "_power", n("power"), "W", "power", c.apower)
        put(d, kind .. id .. "_energy", n("energy"), "kWh", "energy", c.aenergy and c.aenergy.total and c.aenergy.total / 1000)
      end
    end
  end
end

local function show_old(d, s)
  local function each(list, fn)
    if type(list) ~= "table" then return end
    for i, x in ipairs(list) do fn(i - 1, x, #list > 1) end
  end
  each(s.relays, function(i, x, many)
    put(d, "switch" .. i, numbered("switch", i, many), nil, nil, x.ison, function(on) return "/relay/" .. i .. "?turn=" .. (on and "on" or "off") end)
  end)
  each(s.lights, function(i, x, many)
    put(d, "light" .. i, numbered("light", i, many), nil, nil, x.ison, function(on) return "/light/" .. i .. "?turn=" .. (on and "on" or "off") end)
  end)
  each(s.meters, function(i, x, many)
    put(d, "meter" .. i .. "_power", numbered("power", i, many), "W", "power", x.power)
    put(d, "meter" .. i .. "_energy", numbered("energy", i, many), "kWh", "energy", x.total and x.total / 60000)
  end)
  each(s.emeters, function(i, x, many)
    put(d, "em" .. i .. "_power", numbered("power", i, many), "W", "power", x.power)
    put(d, "em" .. i .. "_energy", numbered("energy", i, many), "kWh", "energy", x.total and x.total / 1000)
  end)
  put(d, "temperature", "temperature", "°C", "temperature", type(s.tmp) == "table" and s.tmp.tC or nil)
  put(d, "humidity", "humidity", "%", "humidity", type(s.hum) == "table" and s.hum.value or nil)
  put(d, "battery", "battery", "%", "battery", type(s.bat) == "table" and s.bat.value or nil)
end

poll = function(d)
  if d.waiting then return end
  d.waiting = true
  local function failed(res)
    d.waiting, d.failures = false, d.failures + 1
    if res.status == 401 then
      d.problem = "%s asks for a password. That is not supported yet"
    elseif d.failures >= 3 then
      d.problem = "%s does not answer"
      for key in pairs(d.known) do kopplo.update(key, nil) end
    end
    report()
  end
  local function status()
    ask(d.host, d.gen >= 2 and "/rpc/Shelly.GetStatus" or "/status", function(s, res)
      if not s or not next(s) then return failed(res) end
      d.waiting, d.failures, d.problem = false, 0, nil
      if d.gen >= 2 then show_new(d, s) else show_old(d, s) end
      report()
    end)
  end
  if d.key then return status() end
  ask(d.host, "/shelly", function(s, res)
    local mac = s and tostring(s.mac or ""):lower():match("^%x+$")
    if not mac then return failed(res) end
    d.gen = tonumber(s.gen) or 1
    d.key, d.model = "s" .. mac:sub(-6), s.model or s.type
    d.name = type(s.name) == "string" and s.name ~= "" and s.name or "Shelly " .. tostring(s.model or s.type or mac:sub(-6))
    status()
  end)
end

local function all()
  for _, d in ipairs(devices) do poll(d) end
end
if #devices == 0 then kopplo.status("Write the addresses like 192.168.1.20, with commas between them") end
kopplo.after(1, all)
kopplo.every(kopplo.setting("interval"), all)
