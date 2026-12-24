-- What is changed quickly several times is kept once.
local waiting = {}
local function keep(key, value)
  if waiting[key] then kopplo.cancel(waiting[key]) end
  waiting[key] = kopplo.after(3, function() waiting[key] = nil kopplo.keep(key, tostring(value)) end)
end
local function value(key, type, first, more)
  local name = kopplo.setting(key)
  if not name or name:gsub("%s", "") == "" then return end
  local e = {key = key, name = name, type = type, on_set = function(v) kopplo.update(key, v) keep(key, v) end}
  for k, v in pairs(more or {}) do e[k] = v end
  kopplo.entity(e)
  local old = kopplo.kept(key)
  if type == "switch" then kopplo.update(key, old == "true") elseif type == "number" then kopplo.update(key, tonumber(old) or first) else kopplo.update(key, old or first) end
end
local low, high, unit = kopplo.setting("low"), kopplo.setting("high"), kopplo.setting("unit")
if high <= low then kopplo.status("The highest number must be above the lowest") high = low + 1 end
for i = 1, 3 do value("switch" .. i, "switch") end
for i = 1, 2 do value("number" .. i, "number", low, {min = low, max = high, step = kopplo.setting("step"), unit = unit ~= "" and unit or nil}) end
for i = 1, 2 do value("text" .. i, "text", "") end
