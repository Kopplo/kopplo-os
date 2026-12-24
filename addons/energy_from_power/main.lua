--@use stored
local source, sign = kopplo.setting("source"), kopplo.setting("sign")
local factor = kopplo.setting("unit") == "kW" and 1 or 0.001
local s, at, was = stored{total = 0}, nil, nil
kopplo.entity{key = "energy", name = "Energy", unit = "kWh", class = "energy"}
kopplo.entity{key = "today", name = "Today", unit = "kWh", class = "energy"}
-- The power counts from one look to the next, as the mean of the two. A pause of more than ten minutes is not guessed.
local function look()
  local t, v = kopplo.time(), kopplo.get(source)
  local now = kopplo.now()
  if not t then return end
  if s.day ~= t.midnight then s.day, s.today = t.midnight, 0 s:keep(true) end
  if type(v) ~= "number" then
    kopplo.status("Waiting for the power")
    at, was = nil, nil
  else
    kopplo.status()
    v = v * factor
    if sign == "Only above zero" then v = math.max(v, 0) elseif sign == "Only below zero" then v = math.max(-v, 0) end
    if at and now > at and now - at <= 600 then
      local kwh = (v + was) / 2 * (now - at) / 3600
      s.total, s.today = s.total + kwh, s.today + kwh
      if kwh ~= 0 then s:keep() end
    end
    at, was = now, v
  end
  kopplo.update("energy", math.floor(s.total * 1000 + 0.5) / 1000)
  kopplo.update("today", math.floor((s.today or 0) * 1000 + 0.5) / 1000)
end
kopplo.on_change(source, look)
kopplo.every(30, look)
kopplo.after(1, look)
