local sensor, output, cools = kopplo.setting("sensor"), kopplo.setting("output"), kopplo.setting("kind") == "Cools"
local band, rest, unit = kopplo.setting("band"), kopplo.setting("rest") * 60, "°C"
local on, away, target = kopplo.kept("on") == "1", kopplo.kept("away") == "1", tonumber(kopplo.kept("target")) or 20
local changed, seen, told, step = -1e9, kopplo.now() or 0, nil, nil

kopplo.entity{key = "on", name = "Thermostat on", type = "switch", on_set = function(v)
  on = v
  kopplo.keep("on", v and "1" or "0")
  step(true)
end}
kopplo.entity{key = "target", name = "Wanted temperature", type = "number", unit = unit, class = "temperature", min = 5, max = 35, step = 0.5, on_set = function(v)
  target = v
  kopplo.after(2, function() if target == v then kopplo.keep("target", tostring(v)) end end)
  step(true)
end}
kopplo.entity{key = "away", name = "Away", type = "switch", on_set = function(v)
  away = v
  kopplo.keep("away", v and "1" or "0")
  step(true)
end}
kopplo.entity{key = "now", name = "Temperature now", unit = unit, class = "temperature"}
kopplo.entity{key = "working", name = cools and "Cooling" or "Heating", type = "binary_sensor", class = "running"}

-- One look at the room. now: the owner has just changed something, so the shortest time does not hold it back.
step = function(now)
  local t, clock, is = kopplo.get(sensor), kopplo.now() or 0, kopplo.get(output)
  if t then seen = clock end
  kopplo.update("on", on)
  kopplo.update("away", away)
  kopplo.update("target", target)
  kopplo.update("now", t)
  local lost, want = not t and clock - seen > 600, is
  if not on then want = false
  elseif lost then want = false
  elseif t then
    local aim = away and kopplo.setting("away") or target
    local missing = cools and t - aim or aim - t
    if missing >= band then want = true elseif missing <= -band then want = false end
  end
  if lost and on then kopplo.status("No temperature for ten minutes, so it is turned off")
  elseif is == nil then kopplo.status("What it should turn on and off does not answer")
  else kopplo.status() end
  kopplo.update("working", is)
  if want == nil or is == nil or want == is then told = nil return end
  if not on and told == nil and not now then return end                         -- when it is off, others may use the switch
  if on and not now and not lost and clock - changed < rest then return end
  if told and clock - told < 60 then return end                                  -- the device has not answered yet
  told, changed = clock, clock
  local ok, why = kopplo.set(output, want)
  if not ok then kopplo.log("The switch did not change", why) end
end
kopplo.on_change(sensor, function() step() end)
kopplo.on_change(output, function() step() end)
kopplo.every(30, function() step() end)
kopplo.after(1, function() step() end)
