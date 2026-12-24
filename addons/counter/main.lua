--@use stored
local source, s, was = kopplo.setting("source"), stored{count = 0, today = 0}, nil
kopplo.entity{key = "count", name = "In all"}
kopplo.entity{key = "today", name = "Today"}
kopplo.entity{key = "last", name = "Last time", class = "timestamp"}
local function look()
  local t = kopplo.time()
  if t and s.day ~= t.midnight then s.day, s.today = t.midnight, 0 s:keep(true) end
  kopplo.update("count", s.count)
  kopplo.update("today", s.today)
  kopplo.update("last", s.last)
end
local function add()
  s.count, s.today, s.last = s.count + 1, s.today + 1, kopplo.now()
  s:keep()
  look()
end
kopplo.entity{key = "add", name = "Add one", type = "button", on_set = add}
kopplo.entity{key = "reset", name = "Start from zero", type = "button", on_set = function() s.count, s.today = 0, 0 s:keep(true) look() end}
local function on()
  local v = kopplo.get(source)
  if type(v) == "number" then return v > 0 end
  if type(v) == "boolean" then return v end
end
if source and source ~= "" then
  kopplo.on_change(source, function()
    local v = on()
    if v and was == false then add() end
    if v ~= nil then was = v end
  end)
  kopplo.after(1, function() if was == nil then was = on() end end)
end
kopplo.every(60, look)
kopplo.after(1, look)
