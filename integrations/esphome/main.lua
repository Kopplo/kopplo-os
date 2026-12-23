-- The native API of ESPHome. Kopplo OS does the frames, the encryption and the pings; what is left are
-- messages with a number and a content in Protocol Buffers, the field numbers are those of ESPHome's api.proto.
local devices, keys = {}, {}
for k in (kopplo.setting("keys") or ""):gmatch("[^,%s]+") do keys[#keys + 1] = k end
for a in kopplo.setting("addresses"):gmatch("[%d%.]+") do
  if #devices < 8 then
    local key = #keys == 1 and keys[1] or keys[#devices + 1]
    devices[#devices + 1] = {host = a, secret = key ~= "-" and key or nil, failures = 0, things = {}, known = {}}
  end
end

-- ------------------------------------------------ Protocol Buffers
-- Gives a table: field number = its last value. The fields in `lists` can come several times.
local function decode(s, lists)
  local d, at = {}, 1
  local function varint()
    local v, shift = 0, 0
    while true do
      local c = s:byte(at)
      if not c or shift > 63 then error("damaged message", 0) end
      at, v, shift = at + 1, v | (c & 127) << shift, shift + 7
      if c < 128 then return v end
    end
  end
  while at <= #s do
    local tag = varint()
    local field, kind, v = tag >> 3, tag & 7, nil
    if kind == 0 then v = varint()
    elseif kind == 5 then v, at = string.unpack("<I4", s, at)
    elseif kind == 1 then v, at = string.unpack("<I8", s, at)
    elseif kind == 2 then
      local n = varint()
      if n < 0 or at + n - 1 > #s then error("damaged message", 0) end
      v, at = s:sub(at, at + n - 1), at + n
    else error("damaged message", 0) end
    if lists and lists[field] then
      d[field] = d[field] or {}
      if kind == 2 and lists[field] == "numbers" then
        for i = 1, #v do table.insert(d[field], v:byte(i)) end      -- packed, all below 128
      else table.insert(d[field], v) end
    else d[field] = v end
  end
  return d
end
local function varint(v)
  local s = ""
  while v > 127 do s, v = s .. string.char(v & 127 | 128), v >> 7 end
  return s .. string.char(v)
end
-- {{field, kind, value}, ...}, kind: "fixed", "float", "text", "number" or "bool"
local function encode(list)
  local s = {}
  for _, f in ipairs(list) do
    local n, kind, v = f[1], f[2], f[3]
    if kind == "fixed" then s[#s + 1] = varint(n << 3 | 5) .. string.pack("<I4", v)
    elseif kind == "float" then s[#s + 1] = varint(n << 3 | 5) .. string.pack("<f", v)
    elseif kind == "text" then s[#s + 1] = varint(n << 3 | 2) .. varint(#v) .. v
    elseif kind == "bool" then if v then s[#s + 1] = varint(n << 3) .. "\1" end      -- false is left out
    else s[#s + 1] = varint(n << 3) .. varint(v) end
  end
  return table.concat(s)
end
-- Numbers travel with 32 bits: 21.3 arrives as 21.299999. nil when there is no value.
local function real(v, decimals)
  if not v then return 0 end                            -- zero is left out of a message
  local x = string.unpack("<f", string.pack("<I4", v))
  if x ~= x or x == math.huge or x == -math.huge then return nil end
  if decimals then return tonumber(string.format("%." .. math.min(6, decimals) .. "f", x)) end
  return tonumber(string.format("%.6g", x))
end
local function text(v) return v ~= "" and v or nil end

local function report()
  for _, d in ipairs(devices) do
    if d.problem then return kopplo.status("%s: %s", d.name or d.host, d.problem) end
  end
  kopplo.status()
end

-- ------------------------------------------------ what there is
-- The key of a value: the device, and ESPHome's own id. Long ones are cut, with a number that keeps them apart.
local function key_of(d, e, part)
  local id = (text(e[1]) or e[3] or "value"):lower():gsub("[^%w]", "_")
  local sum = 0
  for i = 1, #id do sum = (sum * 31 + id:byte(i)) & 0xFFF end
  if (e.sub or 0) > 0 then id = id .. "_" .. e.sub end
  if part then id = id .. "_" .. part end
  local room = 31 - #d.key
  if #id > room then id = id:sub(1, room - 4) .. string.format("_%03x", sum) end
  return d.key .. "_" .. id
end
local function thing(d, e, part, about)
  local key = key_of(d, e, part and part:lower():gsub(" ", "_"))
  if not d.known[key] then
    if d.count >= 60 then return nil end                -- a hub with little memory cannot take everything
    d.count, d.known[key] = d.count + 1, true
    about.key = key
    about.name = (text(e[3]) or d.name) .. (part and " " .. part:lower() or "")
    local sub = e.sub and d.parts[e.sub]
    about.device = sub and {id = d.key .. "_" .. e.sub, name = sub, model = d.model} or {id = d.key, name = d.name, model = d.model}
    kopplo.entity(about)
  end
  return key
end
local function tell(d, type, e, list)
  table.insert(list, 1, {1, "fixed", e[2]})
  if (e.sub or 0) > 0 then list[#list + 1] = {e.sub_field, "number", e.sub} end
  if not d.link or not kopplo.send(d.link, encode(list), type) then kopplo.log("could not be changed, there is no connection", d.name) end
end

local MODE = {[0] = "Off", "Heat or cool", "Cool", "Heat", "Fan only", "Dry", "Automatic"}
local function index(list, value) for i, v in pairs(list) do if v == value then return i end end end

-- For each kind: the message that describes it, the one with its state, where "off by default" and the number of the
-- part of the device are, how it is declared, and what is shown of a state.
local KINDS = {
  {list = 12, state = 21, hidden = 7, sub = 10, missing = 3, declare = function(d, e)
    e.k = thing(d, e, nil, {type = "binary_sensor", class = text(e[5])})
  end, show = function(e, s) kopplo.update(e.k, s[2] == 1) end},
  {list = 13, state = 22, hidden = 9, sub = 13, declare = function(d, e)
    local options = e[12] == 1 and {"Open", "Close", "Stop"} or {"Open", "Close"}
    e.sub_field = 9
    e.k = thing(d, e, nil, {type = "select", options = options, on_set = function(v)
      if v == "Stop" then return tell(d, 30, e, {{8, "bool", true}}) end
      tell(d, 30, e, {{4, "bool", true}, {5, "float", v == "Open" and 1 or 0}})
    end})
    if e[6] == 1 then
      e.level = thing(d, e, "Position", {type = "number", unit = "%", min = 0, max = 100, step = 1, on_set = function(v)
        tell(d, 30, e, {{4, "bool", true}, {5, "float", v / 100}})
      end})
    end
  end, show = function(e, s)
    local at = real(s[3])
    kopplo.update(e.k, at == 0 and "Close" or "Open")
    if e.level then kopplo.update(e.level, at and math.floor(at * 100 + 0.5)) end
  end},
  {list = 14, state = 23, hidden = 9, sub = 13, declare = function(d, e)
    e.sub_field = 14
    e.k = thing(d, e, nil, {type = "switch", on_set = function(on) tell(d, 31, e, {{2, "bool", true}, {3, "bool", on}}) end})
    if e[6] == 1 and (e[8] or 0) > 1 then
      e.level = thing(d, e, "Speed", {type = "number", min = 1, max = e[8], step = 1, on_set = function(v)
        tell(d, 31, e, {{2, "bool", true}, {3, "bool", true}, {10, "bool", true}, {11, "number", math.floor(v)}})
      end})
    end
  end, show = function(e, s)
    kopplo.update(e.k, s[2] == 1)
    if e.level then kopplo.update(e.level, math.max(1, s[6] or 1)) end
  end},
  {list = 15, state = 24, hidden = 13, sub = 16, lists = {[12] = "numbers", [11] = "texts"}, declare = function(d, e)
    e.sub_field = 28
    e.k = thing(d, e, nil, {type = "switch", on_set = function(on) tell(d, 32, e, {{2, "bool", true}, {3, "bool", on}}) end})
    local bright = e[5] == 1
    for _, m in ipairs(e[12] or {}) do bright = bright or m & 2 > 0 end
    if bright then
      e.level = thing(d, e, "Brightness", {type = "number", unit = "%", min = 1, max = 100, step = 1, on_set = function(v)
        tell(d, 32, e, {{2, "bool", true}, {3, "bool", true}, {4, "bool", true}, {5, "float", v / 100}})
      end})
    end
  end, show = function(e, s)
    kopplo.update(e.k, s[2] == 1)
    if e.level then kopplo.update(e.level, math.max(1, math.floor((real(s[3]) or 0) * 100 + 0.5))) end
  end},
  {list = 16, state = 25, hidden = 12, sub = 14, missing = 3, declare = function(d, e)
    e.k = thing(d, e, nil, {unit = text(e[6]), class = text(e[9])})
  end, show = function(e, s) kopplo.update(e.k, real(s[2], e[7] or 0)) end},
  {list = 17, state = 26, hidden = 7, sub = 10, missing = 4, declare = function(d, e)
    e.sub_field = 3
    e.k = thing(d, e, nil, {type = "switch", on_set = function(on) tell(d, 33, e, {{2, "bool", on}}) end})
  end, show = function(e, s) kopplo.update(e.k, s[2] == 1) end},
  {list = 18, state = 27, hidden = 6, sub = 9, missing = 3, declare = function(d, e)
    e.k = thing(d, e, nil, {class = text(e[8])})
  end, show = function(e, s) kopplo.update(e.k, (s[2] or ""):sub(1, 200)) end},
  {list = 46, state = 47, hidden = 18, sub = 26, missing = 17, lists = {[7] = "numbers", [13] = "numbers", [14] = "numbers", [15] = "texts", [16] = "numbers", [17] = "texts"}, declare = function(d, e)
    e.sub_field = 24
    if e[5] == 1 then e.now = thing(d, e, "Temperature", {unit = "°C", class = "temperature"}) end
    local low, high = real(e[8]), real(e[9])
    if e[6] ~= 1 and low and high and high > low then
      e.target = thing(d, e, "Set to", {type = "number", unit = "°C", class = "temperature", min = low, max = high, step = math.max(0.1, real(e[10]) or 0.5), on_set = function(v)
        tell(d, 48, e, {{4, "bool", true}, {5, "float", v}})
      end})
    end
    local options = {}
    for _, m in ipairs(e[7] or {}) do options[#options + 1] = MODE[m] end
    if #options > 0 then
      e.k = thing(d, e, "Mode", {type = "select", options = options, on_set = function(v)
        tell(d, 48, e, {{2, "bool", true}, {3, "number", index(MODE, v)}})
      end})
    end
  end, show = function(e, s)
    if e.now then kopplo.update(e.now, real(s[3])) end
    if e.target then kopplo.update(e.target, real(s[4])) end
    if e.k then kopplo.update(e.k, MODE[s[2] or 0]) end
  end},
  {list = 49, state = 50, hidden = 9, sub = 14, missing = 3, declare = function(d, e)
    e.sub_field = 3
    local low, high = real(e[6]), real(e[7])
    if not low or not high or high <= low then return end
    e.k = thing(d, e, nil, {type = "number", unit = text(e[11]), class = text(e[13]), min = low, max = high, step = real(e[8]) or 1, on_set = function(v)
      tell(d, 51, e, {{2, "float", v}})
    end})
  end, show = function(e, s) kopplo.update(e.k, real(s[2])) end},
  {list = 52, state = 53, hidden = 7, sub = 9, missing = 3, lists = {[6] = "texts"}, declare = function(d, e)
    e.sub_field = 3
    if not e[6] then return end
    e.k = thing(d, e, nil, {type = "select", options = e[6], on_set = function(v) tell(d, 54, e, {{2, "text", v}}) end})
  end, show = function(e, s) kopplo.update(e.k, s[2]) end},
  {list = 61, hidden = 6, sub = 9, declare = function(d, e)
    e.sub_field = 2
    e.k = thing(d, e, nil, {type = "button", on_set = function() tell(d, 62, e, {}) end})
  end},
}
local BY_LIST, BY_STATE = {}, {}
for _, k in ipairs(KINDS) do
  BY_LIST[k.list] = k
  if k.state then BY_STATE[k.state] = k end
end

local function gone(e)
  for _, k in ipairs{"k", "level", "now", "target"} do if e[k] then kopplo.update(e[k], nil) end end
end
local function show(e, s)
  if e.kind.missing and s[e.kind.missing] == 1 then return gone(e) end
  if e.k or e.now or e.target then e.kind.show(e, s) end
end
-- Some devices tell a value many times a second. Once a second is enough for a home.
local function calm(e, s)
  local now = kopplo.now()
  if e.kind.state ~= 25 or not now or e.at ~= now then
    e.at = now
    return show(e, s)
  end
  if not e.next then kopplo.after(1, function() local n = e.next e.next = nil if n then show(e, n) end end) end
  e.next = s
end

-- ------------------------------------------------ the conversation
local open
local function failed(d, why)
  if d.link then kopplo.disconnect(d.link) d.link = nil end
  if d.waits then kopplo.cancel(d.waits) d.waits = nil end
  d.failures = d.failures + 1
  if d.failures >= 2 or not d.key then
    d.problem = why
    report()
  end
  if d.failures == 2 then for _, e in pairs(d.things) do gone(e) end end
  kopplo.after(math.min(300, 5 * 2 ^ math.min(6, d.failures)), function() open(d) end)
end

local function message(d, type, data)
  if BY_STATE[type] then
    local s = decode(data)
    local e = d.things[s[1]]
    if e then calm(e, s) end
  elseif BY_LIST[type] then
    local kind = BY_LIST[type]
    local e = decode(data, kind.lists)
    if e[kind.hidden] == 1 or not e[2] then return end
    e.kind, e.sub = kind, e[kind.sub]
    d.things[e[2]] = e
    kind.declare(d, e)
  elseif type == 2 then                                 -- its greeting
    kopplo.send(d.link, "", 3)
    kopplo.send(d.link, "", 9)
  elseif type == 4 then
    if decode(data)[1] == 1 then failed(d, "it asks for a password. Use an encryption key instead") end
  elseif type == 10 then                                -- who it is
    local a = decode(data, {[20] = "texts", [21] = "texts", [25] = "texts"})
    local mac = (a[3] or ""):lower():gsub("[^%x]", "")
    if #mac < 6 then return failed(d, "unexpected answer") end
    d.key = "e" .. mac:sub(-6)
    d.name = text(a[13]) or text(a[2]) or d.host
    d.model = text(a[6])
    d.parts, d.count, d.things = {}, d.count or 0, {}
    for _, x in ipairs(a[20] or {}) do
      local part = decode(x)
      if part[1] then d.parts[part[1]] = text(part[2]) end
    end
    kopplo.send(d.link, "", 11)
  elseif type == 19 then                                -- that was all
    d.failures, d.problem = 0, nil
    report()
    kopplo.send(d.link, "", 20)
  elseif type == 36 then                                -- it has no clock of its own
    local now = kopplo.now()
    if now then kopplo.send(d.link, encode{{1, "fixed", now}}, 37) end
  end
end

open = function(d)
  d.link = kopplo.connect({host = d.host, esphome = true, key = d.secret}, function(event, data, type)
    if event == "open" then
      d.waits = kopplo.after(20, function() d.waits = nil failed(d, "no answer") end)
      kopplo.send(d.link, encode{{1, "text", "Kopplo OS"}, {2, "number", 1}, {3, "number", 10}}, 1)
    elseif event == "closed" then
      d.link = nil
      failed(d, data)
    else
      local ok, why = pcall(message, d, type, data)
      if type == 19 and d.waits then kopplo.cancel(d.waits) d.waits = nil end
      if not ok then kopplo.log(d.host, why) end
    end
  end)
end

if #devices == 0 then kopplo.status("Write the addresses like 192.168.1.20, with commas between them") end
for i, d in ipairs(devices) do
  kopplo.after(i, function() open(d) end)
end
