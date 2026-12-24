--@use wire
local rooms, actions, w = {}, {}, nil
local function run(id, v, name) order_line(w, kopplo.json_encode{cmd = "executeactions", id = id, value1 = v} .. "\n", name) end
local function draw(a)
  local id, v = math.floor(a.id), a.value1
  local d, k = {id = "a" .. id, name = a.name, model = rooms[a.location]}, "a" .. id
  if a.type == 0 then show(k, "", {name = "Start", type = "button", device = d, on_set = function() run(id, 100, a.name) end})
  elseif a.type == 1 then show(k, v > 0, {name = "On", type = "switch", device = d, on_set = function(x) run(id, x and 100 or 0, a.name) end})
  elseif a.type == 2 then
    show(k, v > 0, {name = "Light", type = "switch", device = d, on_set = function(x) run(id, x and 254 or 255, a.name) end})      -- 254: as bright as last time
    if v <= 100 then show(k .. "_level", v, {name = "Brightness", unit = "%", type = "number", min = 0, max = 100, step = 1, device = d, on_set = function(x) run(id, math.floor(x), a.name) end}) end
  elseif a.type == 3 then show(k, v, {name = "Speed", unit = "%", type = "number", min = 0, max = 100, step = 1, device = d, on_set = function(x) run(id, math.floor(x), a.name) end})
  elseif a.type == 4 then
    show(k, v > 0, {name = "Open", type = "binary_sensor", class = "opening", device = d})
    for _, b in ipairs{{"up", "Open", 255}, {"down", "Close", 254}, {"stop", "Stop", 253}} do
      show(k .. "_" .. b[1], "", {name = b[2], type = "button", device = d, on_set = function() run(id, b[3], a.name) end})
    end
  end
end
w = wire{who = "The controller", host = trim(kopplo.setting("address")), port = 8000, lines = true,
  ask = function()
    if not next(rooms) then w.send('{"cmd":"listlocations"}\n') end
    w.send('{"cmd":"listactions"}\n')
    if not actions.events then actions.events = true w.send('{"cmd":"startevents"}\n') end
  end, open = function() actions.events = nil end, hear = function(line)
    local d = kopplo.json_decode(line)
    if type(d) ~= "table" then return false end
    local list = d.data
    if type(list) ~= "table" then return end
    if d.cmd == "listlocations" then for _, x in ipairs(list) do if x.id then rooms[x.id] = tostring(x.name) end end
    elseif d.cmd == "listactions" then for _, x in ipairs(list) do if x.id and type(x.value1) == "number" then actions[x.id] = x draw(x) end end
    elseif d.event == "listactions" then for _, x in ipairs(list) do local a = actions[x.id] if a and type(x.value1) == "number" then a.value1 = x.value1 draw(a) end end end
  end}
