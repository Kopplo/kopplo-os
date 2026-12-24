--@use stored
local source, unit = kopplo.setting("source"), kopplo.setting("unit")
local class = ({kWh = "energy", Wh = "energy", ["m³"] = "volume", L = "volume", h = "duration", GB = "data_size"})[unit]
local s = stored{day = 0, week = 0, month = 0, year = 0}
local NAMES = {{"day", "Today", "Yesterday"}, {"week", "This week", "Last week"}, {"month", "This month", "Last month"}, {"year", "This year", "Last year"}}
for _, n in ipairs(NAMES) do
  kopplo.entity{key = n[1], name = n[2], unit = unit, class = class}
  kopplo.entity{key = "last_" .. n[1], name = n[3], unit = unit, class = class}
end
-- The number of each period, to see when a new one has begun.
local function periods(t)
  return {day = t.midnight, week = math.floor((t.midnight + 43200) / 86400 + 3) // 7, month = t.year * 12 + t.month, year = t.year}
end
local function look()
  local t, v = kopplo.time(), kopplo.get(source)
  if not t then return end
  local p, new = periods(t), false
  -- What was used since the last look counts for the period in which it is seen.
  for _, n in ipairs(NAMES) do
    local k = n[1]
    if s["at_" .. k] ~= p[k] then
      if s["at_" .. k] then s["last_" .. k] = s[k] end
      s[k], s["at_" .. k], new = 0, p[k], true
    end
  end
  if type(v) == "number" then
    kopplo.status()
    -- A meter that goes back has been replaced or began again from zero. A small step back is only the meter's own rounding.
    local more = s.meter and v - s.meter or 0
    if more < 0 then more = v < s.meter * 0.5 and v or 0 end
    if s.meter and v < s.meter and v >= s.meter * 0.5 then v = s.meter end
    s.meter = v
    if more > 0 then for _, n in ipairs(NAMES) do s[n[1]] = s[n[1]] + more end end
    if more > 0 or new then s:keep(new) end
  else kopplo.status("Waiting for the meter") end
  for _, n in ipairs(NAMES) do
    kopplo.update(n[1], s[n[1]])
    kopplo.update("last_" .. n[1], s["last_" .. n[1]])
  end
end
kopplo.on_change(source, look)
kopplo.every(60, look)
kopplo.after(1, look)
