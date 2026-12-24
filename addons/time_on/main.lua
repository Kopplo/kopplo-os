--@use stored
local source, s = kopplo.setting("source"), stored{day = 0, times = 0}
kopplo.entity{key = "today", name = "On today", unit = "h", class = "duration"}
kopplo.entity{key = "yesterday", name = "On yesterday", unit = "h", class = "duration"}
kopplo.entity{key = "times", name = "Times today"}
kopplo.entity{key = "times_yesterday", name = "Times yesterday"}
kopplo.entity{key = "since", name = "Last change", class = "timestamp"}
local at, was
local function look()
  local t, now, v = kopplo.time(), kopplo.now(), kopplo.get(source)
  if not t then return end
  if type(v) == "number" then v = v > 0 elseif type(v) ~= "boolean" then v = nil end
  -- Time on over midnight belongs to the day it was in.
  if at and was and now > at then s.day = s.day + math.max(0, math.min(now, s.at and s.at + 86400 or now) - at) end
  if s.at ~= t.midnight then
    if s.at then s.yesterday, s.times_yesterday = s.day, s.times end
    s.day, s.times = at and was and at < t.midnight and now - t.midnight or 0, 0
    s.at = t.midnight
    s:keep(true)
  end
  if v ~= nil and was ~= nil and v ~= was then
    if v then s.times = s.times + 1 end
    s.since = now
  end
  if was then s:keep() end
  at, was = now, v
  kopplo.status(v == nil and "Waiting for the value" or nil)
  local function hours(x) return x and math.floor(x / 36 + 0.5) / 100 end
  kopplo.update("today", hours(s.day))
  kopplo.update("yesterday", hours(s.yesterday))
  kopplo.update("times", s.times)
  kopplo.update("times_yesterday", s.times_yesterday)
  kopplo.update("since", s.since)
end
kopplo.on_change(source, look)
kopplo.every(60, look)
kopplo.after(1, look)
