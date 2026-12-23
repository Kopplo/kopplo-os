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
local MODE = {["0"] = "Automatic", ["1"] = "Automatic", ["7"] = "Automatic", ["2"] = "Drying", ["3"] = "Cooling", ["4"] = "Heating", ["6"] = "Fan"}
local function report()
  for _, d in ipairs(devices) do if d.fails >= 3 then return kopplo.status("%s does not answer, or has a newer adapter that is not supported yet", d.host) end end
  kopplo.status()
end
local function put(d, part, name, value, unit, class)
  local key = d.key .. "_" .. part
  if value == nil and not known[key] then return end
  if not known[key] then
    known[key] = d
    kopplo.entity{key = key, name = d.name .. ", " .. name, unit = unit, class = class, type = type(value) == "boolean" and "binary_sensor" or nil}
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
local function poll(d)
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
      put(d, "on", "on", c.pow == "1")
      put(d, "mode", "mode", c.pow == "1" and MODE[c.mode] or "Off")
      put(d, "target", "set temperature", tonumber(c.stemp), "°C", "temperature")
      report()
    end)
  end)
end
local function all() for _, d in ipairs(devices) do poll(d) end end
if #devices == 0 then kopplo.status("Write the addresses like 192.168.1.20, with commas between them") end
kopplo.after(1, all)
kopplo.every(kopplo.setting("interval"), all)
