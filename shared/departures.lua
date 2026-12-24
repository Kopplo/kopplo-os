-- Departures from a stop, shown in the same way whoever tells them.
--@use web
--@use time
-- Settings that are used when they exist: walk (minutes to the stop), lines ("4, 19") and towards (a part of the name).
-- "2026-12-24 07:05" without a zone, as the clock on the wall shows, as seconds since 1970.
local function wall(s)
  local t = epoch(s)
  local d = t and kopplo.time(t)
  if not d then return nil end
  local here = epoch(string.format("%04d-%02d-%02dT%02d:%02d:00", d.year, d.month, d.day, d.hour, d.min))
  return t - (here - t // 60 * 60)
end
-- board({{at = seconds, planned = seconds, line =, to =, platform =, cancelled =}, ...}, "Name of the stop")
local wanted
local function board(list, stop)
  if not wanted then
    wanted = {}
    for l in tostring(option("lines") or ""):gmatch("[^,%s]+") do wanted[l:lower()] = true end
  end
  local now, towards, good = kopplo.now(), tostring(option("towards") or ""):lower(), {}
  local first = now and now + (option("walk") or 0) * 60
  for _, x in ipairs(list) do
    if first and x.at and x.at >= first and not x.cancelled and (next(wanted) == nil or wanted[tostring(x.line or ""):lower()])
      and (towards == "" or tostring(x.to or ""):lower():find(towards, 1, true)) then good[#good + 1] = x end
  end
  table.sort(good, function(a, b) return a.at < b.at end)
  local function clock(t) local d = kopplo.time(t) return d and string.format("%02d:%02d", d.hour, d.min) end
  local function minutes(x) return x and (x.at - now) // 60 end
  local a = good[1]
  show("stop", stop, {name = "Stop", type = "sensor"})
  show("next_in", minutes(a), {name = "Next, leaves in", unit = "min", class = "duration"})
  show("next_at", a and clock(a.at) or "None", {name = "Next, leaves at", type = "sensor"})
  show("next_line", a and tostring(a.line or "") or "", {name = "Next, line", type = "sensor"})
  show("next_to", a and a.to or "", {name = "Next, towards", type = "sensor"})
  show("next_platform", a and tostring(a.platform or "") or "", {name = "Next, platform", type = "sensor"})
  show("next_delay", a and math.max(0, (a.at - (a.planned or a.at)) // 60) or 0, {name = "Next, delay", unit = "min", class = "duration"})
  for i = 2, 4 do
    local x = good[i]
    show("later_" .. i, x and (clock(x.at) or "") .. "  " .. tostring(x.line or "") .. "  " .. (x.to or "") or "None", {name = "Departure " .. i, type = "sensor"})
  end
end
