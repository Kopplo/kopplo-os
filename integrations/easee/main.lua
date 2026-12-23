local BASE = "https://api.easee.com"
local token, refresh, expires = nil, nil, 0
local charger, site, equalizer
local pause_until, busy, failures = 0, false, 0

local function sensor(key, name, unit, class) kopplo.entity{key = key, name = name, unit = unit, class = class} end
sensor("status", "Charger status")
sensor("power", "Charging power", "W", "power")
sensor("session_energy", "Energy this time", "kWh", "energy")
sensor("total_energy", "Energy in total", "kWh", "energy")
sensor("allowed_current", "Allowed current", "A", "current")
sensor("limit_reason", "What limits the charging")
for i = 1, 3 do sensor("current_l" .. i, "Charging current, phase " .. i, "A", "current") end
kopplo.entity{key = "online", name = "Charger online", type = "binary_sensor", class = "connectivity"}

local STATUS = {[0] = "Offline", "No car connected", "Waiting", "Charging", "Completed", "Error", "Ready to charge", "Awaiting authorisation",
  [102] = "Offline", [103] = "Awaiting load balancing", [104] = "Awaiting authorisation", [105] = "Awaiting smart start", [106] = "Awaiting schedule", [108] = "Paused by the Equalizer"}
local REASON = {[0] = "Nothing", [5] = "Waiting in queue", [6] = "The car is full", [10] = "The Equalizer", [28] = "The Equalizer", [29] = "Load balancing",
  [50] = "The car", [53] = "The charger is turned off", [54] = "Waiting for schedule or authorisation", [55] = "Waiting for schedule or authorisation",
  [56] = "Fault in the charger", [75] = "The cable", [76] = "The schedule", [79] = "The car", [81] = "The car"}
for _, n in ipairs{1, 2, 26, 27} do REASON[n] = "The circuit" end
for _, n in ipairs{4, 25} do REASON[n] = "The main fuse" end
for _, n in ipairs{51, 52, 77, 78} do REASON[n] = "The charger's own limit" end

local function stop(text, value, seconds)
  busy, failures = false, failures + 1
  pause_until = kopplo.now() + (seconds or math.min(900, 60 * failures))
  if seconds or failures >= 3 then
    for _, k in ipairs{"status", "power", "allowed_current", "online"} do kopplo.update(k, nil) end
    kopplo.status(text, value)
  end
end

local function call(method, path, body, done)
  kopplo.http({url = BASE .. path, method = method, timeout = 20, max_body = 200000, body = body and kopplo.json_encode(body),
    headers = {Accept = "application/json", ["Content-Type"] = "application/json;charset=UTF-8", Authorization = token and "Bearer " .. token or nil}}, function(res)
      done(res, res.status == 200 and kopplo.json_decode(res.body) or nil)
    end)
end

local function got_token(d, done)
  token, refresh = d.accessToken, d.refreshToken
  expires = kopplo.now() + math.max(60, (tonumber(d.expiresIn) or 3600) - 120)
  done()
end
local function log_in(done)
  token = nil
  call("POST", "/api/accounts/login", {userName = kopplo.setting("user"), password = kopplo.setting("password")}, function(res, d)
    if d and d.accessToken then return got_token(d, done) end
    if res.status == 429 then return stop("Easee asks us to wait", nil, 900) end
    if res.status >= 400 and res.status < 404 then return stop("Easee does not accept the login. Check the e-mail or phone number and the password.", nil, 600) end
    stop("No contact with Easee: %s", res.error or res.status)
  end)
end
local function with_token(done)
  if token and kopplo.now() < expires then return done() end
  if not refresh then return log_in(done) end
  local body = {accessToken = token, refreshToken = refresh}
  token, refresh = nil, nil
  call("POST", "/api/accounts/refresh_token", body, function(_, d)
    if d and d.accessToken then got_token(d, done) else log_in(done) end
  end)
end
local function get(path, done, again)
  with_token(function()
    call("GET", path, nil, function(res, d)
      if type(d) == "table" then return done(d) end
      if res.status == 401 and not again then
        token, refresh = nil, nil
        return get(path, done, true)
      end
      if res.status == 429 then return stop("Easee asks us to wait", nil, 300) end
      stop("No contact with Easee: %s", res.error or res.status)
    end)
  end)
end

-- What the owner changes: sent, and read back a little later.
local poll
local config_at = 0
local function change(path, body)
  return function(value)
    with_token(function()
      call("POST", "/api/chargers/" .. charger .. path(value), body and body(value) or {}, function(res)
        if res.status < 200 or res.status > 299 then kopplo.log("Easee did not accept the change", res.error or res.status) end
        kopplo.after(5, function() poll() end)
      end)
    end)
  end
end
local function settings() return "/settings" end
local function controls()
  kopplo.entity{key = "charging", name = "Charging allowed", type = "switch", on_set = change(function(on) return on and "/commands/resume_charging" or "/commands/pause_charging" end)}
  kopplo.entity{key = "current_limit", name = "Highest current", type = "number", unit = "A", class = "current", min = 0, max = 32, step = 1,
    on_set = change(function() return "/commands/set_dynamic_charger_current" end, function(v) return {amps = math.floor(v + 0.5), minutes = 0} end)}
  kopplo.entity{key = "smart_charging", name = "Smart charging", type = "switch", on_set = change(settings, function(on) return {smartCharging = on} end)}
  kopplo.entity{key = "cable_lock", name = "Cable always locked", type = "switch", on_set = change(function() return "/commands/lock_state" end, function(on) return {state = on} end)}
  kopplo.entity{key = "enabled", name = "Charger in use", type = "switch", on_set = change(function() config_at = 0 return "/settings" end, function(on) return {enabled = on} end)}
end

-- Which charger, and on which site is it? Asked once.
local function find(done)
  if charger then return done() end
  get("/api/chargers", function(list)
    local want, id = (kopplo.setting("charger") or ""):upper():match("^%s*(.-)%s*$"), nil
    for _, c in ipairs(list) do
      if not id and (want == "" or tostring(c.id):upper() == want) then id = c.id end
    end
    if not id then return stop("No such charger in this account", nil, 600) end
    get("/api/sites", function(sites)
      local function look(i)
        if not sites[i] then return stop("No such charger in this account", nil, 600) end
        get("/api/sites/" .. sites[i].id .. "?detailed=true", function(s)
          for _, circuit in ipairs(s.circuits or {}) do
            for _, c in ipairs(circuit.chargers or {}) do
              if c.id == id then
                charger, site = id, s.id
                controls()
                equalizer = s.equalizers and s.equalizers[1] and s.equalizers[1].id
                if equalizer then
                  sensor("grid_power", "Power from the grid (minus: sold)", "W", "power")
                  sensor("bought_total", "Bought from the grid in total", "kWh", "energy")
                  sensor("sold_total", "Sold to the grid in total", "kWh", "energy")
                  for n = 1, 3 do sensor("grid_current_l" .. n, "House current, phase " .. n, "A", "current") end
                end
                return done()
              end
            end
          end
          look(i + 1)
        end)
      end
      look(1)
    end)
  end)
end

local function finish()
  busy, failures = false, 0
  kopplo.status()
end
local function read_config(done)                        -- seldom changes
  if kopplo.now() < config_at then return done() end
  get("/api/chargers/" .. charger .. "/config", function(d)
    config_at = kopplo.now() + 600
    kopplo.update("enabled", d.isEnabled)
    done()
  end)
end
local function read_equalizer()
  if not equalizer then return finish() end
  get("/state/" .. equalizer .. "/observations?ids=31,32,33,40,41,45,46", function(d)
    local o = {}
    for _, x in ipairs(d.observations or d) do o[x.id or x.observationId] = tonumber(x.value) end
    kopplo.update("grid_power", o[40] and math.floor((o[40] - (o[41] or 0)) * 1000 + 0.5))
    kopplo.update("bought_total", o[45])
    kopplo.update("sold_total", o[46])
    for n = 1, 3 do kopplo.update("grid_current_l" .. n, o[30 + n]) end
    finish()
  end)
end

poll = function()
  if busy or not kopplo.now() or kopplo.now() < pause_until then return end
  busy = true
  find(function()
    get("/api/sites/" .. site .. "/state", function(d)
      local s
      for _, circuit in ipairs(d.circuitStates or {}) do
        for _, c in ipairs(circuit.chargerStates or {}) do if c.chargerID == charger then s = c.chargerState end end
      end
      if not s then return stop("Easee gives no values for the charger") end
      local online = s.isOnline
      if online == nil then online = s.connectedToCloud end
      kopplo.update("online", online)
      kopplo.update("status", STATUS[s.chargerOpMode] or "Unknown")
      kopplo.update("power", s.totalPower and math.floor(s.totalPower * 1000 + 0.5))
      kopplo.update("session_energy", s.sessionEnergy)
      kopplo.update("total_energy", s.lifetimeEnergy)
      kopplo.update("allowed_current", s.outputCurrent)
      kopplo.update("limit_reason", REASON[s.reasonForNoCurrent or 0] or "Something else")
      for n = 1, 3 do kopplo.update("current_l" .. n, s["inCurrentT" .. (n + 2)]) end
      kopplo.update("current_limit", s.dynamicChargerCurrent and math.min(32, s.dynamicChargerCurrent))
      kopplo.update("charging", s.dynamicChargerCurrent and s.dynamicChargerCurrent > 0)
      kopplo.update("smart_charging", s.smartCharging)
      kopplo.update("cable_lock", s.lockCablePermanently)
      read_config(read_equalizer)
    end)
  end)
end
kopplo.after(2, poll)
kopplo.every(kopplo.setting("interval"), poll)
