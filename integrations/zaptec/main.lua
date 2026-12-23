local BASE = "https://api.zaptec.com"
local token, expires = nil, 0
local charger
local pause_until, busy, failures = 0, false, 0

local function sensor(key, name, unit, class) kopplo.entity{key = key, name = name, unit = unit, class = class} end
sensor("status", "Charger status")
sensor("power", "Charging power", "W", "power")
sensor("session_energy", "Energy this time", "kWh", "energy")
sensor("total_energy", "Energy in total", "kWh", "energy")
sensor("allowed_current", "Allowed current", "A", "current")
for i = 1, 3 do sensor("current_l" .. i, "Charging current, phase " .. i, "A", "current") end
for i = 1, 3 do sensor("voltage_l" .. i, "Voltage, phase " .. i, "V", "voltage") end
kopplo.entity{key = "online", name = "Charger online", type = "binary_sensor", class = "connectivity"}

local STATUS = {["1"] = "No car connected", ["2"] = "Waiting", ["3"] = "Charging", ["5"] = "Completed"}

local function stop(text, value, seconds)
  busy, failures = false, failures + 1
  pause_until = kopplo.now() + (seconds or math.min(900, 60 * failures))
  if seconds or failures >= 3 then
    for _, k in ipairs{"status", "power", "allowed_current", "online"} do kopplo.update(k, nil) end
    kopplo.status(text, value)
  end
end
local function escape(s) return (s:gsub("[^%w%-%._~]", function(c) return string.format("%%%02X", c:byte()) end)) end

local function with_token(done)
  if token and kopplo.now() < expires then return done() end
  kopplo.http({url = BASE .. "/oauth/token", method = "POST", timeout = 20, headers = {["Content-Type"] = "application/x-www-form-urlencoded"},
    body = "grant_type=password&username=" .. escape(kopplo.setting("user")) .. "&password=" .. escape(kopplo.setting("password"))}, function(res)
      local d = res.status == 200 and kopplo.json_decode(res.body)
      if d and d.access_token then
        token, expires = d.access_token, kopplo.now() + math.max(60, (tonumber(d.expires_in) or 3600) - 300)
        return done()
      end
      if res.status == 429 then return stop("Zaptec asks us to wait", nil, 900) end
      if res.status == 400 or res.status == 401 then return stop("Zaptec does not accept the login. Check the user name and the password.", nil, 600) end
      stop("No contact with Zaptec: %s", res.error or res.status)
    end)
end
local function get(path, done, again)
  with_token(function()
    kopplo.http({url = BASE .. path, timeout = 20, max_body = 200000, headers = {Accept = "application/json", Authorization = "Bearer " .. token}}, function(res)
      local d = res.status == 200 and kopplo.json_decode(res.body)
      if type(d) == "table" and next(d) then return done(d) end
      if res.status == 401 and not again then
        token = nil
        return get(path, done, true)
      end
      if res.status == 429 then return stop("Zaptec asks us to wait", nil, 300) end
      stop("No contact with Zaptec: %s", res.error or res.status)
    end)
  end)
end
-- What the owner changes: sent, and read back a little later.
local poll
local function post(path, body)
  with_token(function()
    kopplo.http({url = BASE .. path, method = "POST", timeout = 20, body = body and kopplo.json_encode(body) or "",
      headers = {Accept = "application/json", ["Content-Type"] = "application/json", Authorization = "Bearer " .. token}}, function(res)
        if res.status < 200 or res.status > 299 then kopplo.log("Zaptec did not accept the change", res.error or res.status) end
        kopplo.after(5, function() poll() end)
      end)
  end)
end
local function controls(limit)
  local function current(key, name, field)
    kopplo.entity{key = key, name = name, type = "number", unit = "A", class = "current", min = 0, max = limit, step = 1,
      on_set = function(v) post("/api/chargers/" .. charger .. "/update", {[field] = math.floor(v + 0.5)}) end}
  end
  kopplo.entity{key = "charging", name = "Charging allowed", type = "switch",
    on_set = function(on) post("/api/chargers/" .. charger .. "/sendCommand/" .. (on and 507 or 506)) end}
  current("current_limit", "Highest current", "maxChargeCurrent")
  current("lowest_current", "Lowest current", "minChargeCurrent")
end
local function find(done)
  if charger then return done() end
  get("/api/chargers", function(d)
    local want = (kopplo.setting("charger") or ""):lower()
    for _, c in ipairs(d.Data or {}) do
      if not charger and (want == "" or tostring(c.Name):lower() == want or tostring(c.DeviceId):lower() == want) then charger = c.Id end
    end
    if not charger then return stop("No such charger in this account", nil, 600) end
    controls(32)
    done()
  end)
end

poll = function()
  if busy or not kopplo.now() or kopplo.now() < pause_until then return end
  busy = true
  find(function()
    get("/api/chargers/" .. charger .. "/state", function(list)
      local s = {}
      for _, x in ipairs(list) do s[x.StateId] = x.ValueAsString end
      local n = function(id) return tonumber(s[id]) end
      local online = s[-2]
      kopplo.update("online", online and (online == "1" or online:lower() == "true"))
      kopplo.update("status", STATUS[s[710]] or "Unknown")
      kopplo.update("power", n(513))
      kopplo.update("session_energy", n(553))
      kopplo.update("total_energy", tonumber((s[554] or ""):match('"RV"%s*:%s*([%d%.]+)')))      -- a signed meter value, OCMF
      kopplo.update("allowed_current", n(708))
      kopplo.update("charging", s[718] ~= "1")          -- final stop
      kopplo.update("current_limit", n(510) and math.min(32, n(510)))
      kopplo.update("lowest_current", n(511))
      for i = 1, 3 do
        kopplo.update("voltage_l" .. i, n(500 + i))
        kopplo.update("current_l" .. i, n(506 + i))
      end
      busy, failures = false, 0
      kopplo.status()
    end)
  end)
end
kopplo.after(2, poll)
kopplo.every(kopplo.setting("interval"), poll)
