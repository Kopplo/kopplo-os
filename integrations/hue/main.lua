local base = "http://" .. kopplo.setting("address"):gsub("%s", "") .. "/api"
local key, known, busy, fails, round = kopplo.kept("key"), {}, false, 0, 0
local poll

local function ask(path, method, body, done)
  kopplo.http({url = base .. path, method = method or "GET", timeout = 6, max_body = 131072, body = body and kopplo.json_encode(body)}, function(res)
    done(res.status == 200 and kopplo.json_decode(res.body) or nil, res)
  end)
end
local function put(id, device, name, value, extra)
  if value == nil then return end
  if not known[id] then
    known[id] = true
    extra.key, extra.name, extra.device = id, name, {id = id:match("^%a+%d+"), name = device.name, model = device.productname or device.modelid}
    kopplo.entity(extra)
  end
  kopplo.update(id, value)
end
local function light(n, state) ask("/" .. key .. "/lights/" .. n .. "/state", "PUT", state, function() poll() end) end

-- As the bridge has numbered them.
local function order(d)
  local keys = {}
  for n in pairs(d) do keys[#keys + 1] = n end
  table.sort(keys, function(a, b) return (tonumber(a) or 0) < (tonumber(b) or 0) end)
  return keys
end
local function lights(d)
  for _, n in ipairs(order(d)) do
    local l = d[n]
    local s = type(l) == "table" and l.state
    if type(s) == "table" then
      local id, there = "light" .. n, s.reachable ~= false
      if known[id] or there then
        put(id, l, "light", s.on == true and there, {type = "switch", on_set = function(v) light(n, {on = v}) end})
        if s.bri then
          put(id .. "_level", l, "brightness", math.floor(s.bri / 2.54 + 0.5), {type = "number", unit = "%", min = 1, max = 100, step = 1,
            on_set = function(v) light(n, {on = true, bri = math.max(1, math.floor(v * 2.54 + 0.5))}) end})
        end
      end
    end
  end
end
local function sensors(d)
  for _, n in ipairs(order(d)) do
    local x = d[n]
    local s, c = type(x) == "table" and x.state or {}, type(x) == "table" and x.config or {}
    if x.type == "ZLLTemperature" and s.temperature then put("sensor" .. n, x, "temperature", s.temperature / 100, {unit = "°C", class = "temperature"})
    elseif x.type == "ZLLPresence" then
      put("sensor" .. n, x, "motion", s.presence, {type = "binary_sensor", class = "motion"})
      put("sensor" .. n .. "_battery", x, "battery", c.battery, {unit = "%", class = "battery"})
    elseif x.type == "ZLLSwitch" then put("sensor" .. n .. "_battery", x, "battery", c.battery, {unit = "%", class = "battery"}) end
  end
end

local function pair()
  ask("", "POST", {devicetype = "kopplo_os#hub"}, function(d)
    busy = false
    local a = type(d) == "table" and type(d[1]) == "table" and d[1] or {}
    if type(a.success) == "table" and a.success.username then
      key = a.success.username:gsub("[^%w%-_]", "")
      kopplo.keep("key", key)
      kopplo.status()
      return poll()
    end
    kopplo.status(a.error and "Press the round button on the Hue Bridge now" or "The bridge does not answer")
  end)
end

poll = function()
  if busy then return end
  busy, round = true, round + 1
  if not key then return pair() end
  ask("/" .. key .. "/lights", nil, nil, function(d)
    if type(d) ~= "table" then
      busy, fails = false, fails + 1
      if fails >= 3 then kopplo.status("The bridge does not answer") end
      if fails == 3 then for id in pairs(known) do kopplo.update(id, nil) end end
      return
    end
    if d[1] and d[1].error then                             -- removed from the bridge: pair again
      busy, key = false, nil
      return kopplo.keep("key", nil)
    end
    fails = 0
    kopplo.status()
    lights(d)
    if round % 3 ~= 1 then busy = false return end
    ask("/" .. key .. "/sensors", nil, nil, function(x)
      busy = false
      if type(x) == "table" and not x[1] then sensors(x) end
    end)
  end)
end
kopplo.after(1, poll)
kopplo.every(kopplo.setting("interval"), poll)
