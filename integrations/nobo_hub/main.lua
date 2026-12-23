--@use contact
local host, serial = trim(kopplo.setting("address")), kopplo.setting("serial"):gsub("%D", "")
local MODE = {["0"] = "Schedule", ["1"] = "Comfort", ["2"] = "Eco", ["3"] = "Away"}
local OPTIONS = {"Schedule", "Comfort", "Eco", "Away"}
local line = contact()
local link, rest, wait, ready, quiet = nil, "", 5, false, 0
local zones, overrides, sensors = {}, {}, {}
local function tell(...) return link and kopplo.send(link, table.concat({...}, " ") .. "\r", 0) end
local function text(s) return (s:gsub("\u{A0}", " ")) end

local function modes()
  local all = "0"
  for _, o in pairs(overrides) do if o[6] == "0" then all = o[2] end end
  show("mode", MODE[all], {name = "The whole home", type = "select", options = OPTIONS, on_set = function(v) for n, x in pairs(MODE) do if x == v then tell("A03", 1, n, 3, -1, -1, 0, -1) end end end})
  for id in pairs(zones) do
    local mode = "0"
    for _, o in pairs(overrides) do if o[6] == "1" and o[7] == id then mode = o[2] end end
    show("z" .. id .. "_mode", MODE[mode], {name = "Mode", type = "select", options = OPTIONS, device = {id = "z" .. id, name = text(zones[id][2])},
      on_set = function(v) for n, x in pairs(MODE) do if x == v then tell("A03", 1, n, 3, -1, -1, 1, id) end end end})
  end
end
-- What the hub says: zones, components, overrides, temperatures. Names have hard spaces.
local function hear(w)
  local what = table.remove(w, 1)
  if what == "H00" then zones, overrides, sensors = {}, {}, {}
  elseif what == "H01" or what == "B00" or what == "V00" then
    if #w < 6 then return end
    zones[w[1]] = w
    local id, device = w[1], {id = "z" .. w[1], name = text(w[2])}
    for i, x in ipairs{{"comfort", "Comfort temperature"}, {"eco", "Eco temperature"}} do
      show("z" .. id .. "_" .. x[1], tonumber(w[3 + i]), {name = x[2], unit = "°C", class = "temperature", type = "number", min = 7, max = 30, step = 1, device = device, on_set = function(v)
        local z = {table.unpack(zones[id])}
        z[3 + i] = math.floor(v)
        if tell("U00", table.unpack(z)) then zones[id] = z end
      end})
    end
    if ready then modes() end
  elseif what == "H02" or what == "B01" or what == "V01" then sensors[w[1]] = {name = text(w[3] or ""), zone = w[5], sensor_for = w[7]}
  elseif what == "H04" or what == "B03" then overrides[w[1]] = w if ready then modes() end
  elseif what == "S03" then overrides[w[1]] = nil if ready then modes() end
  elseif what == "Y02" then
    local s, t = sensors[w[1]], tonumber(w[2])
    local zone = s and (zones[s.sensor_for] and s.sensor_for or zones[s.zone] and s.zone)
    if t and zone then show("z" .. zone .. "_temperature", t, {name = "Temperature", unit = "°C", class = "temperature", device = {id = "z" .. zone, name = text(zones[zone][2])}}) end
  elseif what == "H05" then ready, wait = true, 5 line.ok() modes()
  elseif what == "REJECT" then
    wait = 300
    line.failed(w[1] == "1" and "The serial number is wrong" or "The hub does not answer: %s", "refused")
  elseif what == "HELLO" then tell("HANDSHAKE") tell("G00")
  end
end
local function open()
  rest, ready, quiet = "", false, 0
  local mine
  mine = kopplo.connect({host = host, port = 27779}, function(event, data)
    if event == "open" then
      local t = kopplo.time() or {year = 2026, month = 1, day = 1, hour = 0, min = 0}
      kopplo.send(mine, string.format("HELLO 1.1 %s %04d%02d%02d%02d%02d00\r", serial, t.year, t.month, t.day, t.hour, t.min), 0)
    elseif event == "data" then
      quiet, rest = 0, rest .. data
      if #rest > 8192 then rest = "" end
      for row in rest:gmatch("([^\r]*)\r") do
        local w = {}
        for x in row:gmatch("[^ \n]+") do w[#w + 1] = x end
        if w[1] then hear(w) end
      end
      rest = rest:match("[^\r]*$")
    elseif event == "closed" then
      if link ~= mine then return end
      link = nil
      line.failed("The hub does not answer: %s", data or "closed")
      kopplo.after(wait, open)
      wait = math.min(wait * 2, 300)
    end
  end)
  link = mine
end
kopplo.every(14, function()
  if not link then return end
  quiet = quiet + 1
  if quiet > 4 then
    local old = link
    link = nil
    kopplo.disconnect(old)
    line.failed("The hub does not answer: %s", "no values")
    kopplo.after(wait, open)
    wait = math.min(wait * 2, 300)
  else tell("HANDSHAKE") end
end)
kopplo.after(1, open)
