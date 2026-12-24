-- Generation 1 answers at /status, generation 2 and later at /rpc/Shelly.GetStatus.
local devices, queue, busy = {}, {}, false
for a in kopplo.setting("addresses"):gmatch("[%d%.]+") do
  if #devices < 8 then devices[#devices + 1] = {host = a, failures = 0, known = {}} end
end

-- With a password, generation 1 wants it in each question. Later ones first say what it is to be mixed with.
local password = kopplo.setting("password")
local locks = {}
local function login(q)
  local lock = locks[q.host]
  if not lock then return end
  if lock.basic then return "Basic " .. kopplo.base64("admin:" .. password) end
  local function mix(text) return kopplo.hash("sha256", text, nil, "hex") end
  lock.count = lock.count + 1
  local mine, count = kopplo.hash("sha256", kopplo.random(16), nil, "hex"):sub(1, 16), ("%08x"):format(lock.count)
  local proof = mix(table.concat({mix("admin:" .. lock.realm .. ":" .. password), lock.nonce, count, mine, "auth", mix((q.body and "POST:" or "GET:") .. q.path)}, ":"))
  return ('Digest username="admin", realm="%s", nonce="%s", uri="%s", algorithm=SHA-256, qop=auth, nc=%s, cnonce="%s", response="%s"'):format(lock.realm, lock.nonce, q.path, count, mine, proof)
end

-- One question at a time, for all devices together.
local function run()
  local q = table.remove(queue, 1)
  if not q then busy = false return end
  busy = true
  local headers = {Authorization = login(q)}
  if q.body then headers["Content-Type"] = "application/json" end
  kopplo.http({url = "http://" .. q.host .. q.path, method = q.body and "POST" or "GET", body = q.body, headers = headers, keep = {"www-authenticate"}, timeout = 6, max_body = 32768}, function(res)
    local wants = res.status == 401 and res.headers and res.headers["www-authenticate"]
    if wants and password ~= "" and not q.again then
      local realm, nonce = wants:match('realm="([^"]*)"'), wants:match('nonce="([^"]*)"')
      locks[q.host] = wants:match("^%s*[Dd]igest") and realm and nonce and {realm = realm, nonce = nonce, count = 0} or {basic = true}
      q.again = true
      table.insert(queue, 1, q)
      return run()
    end
    local d = res.status == 200 and kopplo.json_decode(res.body)
    run()
    q.done(type(d) == "table" and d or nil, res)
  end)
end
local function ask(host, path, done, body)
  queue[#queue + 1] = {host = host, path = path, done = done, body = body}
  if not busy then run() end
end

local function report()
  for _, d in ipairs(devices) do
    if d.problem then return kopplo.status(d.problem, d.host) end
  end
  kopplo.status()
end

local poll
-- What is sent to generation 2 and later: the name of the call and what it is told.
local function call(method, told) return "/rpc/" .. method, kopplo.json_encode(told) end
-- Declares the value the first time it is seen, because every model has others.
local function put(d, part, name, unit, class, value, change, more)
  if value == nil then return end
  local key = d.key .. "_" .. part
  if not d.known[key] then
    d.known[key] = true
    local e = {key = key, name = name, device = {id = d.key, name = d.name, model = d.model}, unit = unit, class = class}
    if type(value) == "boolean" then e.type = "binary_sensor" end
    for k, v in pairs(more or {}) do e[k] = v end
    if change then
      e.type = e.type ~= "binary_sensor" and e.type or "switch"
      e.on_set = function(v)
        local path, body = change(v)
        ask(d.host, path, function(ok, res)
          if not ok and res.status ~= 200 then kopplo.log(d.name .. " did not accept the change", res.error or res.status) end
          poll(d)
        end, body)
      end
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

local LIGHTS = {light = "Light", cct = "CCT", rgb = "RGB", rgbw = "RGBW", rgbcct = "RGBCCT"}
local function round(v) return math.floor(v + 0.5) end

-- What a program on the device has made, such as a charger, a thermostat or an irrigation from a partner of Shelly:
-- the device itself says what it is called, its unit and whether it can be changed.
local function show_made(d, k, kind, id, c)
  local about = d.made[k]
  if not about then return end
  local v = c.value
  local can = about.can
  local method = kind:gsub("^%l", string.upper) .. ".Set"
  local function set(x) return call(method, {id = id, value = x}) end
  if kind == "boolean" then put(d, "boolean" .. id, about.name, nil, nil, v, can and set)
  elseif kind == "number" then
    put(d, "number" .. id, about.name, about.unit, ({["°C"] = "temperature", kWh = "energy", W = "power", A = "current", V = "voltage"})[about.unit], v, can and set,
      can and {type = "number", min = about.min, max = about.max, step = about.step})
  elseif kind == "enum" and type(v) == "string" then
    put(d, "enum" .. id, about.name, nil, nil, about.titles[v] or v, can and function(x)
      for value, title in pairs(about.titles) do if title == x then return set(value) end end
      return set(x)
    end, can and {type = "select", options = about.options})
  elseif kind == "text" then put(d, "text" .. id, about.name, nil, nil, type(v) == "string" and v or nil)
  elseif kind == "object" and type(v) == "table" and v.total_power then
    put(d, "object" .. id .. "_power", "power", "kW", "power", v.total_power)
    put(d, "object" .. id .. "_current", "current", "A", "current", v.total_current)
    put(d, "object" .. id .. "_energy", "energy", "kWh", "energy", v.total_act_energy)
  end
end

-- The names and limits of what was made, read once.
local function remember(d, config)
  d.made = {}
  for k, c in pairs(config or {}) do
    local kind = type(c) == "table" and k:match("^(%l+):%d+$")
    if kind == "boolean" or kind == "number" or kind == "enum" or kind == "text" or kind == "object" then
      local ui = type(c.meta) == "table" and type(c.meta.ui) == "table" and c.meta.ui or {}
      local about = {name = type(c.name) == "string" and c.name ~= "" and c.name or k, unit = ui.unit ~= "" and ui.unit or nil, titles = {},
        can = tostring(c.access or "crw"):find("w") and ui.view ~= "label" and ui.view ~= nil, min = c.min, max = c.max, step = ui.step or 1}
      if kind == "enum" then
        for value, title in pairs(type(ui.titles) == "table" and ui.titles or {}) do if type(title) == "string" then about.titles[tostring(value)] = title end end
        about.options = {}
        for i, o in ipairs(type(c.options) == "table" and c.options or {}) do about.options[i] = about.titles[o] or o end
        if #about.options == 0 then about.can = false end
      end
      d.made[k] = about
    end
  end
end

local function show_new(d, s)
  for _, k in ipairs(order(s)) do
    local c = s[k]
    local kind, id = k:match("^(%l[%l%d]*):(%d+)$")
    if kind and type(c) == "table" then
      id = tonumber(id)
      local many = count(s, kind) > 1
      local n = function(text) return numbered(text, id, many) end
      if d.made[k] then show_made(d, k, kind, id, c)
      elseif kind == "switch" or LIGHTS[kind] then
        local method = LIGHTS[kind] or "Switch"
        put(d, kind .. id, n(kind == "switch" and "switch" or "light"), nil, nil, c.output, function(on)
          return "/rpc/" .. method .. ".Set?id=" .. id .. "&on=" .. tostring(on)
        end)
        put(d, kind .. id .. "_brightness", n("brightness"), "%", nil, c.brightness, function(v) return call(method .. ".Set", {id = id, on = v > 0, brightness = v > 0 and round(v) or nil}) end,
          {type = "number", min = 0, max = 100, step = 1})
        put(d, kind .. id .. "_white", n("white"), "K", nil, c.ct, function(v) return call(method .. ".Set", {id = id, ct = round(v)}) end, {type = "number", min = 2700, max = 6500, step = 100})
      elseif kind == "cover" then
        put(d, "cover" .. id, n("cover"), nil, nil, c.state)
        for _, x in ipairs{{"open", "Open"}, {"stop", "Stop"}, {"close", "Close"}} do
          put(d, "cover" .. id .. "_" .. x[1], n(x[1]), nil, nil, true, function() return call("Cover." .. x[2], {id = id}) end, {type = "button"})
        end
        put(d, "cover" .. id .. "_position", n("position"), "%", nil, c.current_pos, function(v) return call("Cover.GoToPosition", {id = id, pos = round(v)}) end, {type = "number", min = 0, max = 100, step = 1})
      elseif kind == "input" then
        put(d, "input" .. id, n("input"), nil, nil, c.state)
        put(d, "input" .. id .. "_analog", n("input"), "%", nil, c.percent)
      elseif kind == "thermostat" then
        put(d, "thermostat" .. id .. "_on", n("thermostat"), nil, nil, c.enable, function(on) return call("Thermostat.SetConfig", {id = id, config = {enable = on}}) end)
        put(d, "thermostat" .. id .. "_set", n("set temperature"), "°C", "temperature", c.target_C, function(v) return call("Thermostat.SetConfig", {id = id, config = {target_C = v}}) end, {type = "number", min = 5, max = 35, step = 0.5})
        put(d, "thermostat" .. id .. "_heating", n("heating"), nil, nil, c.output)
      elseif kind == "blutrv" then
        put(d, "blutrv" .. id .. "_set", n("set temperature"), "°C", "temperature", c.target_C, function(v) return call("BluTRV.Call", {id = id, method = "TRV.SetTarget", params = {id = 0, target_C = v}}) end, {type = "number", min = 4, max = 30, step = 0.1})
        put(d, "blutrv" .. id .. "_temperature", n("temperature"), "°C", "temperature", c.current_C)
        put(d, "blutrv" .. id .. "_valve", n("valve"), "%", nil, c.pos)
        put(d, "blutrv" .. id .. "_battery", n("battery"), "%", "battery", c.battery)
      elseif kind == "cury" and type(c.slots) == "table" then
        for _, side in ipairs{"left", "right"} do
          local x = c.slots[side]
          if type(x) == "table" then
            put(d, "cury" .. id .. "_" .. side, side .. " scent", nil, nil, x.on, function(on) return call("Cury.Set", {id = id, slot = side, on = on}) end)
            put(d, "cury" .. id .. "_" .. side .. "_strength", side .. " scent, strength", "%", nil, x.intensity, function(v) return call("Cury.Set", {id = id, slot = side, intensity = round(v)}) end, {type = "number", min = 0, max = 100, step = 1})
            put(d, "cury" .. id .. "_" .. side .. "_left", side .. " scent, left in the bottle", "%", nil, type(x.vial) == "table" and x.vial.level or nil)
          end
        end
      elseif kind == "smoke" then put(d, "smoke" .. id, n("smoke"), nil, "smoke", c.alarm)
      elseif kind == "flood" then put(d, "flood" .. id, n("water leak"), nil, "moisture", c.alarm)
      elseif kind == "presencezone" then
        put(d, "presence" .. id, n("somebody there"), nil, "occupancy", c.value)
        put(d, "presence" .. id .. "_count", n("how many"), nil, nil, c.num_objects)
      elseif kind == "illuminance" then
        put(d, "illuminance" .. id, n("light level"), "lx", "illuminance", c.lux)
        put(d, "illuminance" .. id .. "_word", n("light"), nil, nil, c.illumination)
      elseif kind == "voltmeter" then put(d, "voltmeter" .. id, n("voltage"), "V", "voltage", c.voltage)
      elseif kind == "cb" then
        put(d, "cb" .. id, n("circuit breaker on"), nil, nil, c.output)
        put(d, "cb" .. id .. "_safety", n("tripped"), nil, "problem", c.safety)
      elseif kind == "temperature" then put(d, "temperature" .. id, n("temperature"), "°C", "temperature", c.tC)
      elseif kind == "humidity" then put(d, "humidity" .. id, n("humidity"), "%", "humidity", c.rh)
      elseif kind == "devicepower" then put(d, "battery", "battery", "%", "battery", c.battery and c.battery.percent)
      elseif kind == "em" then
        put(d, "em" .. id .. "_power", n("power"), "W", "power", c.total_act_power)
        for _, p in ipairs{"a", "b", "c"} do
          put(d, "em" .. id .. "_power_" .. p, n("power") .. ", phase " .. p:upper(), "W", "power", c[p .. "_act_power"])
          put(d, "em" .. id .. "_current_" .. p, n("current") .. ", phase " .. p:upper(), "A", "current", c[p .. "_current"])
          put(d, "em" .. id .. "_voltage_" .. p, n("voltage") .. ", phase " .. p:upper(), "V", "voltage", c[p .. "_voltage"])
        end
      elseif kind == "em1" then
        put(d, "em1" .. id .. "_power", n("power"), "W", "power", c.act_power)
        put(d, "em1" .. id .. "_current", n("current"), "A", "current", c.current)
        put(d, "em1" .. id .. "_voltage", n("voltage"), "V", "voltage", c.voltage)
      elseif kind == "emdata" then
        put(d, "em" .. id .. "_energy", n("energy"), "kWh", "energy", c.total_act and c.total_act / 1000)
        put(d, "em" .. id .. "_returned", n("returned energy"), "kWh", "energy", c.total_act_ret and c.total_act_ret / 1000)
      elseif kind == "em1data" then
        put(d, "em1" .. id .. "_energy", n("energy"), "kWh", "energy", c.total_act_energy and c.total_act_energy / 1000)
        put(d, "em1" .. id .. "_returned", n("returned energy"), "kWh", "energy", c.total_act_ret_energy and c.total_act_ret_energy / 1000)
      end
      if kind == "switch" or LIGHTS[kind] or kind == "cover" or kind == "pm1" then
        put(d, kind .. id .. "_power", n("power"), "W", "power", c.apower)
        put(d, kind .. id .. "_energy", n("energy"), "kWh", "energy", c.aenergy and c.aenergy.total and c.aenergy.total / 1000)
        put(d, kind .. id .. "_returned", n("returned energy"), "kWh", "energy", c.ret_aenergy and c.ret_aenergy.total and c.ret_aenergy.total / 1000)
        put(d, kind .. id .. "_voltage", n("voltage"), "V", "voltage", c.voltage)
        put(d, kind .. id .. "_current", n("current"), "A", "current", c.current)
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
  each(s.lights, function(i, x, many)
    -- In colour it is called gain, in white brightness.
    local word = x.mode == "color" and "gain" or "brightness"
    put(d, "light" .. i .. "_brightness", numbered("brightness", i, many), "%", nil, x[word], function(v) return "/light/" .. i .. "?" .. (v > 0 and "turn=on&" .. word .. "=" .. round(v) or "turn=off") end, {type = "number", min = 0, max = 100, step = 1})
  end)
  each(s.rollers, function(i, x, many)
    put(d, "cover" .. i, numbered("cover", i, many), nil, nil, x.state)
    for _, go in ipairs{"open", "stop", "close"} do
      put(d, "cover" .. i .. "_" .. go, numbered(go, i, many), nil, nil, true, function() return "/roller/" .. i .. "?go=" .. go end, {type = "button"})
    end
    if x.positioning then
      put(d, "cover" .. i .. "_position", numbered("position", i, many), "%", nil, x.current_pos, function(v) return "/roller/" .. i .. "?go=to_pos&roller_pos=" .. round(v) end, {type = "number", min = 0, max = 100, step = 1})
    end
  end)
  each(s.thermostats, function(i, x, many)
    put(d, "thermostat" .. i .. "_set", numbered("set temperature", i, many), "°C", "temperature", type(x.target_t) == "table" and x.target_t.value or nil, function(v) return "/thermostat/" .. i .. "?target_t_enabled=1&target_t=" .. v end, {type = "number", min = 4, max = 31, step = 0.5})
    put(d, "thermostat" .. i .. "_temperature", numbered("temperature", i, many), "°C", "temperature", type(x.tmp) == "table" and x.tmp.value or nil)
    put(d, "thermostat" .. i .. "_valve", numbered("valve", i, many), "%", nil, x.pos)
  end)
  each(s.inputs, function(i, x, many) if x.input ~= nil then put(d, "input" .. i, numbered("input", i, many), nil, nil, x.input == 1) end end)
  each(s.meters, function(i, x, many)
    put(d, "meter" .. i .. "_power", numbered("power", i, many), "W", "power", x.power)
    put(d, "meter" .. i .. "_energy", numbered("energy", i, many), "kWh", "energy", x.total and x.total / 60000)
  end)
  each(s.emeters, function(i, x, many)
    put(d, "em" .. i .. "_power", numbered("power", i, many), "W", "power", x.power)
    put(d, "em" .. i .. "_energy", numbered("energy", i, many), "kWh", "energy", x.total and x.total / 1000)
    put(d, "em" .. i .. "_returned", numbered("returned energy", i, many), "kWh", "energy", x.total_returned and x.total_returned / 1000)
    put(d, "em" .. i .. "_voltage", numbered("voltage", i, many), "V", "voltage", x.voltage)
    put(d, "em" .. i .. "_current", numbered("current", i, many), "A", "current", x.current)
  end)
  if type(s.sensor) == "table" and s.sensor.state then put(d, "door", "open", nil, "door", s.sensor.state == "open") end
  if type(s.sensor) == "table" then put(d, "motion", "motion", nil, "motion", s.sensor.motion) end
  put(d, "flood", "water leak", nil, "moisture", s.flood)
  put(d, "smoke", "smoke", nil, "smoke", s.smoke)
  put(d, "lux", "light level", "lx", "illuminance", type(s.lux) == "table" and s.lux.value or nil)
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
      d.problem = password == "" and "%s asks for a password. Write it in the settings" or "%s does not accept the password"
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
    d.made = {}
    d.name = type(s.name) == "string" and s.name ~= "" and s.name or "Shelly " .. tostring(s.model or s.type or mac:sub(-6))
    if d.gen < 2 then return status() end
    ask(d.host, "/rpc/Shelly.GetConfig", function(config) remember(d, config) status() end)
  end)
end

local function all()
  for _, d in ipairs(devices) do poll(d) end
end
if #devices == 0 then kopplo.status("Write the addresses like 192.168.1.20, with commas between them") end
kopplo.after(1, all)
kopplo.every(kopplo.setting("interval"), all)
