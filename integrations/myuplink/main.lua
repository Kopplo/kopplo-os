local BASE, INTERVAL = "https://api.myuplink.com/", 300
local token, expires, device, wanted, known, fails = nil, 0, nil, nil, {}, 0
kopplo.entity{key = "alarm", name = "Alarm", type = "binary_sensor", class = "problem"}
kopplo.entity{key = "online", name = "Connected to myUplink", type = "binary_sensor", class = "connectivity"}
local CLASS = {["°C"] = "temperature", kWh = "energy", MWh = "energy", W = "power", kW = "power", A = "current", Hz = "frequency"}
local function escape(s) return (s:gsub("[^%w%-_%.~]", function(c) return string.format("%%%02X", c:byte()) end)) end

-- Of the hundreds of settings, the ones that are changed in daily life.
local USEFUL = {"offset", "curve", "hot water", "lux", "comfort", "room", "ventilation", "fan", "holiday", "away", "operating mode"}
local function useful(name)
  name = name:lower()
  for _, w in ipairs(USEFUL) do if name:find(w, 1, true) then return true end end
end
local scopes, scope = {"READSYSTEM%20WRITESYSTEM", "READSYSTEM"}, 1

local step
local function failed(text, value)
  fails = fails + 1
  kopplo.status(text, value)
  if fails == 3 then for key in pairs(known) do kopplo.update(key, nil) end end
  kopplo.after(math.min(3600, 60 * 2 ^ fails), step)
end
local show
local function capital(s) return s:sub(1, 1):upper() .. s:sub(2) end
local function get(path, done)
  kopplo.http({url = BASE .. path, timeout = 30, max_body = 524288, headers = {Authorization = "Bearer " .. token, Accept = "application/json", ["Accept-Language"] = "en-GB"}}, function(res)
    if res.status == 200 then return done(res.body) end
    if res.status == 401 then token = nil end
    failed(res.status == 429 and "myUplink asks us to wait" or "No contact with myUplink: %s", res.error or res.status)
  end)
end

local function change(id, value)
  if not token then return end
  kopplo.http({url = BASE .. "v2/devices/" .. device .. "/points", method = "PATCH", timeout = 30, max_body = 16384, body = kopplo.json_encode({[id] = tostring(value)}),
    headers = {Authorization = "Bearer " .. token, Accept = "application/json", ["Content-Type"] = "application/json"}}, function(res)
      if res.status == 200 then return kopplo.after(10, function() get("v2/devices/" .. device .. "/points?parameters=" .. wanted, function(body) show(body, true) end) end) end
      kopplo.log("myUplink did not accept the change. Some makers want a subscription for it.", res.error or res.status)
    end)
end
-- How a setting is shown, the way Home Assistant does it: two words off and on make a switch, other words a list, limits a number.
local function control(id, p, words)
  if #words == 2 and tostring(words[1].value) == "0" and tostring(words[2].value) == "1" then
    return {type = "switch", on_set = function(on) change(id, on and 1 or 0) end}
  elseif #words > 1 then
    local options = {}
    for i, w in ipairs(words) do options[i] = capital(w.text) end
    return {type = "select", options = options, on_set = function(to)
      for _, w in ipairs(words) do if capital(w.text) == to then change(id, w.value) end end
    end}
  elseif type(p.minValue) == "number" and type(p.maxValue) == "number" and p.maxValue > p.minValue then
    local scale = tonumber(p.scaleValue) or 1
    return {type = "number", min = p.minValue * scale, max = p.maxValue * scale, step = (tonumber(p.stepValue) or 1) * scale, on_set = function(to)
      change(id, to == math.floor(to) and math.floor(to) or to)
    end}
  end
end

-- Every model has its own list, often with hundreds of rows. The ones that say how it is doing
-- are kept: those with a unit, and those with words for their states.
show = function(body, extra, so_far)
  -- A new heat pump has 900 rows: some at a time, or the hub would have to wait for it.
  local x = so_far or {first = wanted == nil, ids = {}, n = 0, settings = 0, rows = 0, at = 1}
  local first, ids, n, settings, rows = x.first, x.ids, x.n, x.settings, x.rows
  for i = 1, 26 do
    if n >= 60 then break end
    local from, to = body:find("%b{}", x.at)
    if not from then break end
    if i == 26 then
      x.n, x.settings, x.rows = n, settings, rows
      return kopplo.after(0.05, function() show(body, extra, x) end)
    end
    x.at = to + 1
    local text = body:sub(from, to)
    local p = kopplo.json_decode(text)
    if type(p) == "table" and p.parameterId then
      rows = rows + 1
      local id, unit, words = tostring(p.parameterId), p.parameterUnit or "", type(p.enumValues) == "table" and p.enumValues or {}
      local value = p.value
      if value == -32768 then value = nil end             -- no such sensor
      local name = tostring(p.parameterName):gsub("\xC2\xAD", "")
      local c = first and p.writable and settings < 20 and useful(name) and id:match("^%d+$") and value ~= nil and control(id, p, words)
      if c and not known["p" .. id] then
        c.key, c.name, c.unit, c.class = "p" .. id, name, c.type == "number" and unit ~= "" and unit or nil, c.type == "number" and CLASS[unit] or nil
        kopplo.entity(c)
        known["p" .. id] = c.type
        ids[#ids + 1] = id
        n, settings = n + 1, settings + 1
      elseif first and n - settings < 40 and id:match("^%d+$") and value ~= nil and (CLASS[unit] or unit == "%" or (#words > 1 and not p.writable) or name:lower():find("degree minutes", 1, true)) then
        local key = "p" .. id
        if not known[key] then
          known[key] = true
          kopplo.entity{key = key, name = name, unit = #words == 0 and unit ~= "" and unit or nil, class = CLASS[unit]}
          ids[#ids + 1] = id
          n = n + 1
        end
      end
      if known["p" .. id] then
        for _, w in ipairs(words) do
          if tonumber(w.value) == value then value = capital(w.text) break end
        end
        if known["p" .. id] == "switch" then value = p.value == 1 end
        kopplo.update("p" .. id, value)
      end
    end
  end
  if first then
    if #ids == 0 then return failed("The heat pump shows no values in myUplink") end
    wanted = table.concat(ids, ",")
  end
  if extra then return end
  if rows == 0 then return failed("The heat pump shows no values in myUplink") end
  fails = 0
  kopplo.status()
  kopplo.after(INTERVAL, step)
end

step = function()
  if not token or kopplo.now() > expires then
    return kopplo.http({url = BASE .. "oauth/token", method = "POST", timeout = 20, max_body = 8192, headers = {["Content-Type"] = "application/x-www-form-urlencoded"},
      body = "grant_type=client_credentials&scope=" .. scopes[scope] .. "&client_id=" .. escape(kopplo.setting("client")) .. "&client_secret=" .. escape(kopplo.setting("secret"))}, function(res)
        local d = res.status == 200 and kopplo.json_decode(res.body)
        if type(d) ~= "table" or not d.access_token then
          if res.status == 400 and scope == 1 then scope = 2 return step() end      -- only allowed to read
          if res.status >= 400 and res.status < 404 then return failed("myUplink does not accept the client identifier or the secret") end
          return failed("No contact with myUplink: %s", res.error or res.status)
        end
        token, expires = d.access_token, kopplo.now() + (tonumber(d.expires_in) or 3600) - 60
        step()
      end)
  end
  get("v2/systems/me", function(body)
    local d, n = kopplo.json_decode(body), 0
    for _, s in ipairs(type(d) == "table" and d.systems or {}) do
      for _, x in ipairs(s.devices or {}) do
        n = n + 1
        if n == kopplo.setting("device") then
          device = tostring(x.id):gsub("[^%w%-_]", "")
          kopplo.update("online", x.connectionState == "Connected")
          kopplo.update("alarm", s.hasAlarm == true)
        end
      end
    end
    if not device then return failed("There is no heat pump number %s on this account", math.tointeger(kopplo.setting("device"))) end
    get("v2/devices/" .. device .. "/points" .. (wanted and "?parameters=" .. wanted or ""), show)
  end)
end
kopplo.after(1, step)
