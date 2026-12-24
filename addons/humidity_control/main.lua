local sensor, output, dries = kopplo.setting("sensor"), kopplo.setting("output"), kopplo.setting("kind") == "Dries"
local band, rest, longest = kopplo.setting("band"), kopplo.setting("rest") * 60, kopplo.setting("longest") * 60
local on, target = kopplo.kept("on") == "1", tonumber(kopplo.kept("target")) or (dries and 60 or 40)
local changed, seen, told, since, step = -1e9, kopplo.now() or 0, nil, nil, nil
kopplo.entity{key = "on", name = "Control on", type = "switch", on_set = function(v) on = v kopplo.keep("on", v and "1" or "0") step(true) end}
kopplo.entity{key = "target", name = "Wanted humidity", type = "number", unit = "%", class = "humidity", min = 20, max = 90, step = 1, on_set = function(v)
  target = v
  kopplo.after(2, function() if target == v then kopplo.keep("target", tostring(v)) end end)
  step(true)
end}
kopplo.entity{key = "now", name = "Humidity now", unit = "%", class = "humidity"}
kopplo.entity{key = "working", name = dries and "Drying" or "Humidifying", type = "binary_sensor", class = "running"}
step = function(now)
  local h, clock, is = kopplo.get(sensor), kopplo.now() or 0, kopplo.get(output)
  if h then seen = clock end
  if is then since = since or clock else since = nil end
  kopplo.update("on", on)
  kopplo.update("target", target)
  kopplo.update("now", h)
  kopplo.update("working", is)
  local lost, want = not h and clock - seen > 1800, is
  if not on or lost then want = false
  elseif h then
    local missing = dries and h - target or target - h
    if missing >= band then want = true elseif missing <= 0 then want = false end
  end
  local tired = on and longest > 0 and since and clock - since >= longest
  if tired then want = false end
  if lost and on then kopplo.status("No humidity for half an hour, so it is turned off") elseif is == nil then kopplo.status("What it should turn on and off does not answer") else kopplo.status() end
  if want == nil or is == nil or want == is then told = nil return end
  if not on and told == nil and not now then return end                         -- when it is off, others may use the switch
  if on and not now and not lost and not tired and clock - changed < rest then return end
  if told and clock - told < 60 then return end
  told, changed = clock, clock
  local ok, why = kopplo.set(output, want)
  if not ok then kopplo.log("The switch did not change", why) end
end
kopplo.on_change(sensor, function() step() end)
kopplo.on_change(output, function() step() end)
kopplo.every(30, function() step() end)
kopplo.after(1, function() step() end)
