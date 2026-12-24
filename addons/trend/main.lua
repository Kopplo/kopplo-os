local source, back, still = kopplo.setting("source"), kopplo.setting("minutes") * 60, kopplo.setting("still")
kopplo.entity{key = "rate", name = "Change per hour", unit = kopplo.setting("unit") .. "/h"}
kopplo.entity{key = "way", name = "Direction", type = "text"}
kopplo.entity{key = "rising", name = "Rising", type = "binary_sensor"}
kopplo.entity{key = "falling", name = "Falling", type = "binary_sensor"}
local seen, every = {}, back / 30                       -- thirty points over the time
local function look()
  local now, v = kopplo.now(), kopplo.get(source)
  if not now then return end
  if type(v) == "number" and (#seen == 0 or now - seen[#seen][1] >= every) then seen[#seen + 1] = {now, v} end
  while seen[1] and now - seen[1][1] > back do table.remove(seen, 1) end
  local n, rate = #seen, nil
  -- The straight line that fits best, so that one odd reading does not matter much.
  if n >= 4 then
    local sx, sy, sxx, sxy = 0, 0, 0, 0
    for _, p in ipairs(seen) do
      local x = (p[1] - seen[1][1]) / 3600
      sx, sy, sxx, sxy = sx + x, sy + p[2], sxx + x * x, sxy + x * p[2]
    end
    local d = n * sxx - sx * sx
    if d > 0 then rate = (n * sxy - sx * sy) / d end
  end
  kopplo.status(not rate and "Collecting values, this takes a few minutes" or nil)
  kopplo.update("rate", rate and math.floor(rate * 100 + 0.5) / 100)
  kopplo.update("way", rate and (rate > still and "Rising" or rate < -still and "Falling" or "Steady") or nil)
  kopplo.update("rising", rate and rate > still)
  kopplo.update("falling", rate and rate < -still)
end
kopplo.every(10, look)
kopplo.after(1, look)
