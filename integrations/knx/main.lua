-- KNXnet/IP tunnelling: one connection to the interface, in which telegrams of the bus travel. Every telegram is
-- numbered and acknowledged. The kinds of values are KNX's own "datapoint types".
local function f16(d)                                   -- a sign, four bits of exponent, eleven of value: hundredths
  local v = string.unpack(">I2", d)
  if v == 0x7FFF then return nil end
  local m = v & 0x7FF
  if v & 0x8000 > 0 then m = m - 2048 end
  return m * (1 << (v >> 11 & 15)) / 100
end
local function to_f16(x)
  local m, e = math.floor(x * 100 + 0.5), 0
  while m > 2047 or m < -2048 do m, e = m >= 0 and m // 2 or -(-m // 2), e + 1 end
  return string.pack(">I2", (m < 0 and 0x8000 or 0) | e << 11 | m & 0x7FF)
end
local function float(d) local v = string.unpack(">f", d) return v == v and tonumber(string.format("%.6g", v)) or nil end
local function whole(d) return (string.unpack(">i4", d)) end
local function byte(d) return math.floor(d:byte() * 100 / 255 + 0.5) end
local KINDS = {
  switch = {1, function(d) return d:byte() & 1 == 1 end, function(v) return v and 1 or 0 end, {type = "switch"}},
  on = {1, function(d) return d:byte() & 1 == 1 end, nil, {type = "binary_sensor"}},
  blind = {1, function(d) return d:byte() & 1 == 1 and "Close" or "Open" end, function(v) return v == "Close" and 1 or 0 end, {type = "select", options = {"Open", "Close"}}},
  dim = {1, byte, function(v) return string.char(math.floor(v * 255 / 100 + 0.5)) end, {type = "number", unit = "%", min = 0, max = 100, step = 1}},
  percent = {1, byte, nil, {unit = "%"}},
  temperature = {2, f16, nil, {unit = "°C", class = "temperature"}},
  setpoint = {2, f16, to_f16, {type = "number", unit = "°C", class = "temperature", min = 5, max = 35, step = 0.5}},
  humidity = {2, f16, nil, {unit = "%", class = "humidity"}},
  lux = {2, f16, nil, {unit = "lx", class = "illuminance"}},
  wind = {2, f16, nil, {unit = "m/s", class = "wind_speed"}},
  power = {4, float, nil, {unit = "W", class = "power"}},
  current = {4, float, nil, {unit = "A", class = "current"}},
  voltage = {4, float, nil, {unit = "V", class = "voltage"}},
  energy = {4, function(d) return whole(d) / 1000 end, nil, {unit = "kWh", class = "energy"}},
  energy_kwh = {4, whole, nil, {unit = "kWh", class = "energy"}},
  count = {4, function(d) return (string.unpack(">I4", d)) end, nil, {}},
}
local function group(s)
  local a, b, c = s:match("^(%d+)/(%d+)/(%d+)$")
  if a and tonumber(a) < 32 and tonumber(b) < 8 and tonumber(c) < 256 then return tonumber(a) << 11 | tonumber(b) << 8 | tonumber(c) end
end

local link, channel, open, queue, waiting = nil, nil, nil, {}, nil
local out, into, failures, alive, asked = 0, nil, 0, 0, false
local values, by_group, wrong = {}, {}, nil

local HERE = "\8\1\0\0\0\0\0\0"                         -- "answer to where this came from"
local function packet(service, body) return link and kopplo.send(link, "\6\16" .. string.pack(">I2I2", service, #body + 6) .. body) end
local failed
local function next_telegram()
  if waiting or not channel or #queue == 0 then return end
  waiting = {cemi = table.remove(queue, 1), tries = 0}
  local function try()
    if not channel or not waiting then return end
    waiting.tries = waiting.tries + 1
    if waiting.tries > 3 then return failed("The KNX interface does not answer") end
    packet(0x0420, string.char(4, channel, out, 0) .. waiting.cemi)
    waiting.timer = kopplo.after(1, try)
  end
  try()
end
local function telegram(address, apdu)
  if not channel or #queue > 100 then return kopplo.log("could not be sent, there is no connection") end
  queue[#queue + 1] = "\17\0\188\224\0\0" .. string.pack(">I2", address) .. string.char(#apdu - 1) .. apdu
  next_telegram()
end

for item in kopplo.setting("values"):gmatch("[^,]+") do
  local addresses, kind, name = item:match("^%s*(%S+)%s+(%S+)%s+(.-)%s*$")
  local k = KINDS[(kind or ""):lower()]
  local set, state = (addresses or ""):match("^([^+]+)%+?(.*)$")
  local a, b = group(set or ""), group(state or "")
  if not k or not a or state ~= "" and not b or name == "" then wrong = wrong or item:match("^%s*(.-)%s*$")
  elseif #values < 60 then
    local v = {key = "g" .. set:gsub("/", "_"), kind = k, state = b or a}
    local about = {key = v.key, name = name:sub(1, 60)}
    for x, y in pairs(k[4]) do about[x] = y end
    if k[3] then
      about.on_set = function(value)
        local d = k[3](value)
        telegram(a, type(d) == "number" and string.char(0, 0x80 | d) or "\0\128" .. d)
      end
    end
    if not values[v.key] then
      kopplo.entity(about)
      values[#values + 1], values[v.key] = v, v
      for _, g in ipairs(a == v.state and {a} or {a, v.state}) do
        by_group[g] = by_group[g] or {}
        table.insert(by_group[g], v)
      end
    end
  end
end

local function heard(cemi)
  if #cemi < 11 then return end
  local code, more = cemi:byte(1), cemi:byte(2)
  if code ~= 0x29 and code ~= 0x2E then return end      -- from the bus, or what we sent ourselves
  local at = 3 + more
  if #cemi < at + 8 or cemi:byte(at + 1) & 0x80 == 0 then return end
  if code == 0x2E and cemi:byte(at) & 1 == 1 then return end      -- nobody has received it
  local address, n = string.unpack(">I2B", cemi, at + 4)
  local command = (cemi:byte(at + 7) & 3) << 8 | cemi:byte(at + 8) & 0xC0
  if command ~= 0x40 and command ~= 0x80 then return end      -- an answer or a new value
  local d = n > 1 and cemi:sub(at + 9, at + 7 + n) or string.char(cemi:byte(at + 8) & 63)
  for _, v in ipairs(by_group[address] or {}) do
    if #d == v.kind[1] and (n > 1) == (v.kind[1] > 1 or v.kind[2] == byte) then kopplo.update(v.key, v.kind[2](d)) end
  end
end

failed = function(why)
  if link then
    if channel then packet(0x0209, string.char(channel, 0) .. HERE) end
    kopplo.disconnect(link)
  end
  if waiting and waiting.timer then kopplo.cancel(waiting.timer) end
  link, channel, waiting, queue, failures = nil, nil, nil, {}, failures + 1
  if failures >= 2 then
    kopplo.status(why)
    for _, v in ipairs(values) do kopplo.update(v.key, nil) end
  end
  kopplo.after(math.min(300, 5 * 2 ^ math.min(6, failures)), function() open() end)
end

local function message(p)
  if #p < 8 or p:sub(1, 2) ~= "\6\16" then return end
  local service, length = string.unpack(">I2I2", p, 3)
  if length ~= #p then return end
  if service == 0x0206 and not channel then
    if p:byte(8) ~= 0 then return failed(p:byte(8) == 0x24 and "The KNX interface has no free connection" or "The KNX interface refuses the connection") end
    channel, out, into, alive, asked = p:byte(7), 0, nil, 0, false
    if wrong then kopplo.status("Not understood: %s", wrong) else kopplo.status() end
    failures = 0
    for _, v in ipairs(values) do telegram(v.state, "\0\0") end      -- how is it now?
  elseif not channel then return
  elseif service == 0x0208 and p:byte(7) == channel then
    if p:byte(8) ~= 0 then return failed("The connection to the KNX interface was lost") end
    asked, alive = false, 0
  elseif service == 0x0209 and p:byte(7) == channel then
    packet(0x020A, string.char(channel, 0))
    channel = nil
    failed("The connection to the KNX interface was lost")
  elseif service == 0x0421 and #p >= 10 and p:byte(8) == channel and p:byte(9) == out and waiting then
    kopplo.cancel(waiting.timer)
    waiting, out = nil, out + 1 & 255
    next_telegram()
  elseif service == 0x0420 and #p >= 11 and p:byte(8) == channel then
    local n = p:byte(9)
    packet(0x0421, string.char(4, channel, n, 0))
    if n ~= into then heard(p:sub(11)) end              -- not the same one twice
    into = n
  end
end

open = function()
  link = kopplo.connect({host = kopplo.setting("address"), port = math.floor(kopplo.setting("port")), udp = true}, function(event, data)
    if event == "open" then
      packet(0x0205, HERE .. HERE .. "\4\4\2\0")
      local mine = link
      kopplo.after(10, function() if link == mine and not channel then failed("The KNX interface does not answer") end end)
    elseif event == "closed" then
      link, channel = nil, nil
      failed("The KNX interface does not answer")
    else message(data) end
  end)
end
kopplo.every(20, function()
  if not channel then return end
  alive = alive + 1
  if asked and alive > 4 then return failed("The KNX interface does not answer") end
  if alive >= 3 then
    asked = true
    packet(0x0207, string.char(channel, 0) .. HERE)
  end
end)
if #values == 0 then kopplo.status("Not understood: %s", wrong or "-") else open() end
