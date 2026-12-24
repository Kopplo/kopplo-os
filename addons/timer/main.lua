local minutes, source = tonumber(kopplo.kept("minutes")) or kopplo.setting("minutes"), kopplo.setting("source")
local stop, was = tonumber(kopplo.kept("stop")), nil
local look
local function set(at)
  stop = at
  kopplo.keep("stop", at and string.format("%d", math.floor(at)) or nil)
  look()
end
local function start() local now = kopplo.now() if now then set(now + minutes * 60) else kopplo.status("The clock is not set yet") end end
kopplo.entity{key = "running", name = "Running", type = "switch", on_set = function(v) if v then start() else set(nil) end end}
kopplo.entity{key = "minutes", name = "Length", unit = "min", type = "number", min = 1, max = 1440, step = 1, on_set = function(v)
  minutes = v
  kopplo.update("minutes", v)
  kopplo.after(3, function() if minutes == v then kopplo.keep("minutes", tostring(v)) end end)
end}
kopplo.entity{key = "left", name = "Left", unit = "min", class = "duration"}
kopplo.entity{key = "ends", name = "Ends", class = "timestamp"}
kopplo.entity{key = "finished", name = "Finished last", class = "timestamp"}
function look()
  local now = kopplo.now()
  if not now then return end
  kopplo.status()
  if stop and now >= stop then
    kopplo.update("finished", math.floor(stop))
    return set(nil)
  end
  kopplo.update("running", stop ~= nil)
  kopplo.update("left", stop and math.ceil((stop - now) / 60) or 0)
  kopplo.update("ends", stop and math.floor(stop) or nil)
end
kopplo.update("minutes", minutes)
if source and source ~= "" then
  kopplo.on_change(source, function()
    local v = kopplo.get(source)
    if type(v) == "number" then v = v > 0 end
    if v == true and was == false then start() end
    if type(v) == "boolean" then was = v end
  end)
  kopplo.after(1, function() local v = kopplo.get(source) if type(v) == "number" then v = v > 0 end if type(v) == "boolean" and was == nil then was = v end end)
end
kopplo.every(5, look)
kopplo.after(1, look)
