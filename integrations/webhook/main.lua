-- {"temperature": 21.5} or ?temperature=21.5 becomes a value. With "device": "Garage" it belongs to that device.
local MAX = 60
local known, count = {}, 0
local UNITS = {temperature = {"°C", "temperature"}, humidity = {"%", "humidity"}, power = {"W", "power"}, energy = {"kWh", "energy"}, battery = {"%", "battery"}, voltage = {"V", "voltage"}, current = {"A", "current"}, pressure = {"hPa", "pressure"}}
local BOOL = {["true"] = true, ["on"] = true, ["false"] = false, ["off"] = false}

local function id_of(s) return (s:lower():gsub("[^%w]", "_")) end
local function declare(key, name, device, kind)
  local u = kind == "n" and UNITS[name:lower()] or {}
  kopplo.entity{key = key, name = name, device = {id = "w_" .. id_of(device), name = device}, type = kind == "b" and "binary_sensor" or "sensor", unit = u[1], class = u[2]}
  known[key] = {name = name, device = device, kind = kind}
  count = count + 1
end
local function remember()                               -- so that automations find their values after a restart
  local list = {}
  for key, k in pairs(known) do list[#list + 1] = {key, k.name, k.device, k.kind} end
  local ok, why = pcall(kopplo.keep, "known", kopplo.json_encode(list))
  if not ok then kopplo.log(why) end
end
for _, k in ipairs(kopplo.json_decode(kopplo.kept("known") or "[]") or {}) do pcall(declare, table.unpack(k)) end

local function plain(s) return (s:gsub("+", " "):gsub("%%(%x%x)", function(h) return string.char(tonumber(h, 16)) end)) end
local function take(device, name, v, now)
  if type(v) == "string" then
    if BOOL[v:lower()] ~= nil then v = BOOL[v:lower()] else v = tonumber(v) or v:sub(1, 200) end
  end
  if type(v) ~= "number" and type(v) ~= "boolean" and type(v) ~= "string" then return false end
  local key = (id_of(device):sub(1, 14) .. "_" .. id_of(name)):sub(1, 31)
  if not key:match("^%l") then key = ("x" .. key):sub(1, 31) end
  local new = not known[key]
  if new then
    if count >= MAX then kopplo.status("There is room for %s values", tostring(MAX)) return false end
    declare(key, name:sub(1, 40), device:sub(1, 40), type(v) == "boolean" and "b" or type(v) == "number" and "n" or "t")
  end
  if known[key].kind == "b" and type(v) == "number" then v = v ~= 0 end
  known[key].at = now
  kopplo.update(key, v)
  return new
end

kopplo.webhook(function(body, query)
  local values, device = {}, nil
  for k, v in query:gmatch("([^&=]+)=([^&]*)") do values[plain(k)] = plain(v) end
  local d = body ~= "" and kopplo.json_decode(body)
  if type(d) == "table" then
    local function flat(o, before, depth)
      for k, v in pairs(o) do
        local name = before .. tostring(k)
        if type(v) == "table" then if depth < 3 then flat(v, name .. " ", depth + 1) end else values[name] = v end
      end
    end
    flat(d, "", 0)
  elseif body ~= "" then for k, v in body:gmatch("([^&=%s]+)=([^&]*)") do values[plain(k)] = plain(v) end end
  device = values.device and tostring(values.device) or "Webhook"
  if device == "" then device = "Webhook" end
  values.device = nil
  local now, new = kopplo.now(), false
  for k, v in pairs(values) do new = take(device, k, v, now) or new end
  -- The same values once more are news, too: this one always changes.
  local calls = known[(id_of(device):sub(1, 14) .. "_calls"):sub(1, 31)]
  local n = (calls and calls.n or 0) + 1
  new = take(device, "Calls", n, now) or new
  calls = known[(id_of(device):sub(1, 14) .. "_calls"):sub(1, 31)]
  if calls then calls.n = n end
  if new then remember() end
end)

local limit = (kopplo.setting("minutes") or 0) * 60
if limit > 0 then
  kopplo.every(30, function()
    local now = kopplo.now()
    for key, k in pairs(known) do if now and k.at and now - k.at > limit then k.at = nil kopplo.update(key, nil) end end
  end)
end
