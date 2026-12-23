local BASE, INTERVAL = "https://api.myuplink.com/", 300
local token, expires, device, wanted, known, fails = nil, 0, nil, nil, {}, 0
kopplo.entity{key = "alarm", name = "Alarm", type = "binary_sensor", class = "problem"}
kopplo.entity{key = "online", name = "Connected to myUplink", type = "binary_sensor", class = "connectivity"}
local CLASS = {["°C"] = "temperature", kWh = "energy", MWh = "energy", W = "power", kW = "power", A = "current", Hz = "frequency"}
local function escape(s) return (s:gsub("[^%w%-_%.~]", function(c) return string.format("%%%02X", c:byte()) end)) end

local step
local function failed(text, value)
  fails = fails + 1
  kopplo.status(text, value)
  if fails == 3 then for key in pairs(known) do kopplo.update(key, nil) end end
  kopplo.after(math.min(3600, 60 * 2 ^ fails), step)
end
local function get(path, done)
  kopplo.http({url = BASE .. path, timeout = 30, max_body = 262144, headers = {Authorization = "Bearer " .. token, Accept = "application/json", ["Accept-Language"] = "en-GB"}}, function(res)
    if res.status == 200 then return done(res.body) end
    if res.status == 401 then token = nil end
    failed(res.status == 429 and "myUplink asks us to wait" or "No contact with myUplink: %s", res.error or res.status)
  end)
end

-- Every model has its own list, often with hundreds of rows. The ones that say how it is doing
-- are kept: those with a unit, and those with words for their states.
local function show(body)
  local first, ids, n = wanted == nil, {}, 0
  for text in body:gmatch("%b{}") do                      -- one row at a time, the whole list is large
    if n >= 40 then break end
    local p = kopplo.json_decode(text)
    if type(p) == "table" and p.parameterId then
      local id, unit, words = tostring(p.parameterId), p.parameterUnit or "", type(p.enumValues) == "table" and p.enumValues or {}
      local value = p.value
      if value == -32768 then value = nil end             -- no such sensor
      local name = tostring(p.parameterName):gsub("\xC2\xAD", "")
      if first and id:match("^%d+$") and value ~= nil and (CLASS[unit] or unit == "%" or (#words > 1 and not p.writable) or name:lower():find("degree minutes", 1, true)) then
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
          if tonumber(w.value) == value then value = w.text:sub(1, 1):upper() .. w.text:sub(2) break end
        end
        kopplo.update("p" .. id, value)
      end
    end
  end
  if first then
    if #ids == 0 then return failed("The heat pump shows no values in myUplink") end
    wanted = table.concat(ids, ",")
  end
  fails = 0
  kopplo.status()
  kopplo.after(INTERVAL, step)
end

step = function()
  if not token or kopplo.now() > expires then
    return kopplo.http({url = BASE .. "oauth/token", method = "POST", timeout = 20, max_body = 8192, headers = {["Content-Type"] = "application/x-www-form-urlencoded"},
      body = "grant_type=client_credentials&scope=READSYSTEM&client_id=" .. escape(kopplo.setting("client")) .. "&client_secret=" .. escape(kopplo.setting("secret"))}, function(res)
        local d = res.status == 200 and kopplo.json_decode(res.body)
        if type(d) ~= "table" or not d.access_token then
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
