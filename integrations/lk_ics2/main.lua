-- LK Systems ICS.2 has a small web page with everything in one answer: lists with one place per thermostat.
local host = kopplo.setting("address"):match("^%s*(.-)%s*$")
local login = "Basic " .. kopplo.base64("lk:" .. (kopplo.setting("password") or ""))
local known, failures, read = {}, 0, false

kopplo.entity{key = "average_temperature", name = "Average room temperature", unit = "°C", class = "temperature"}
kopplo.entity{key = "rooms_heating", name = "Rooms that are being heated"}

local function text(hex)                                -- "4BF66B" is "Kök", in Latin-1
  local out = {}
  for h in tostring(hex or ""):gmatch("%x%x") do
    local c = tonumber(h, 16)
    if c == 0 then break end
    out[#out + 1] = utf8.char(c)
  end
  return table.concat(out)
end
local function degrees(v) v = tonumber(v) return v and v ~= 0 and v / 100 or nil end

local poll
local function set_room(i, to)
  kopplo.http({url = string.format("http://%s/update.cgi?tid=%d&set_room_deg=%d&_=%d", host, i, math.floor(to * 100 + 0.5), kopplo.now() // 1), headers = {Authorization = login}, timeout = 15}, function(res)
    if res.status ~= 200 then kopplo.log("The floor heating did not accept the change", res.error or res.status) end
    kopplo.after(3, function() poll() end)
  end)
end

local function show(d)
  local sum, n, heating = 0, 0, 0
  -- The rooms lie one section after the other, as many places in each; a section is mostly a floor and has a name.
  local sections = type(d.sect_name) == "table" and d.sect_name or {}
  local each = #sections > 0 and math.max(1, #d.name // #sections) or 0
  for i, on in ipairs(d.active) do
    if tonumber(on) == 1 then
      local key = "room" .. i
      if not known[i] then
        known[i] = true
        local name = text(d.name[i])
        if name == "" then name = "Room " .. i end
        local at = each > 0 and (i - 1) // each + 1 or 0
        local floor = text(sections[at])
        local room = {id = key, name = name, room = floor ~= "" and floor or at > 0 and #sections > 1 and "Floor " .. at or nil}
        kopplo.entity{key = key .. "_temperature", name = "Temperature", device = room, unit = "°C", class = "temperature"}
        kopplo.entity{key = key .. "_target", name = "Set to", device = room, unit = "°C", class = "temperature",
          type = "number", min = 5, max = 35, step = 0.5, on_set = function(v) set_room(i, v) end}
        kopplo.entity{key = key .. "_heating", name = "Heating", device = room, type = "binary_sensor", class = "heat"}
      end
      local t = degrees(d.get_room_deg[i])
      kopplo.update(key .. "_temperature", t)
      kopplo.update(key .. "_target", degrees(d.set_room_deg[i]))
      kopplo.update(key .. "_heating", tonumber(d.heat_status[i]) == 1)
      if t then sum, n = sum + t, n + 1 end
      if tonumber(d.heat_status[i]) == 1 then heating = heating + 1 end
    end
  end
  if n == 0 then return false end                       -- while it starts it knows the rooms but no temperatures
  kopplo.update("average_temperature", math.floor(sum / n * 10 + 0.5) / 10)
  kopplo.update("rooms_heating", heating)
  return true
end

poll = function()
  kopplo.http({url = "http://" .. host .. "/main.json", headers = {Authorization = login}, timeout = 15}, function(res)
    if res.status == 401 or res.status == 403 then return kopplo.status("The password is wrong") end
    local d = res.status == 200 and kopplo.json_decode(res.body)
    local ok = type(d) == "table"
    for _, k in ipairs{"active", "name", "get_room_deg", "set_room_deg", "heat_status"} do ok = ok and type(d[k]) == "table" end
    if ok and show(d) then
      failures, read = 0, true
      return kopplo.status()
    end
    failures = failures + 1
    if not read then                                    -- it answers one at a time: soon again, and say so
      if failures <= 6 then kopplo.after(10 * failures, poll) end
      if failures == 1 then return kopplo.status("No answer from %s yet. Is the address right?", host) end
    elseif failures < 3 then return end
    for i in pairs(known) do for _, k in ipairs{"temperature", "target", "heating"} do kopplo.update("room" .. i .. "_" .. k, nil) end end
    kopplo.update("average_temperature", nil)
    kopplo.update("rooms_heating", nil)
    kopplo.status("The floor heating does not answer at %s: %s", host, res.error or res.status == 200 and "it is busy" or "error " .. res.status)
  end)
end
kopplo.after(2, poll)
kopplo.every(kopplo.setting("interval"), poll)
