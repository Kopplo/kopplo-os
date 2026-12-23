local devices, known = {}, {}
for a in kopplo.setting("addresses"):gmatch("[%d%.]+") do
  if #devices < 6 then devices[#devices + 1] = {host = a, fails = 0} end
end
-- "ret=OK,htemp=21.0,otemp=-3.0" as a table
local function parts(res)
  local d = {}
  if res.status ~= 200 then return end
  for k, v in res.body:gmatch("([%w_]+)=([^,]*)") do d[k] = v end
  return d.ret == "OK" and d or nil
end
local MODES, FANS = {{"0", "Automatic"}, {"4", "Heating"}, {"3", "Cooling"}, {"2", "Drying"}, {"6", "Fan"}}, {{"A", "Automatic"}, {"B", "Silent"}, {"3", "1"}, {"4", "2"}, {"5", "3"}, {"6", "4"}, {"7", "5"}}
local function words(list) local w = {} for i, x in ipairs(list) do w[i] = x[2] end return w end
local function code(list, word) for _, x in ipairs(list) do if x[2] == word then return x[1] end end end
local function word(list, c) for _, x in ipairs(list) do if x[1] == c then return x[2] end end end
local MODE = {["0"] = "Automatic", ["1"] = "Automatic", ["7"] = "Automatic", ["2"] = "Drying", ["3"] = "Cooling", ["4"] = "Heating", ["6"] = "Fan"}
local function report()
  for _, d in ipairs(devices) do if d.fails >= 3 then return kopplo.status("%s does not answer, or has a newer adapter that is not supported yet", d.host) end end
  kopplo.status()
end
local poll
-- The unit wants all of it back with the change in it.
local function change(d, what, value)
  local c = d.control
  if not c then return end
  c[what] = value
  if what == "mode" then                                -- it remembers a temperature for each mode
    c.stemp, c.shum = c["dt" .. value] or c.stemp, c["dh" .. value] or c.shum
  end
  local q = "pow=" .. (c.pow or "0") .. "&mode=" .. (c.mode or "0") .. "&stemp=" .. (c.stemp or "") .. "&shum=" .. (c.shum or "0")
  if c.f_rate then q = q .. "&f_rate=" .. c.f_rate end
  if c.f_dir then q = q .. "&f_dir=" .. c.f_dir end
  kopplo.http({url = "http://" .. d.host .. "/aircon/set_control_info?" .. q, timeout = 8, max_body = 4096}, function(res)
    if not parts(res) then kopplo.log(d.name .. " did not accept the change", res.error or res.status) end
    kopplo.after(2, function() poll(d) end)
  end)
end
local function put(d, part, name, value, unit, class, extra)
  local key = d.key .. "_" .. part
  if value == nil and not known[key] then return end
  if not known[key] then
    known[key] = d
    local e = extra or {}
    e.key, e.name, e.unit, e.class, e.device = key, name, unit, class, {id = d.key, name = d.name}
    kopplo.entity(e)
  end
  kopplo.update(key, value)
end
local function ask(d, path, done)
  kopplo.http({url = "http://" .. d.host .. "/" .. path, timeout = 8, max_body = 4096}, function(res)
    local x = parts(res)
    if x then return done(x) end
    d.busy, d.fails = false, d.fails + 1
    if d.fails == 3 then for key, owner in pairs(known) do if owner == d then kopplo.update(key, nil) end end end
    report()
  end)
end
poll = function(d)
  if d.busy then return end
  d.busy = true
  if not d.key then
    return ask(d, "common/basic_info", function(x)
      d.key = "d" .. (x.mac or d.host:gsub("%.", "")):lower():sub(-6)
      d.name = (x.name or ""):gsub("%%(%x%x)", function(h) return string.char(tonumber(h, 16)) end)
      if d.name == "" then d.name = "Daikin" end
      d.busy = false
      poll(d)
    end)
  end
  ask(d, "aircon/get_sensor_info", function(s)
    ask(d, "aircon/get_control_info", function(c)
      d.busy, d.fails = false, 0
      put(d, "indoor", "indoor temperature", tonumber(s.htemp), "°C", "temperature")
      put(d, "outdoor", "outdoor temperature", tonumber(s.otemp), "°C", "temperature")
      put(d, "humidity", "indoor humidity", tonumber(s.hhum), "%", "humidity")
      put(d, "compressor", "compressor", tonumber(s.cmpfreq), "Hz", "frequency")
      d.control = c
      put(d, "on", "on", c.pow == "1", nil, nil, {type = "switch", on_set = function(on) change(d, "pow", on and "1" or "0") end})
      put(d, "mode", "mode", MODE[c.mode], nil, nil, {type = "select", options = words(MODES), on_set = function(v) change(d, "mode", code(MODES, v)) end})
      put(d, "target", "set temperature", tonumber(c.stemp), "°C", "temperature", {type = "number", min = 10, max = 32, step = 0.5,
        on_set = function(v) change(d, "stemp", string.format("%.1f", v)) end})
      put(d, "fan", "fan", word(FANS, c.f_rate), nil, nil, {type = "select", options = words(FANS), on_set = function(v) change(d, "f_rate", code(FANS, v)) end})
      report()
    end)
  end)
end
local function all() for _, d in ipairs(devices) do poll(d) end end
if #devices == 0 then kopplo.status("Write the addresses like 192.168.1.20, with commas between them") end
kopplo.after(1, all)
kopplo.every(kopplo.setting("interval"), all)
