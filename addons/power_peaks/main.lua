--@use stored
local source, factor = kopplo.setting("source"), kopplo.setting("unit") == "kW" and 1 or 0.001
local count, from, to = math.floor(kopplo.setting("count")), kopplo.setting("from"), kopplo.setting("to")
local s, at, was = stored{peaks = {}, sum = 0, secs = 0}, nil, nil
kopplo.entity{key = "peak", name = "Mean of the peaks", unit = "kW", class = "power"}
kopplo.entity{key = "highest", name = "Highest hour", unit = "kW", class = "power"}
kopplo.entity{key = "hour", name = "This hour so far", unit = "kW", class = "power"}
kopplo.entity{key = "room", name = "Left before a new peak", unit = "kW", class = "power"}
kopplo.entity{key = "last_month", name = "Last month", unit = "kW", class = "power"}
local function round(v) return v and math.floor(v * 100 + 0.5) / 100 end
local function mean()
  local n, sum = math.min(count, #s.peaks), 0
  for i = 1, n do sum = sum + s.peaks[i][2] end
  return n > 0 and sum / n or nil
end
local function counts(t) return t.hour >= from and t.hour < to and (not kopplo.setting("weekdays") or t.wday <= 5) end
local function look()
  local t, now, v = kopplo.time(), kopplo.now(), kopplo.get(source)
  if not t then return end
  local hour, month = now // 3600, t.year * 12 + t.month
  if s.hour ~= hour then
    -- An hour that was seen for less than half of the time says too little.
    if s.hour and s.secs >= 1800 and s.right then
      local kw, day, put = s.sum / s.secs, s.on, true
      if kopplo.setting("days") then for i, p in ipairs(s.peaks) do if p[1] == day then if p[2] < kw then table.remove(s.peaks, i) else put = false end break end end end
      if put then s.peaks[#s.peaks + 1] = {day, math.floor(kw * 1000 + 0.5) / 1000} end
      table.sort(s.peaks, function(a, b) return a[2] > b[2] end)
      while #s.peaks > count do table.remove(s.peaks) end
    end
    if s.month ~= month then
      if s.month then s.last = mean() end
      s.month, s.peaks = month, {}
    end
    s.hour, s.on, s.sum, s.secs, s.right = hour, t.day, 0, 0, counts(t)
    at = nil
    s:keep(true)
  end
  if type(v) == "number" then
    v = math.max(0, v * factor)
    if at and now > at and now - at <= 600 then s.sum, s.secs = s.sum + (v + was) / 2 * (now - at), s.secs + now - at end
    at, was = now, v
    s:keep()
  else at = nil end
  kopplo.status(type(v) ~= "number" and "Waiting for the power" or nil)
  local so_far, limit = s.secs > 0 and s.sum / s.secs or nil, #s.peaks >= count and s.peaks[count][2] or nil
  kopplo.update("peak", round(mean()))
  kopplo.update("highest", s.peaks[1] and s.peaks[1][2])
  kopplo.update("hour", round(so_far))
  kopplo.update("room", s.right and limit and so_far and round(limit - so_far) or nil)
  kopplo.update("last_month", round(s.last))
end
kopplo.on_change(source, look)
kopplo.every(30, look)
kopplo.after(1, look)
