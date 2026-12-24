--@use wire
local rooms, devices, w = {}, {}, nil
local MODES = {[0] = "Automatic", "Manual", "Vacation", "Boost"}
local function key(rf) return ("%02x%02x%02x"):format(rf:byte(1, 3)) end
-- What the Cube calls "M": the rooms, and which device is in which.
local function layout(s)
  local n, at = s:byte(3), 4
  if not n then return end
  for _ = 1, n do
    local id, len = s:byte(at, at + 1)
    if not len then return end
    rooms[id] = s:sub(at + 2, at + 1 + len)
    at = at + 5 + len
  end
  local count = s:byte(at)
  if not count then return end
  at = at + 1
  for _ = 1, math.min(count, 50) do
    local kind, len = s:byte(at), s:byte(at + 14)
    if not len or #s < at + 15 + len then return end
    local rf = s:sub(at + 1, at + 3)
    devices[key(rf)] = {rf = rf, kind = kind, name = s:sub(at + 15, at + 14 + len), room = s:byte(at + 15 + len)}
    at = at + 16 + len
  end
end
local function send(d, half, mode, name)
  order_line(w, "s:" .. kopplo.base64("\0\4\64\0\0\0" .. d.rf .. string.char(d.room, half & 63 | mode << 6)) .. "\r\n", name)
end
local function values(s)
  local at = 1
  while at <= #s do
    local len = s:byte(at)
    local b = {s:byte(at, at + len)}
    if #b < len + 1 then return end
    at = at + len + 1
    local d = len >= 6 and devices[("%02x%02x%02x"):format(b[2], b[3], b[4])]
    if d then
      local k = "m" .. key(d.rf)
      local dev = {id = k, name = (rooms[d.room] and rooms[d.room] ~= d.name and rooms[d.room] .. ": " or "") .. d.name}
      show(k .. "_low", b[7] & 128 ~= 0, {name = "Low battery", type = "binary_sensor", class = "battery", device = dev})
      if d.kind == 4 then show(k .. "_open", b[7] & 3 > 0, {name = "Window", type = "binary_sensor", class = "window", device = dev})
      elseif (d.kind == 1 or d.kind == 2 or d.kind == 3) and len >= 11 then
        local mode, half, now = b[7] & 3, b[9] & 127, nil
        if d.kind == 3 then now = #b >= 13 and ((b[9] & 128) * 2 + b[13]) / 10
        elseif mode < 2 then now = (b[10] * 256 + b[11]) / 10 end
        if now and now > 0 then show(k .. "_now", now, {name = "Temperature", unit = "°C", class = "temperature", device = dev}) end
        if d.kind ~= 3 then show(k .. "_valve", b[8], {name = "Valve", unit = "%", device = dev}) end
        show(k .. "_target", half / 2, {name = "Wanted temperature", unit = "°C", class = "temperature", type = "number", min = 4.5, max = 30.5, step = 0.5, device = dev, on_set = function(v) send(d, math.floor(v * 2 + 0.5), mode < 2 and mode or 1, dev.name) end})
        show(k .. "_mode", MODES[mode], {name = "Mode", type = "select", options = {"Automatic", "Manual", "Boost"}, device = dev, on_set = function(v)
          if v == "Automatic" then send(d, 0, 0, dev.name) else send(d, half, v == "Boost" and 3 or 1, dev.name) end
        end})
      end
    end
  end
end
w = wire{who = "The Cube", host = trim(kopplo.setting("address")), port = 62910, lines = true, ask = function() w.send("l:\r\n") end, hear = function(row)
  local c, rest = row:match("^(%a):(.*)")
  if not c then return "not understood" end
  if c == "M" then
    local x = rest:match("^[^,]*,[^,]*,(.*)")
    layout(x and kopplo.base64(x, true) or "")
  elseif c == "L" then values(kopplo.base64(rest, true) or "")
  elseif c == "S" and rest:match("^[^,]*,([^,]*)") ~= "0" then kopplo.log("The Cube did not send the change. It may only use the radio for a short time each hour.") end
  return nil
end}
