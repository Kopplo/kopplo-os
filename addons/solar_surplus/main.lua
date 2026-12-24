local grid, sells, need = kopplo.setting("grid"), kopplo.setting("grid_plus") == "Selling", kopplo.setting("need")
local lasts, shortest = kopplo.setting("lasts") * 60, kopplo.setting("shortest") * 60
local battery, charges, level, first_to = kopplo.setting("battery"), kopplo.setting("battery_plus") == "Charging", kopplo.setting("level"), kopplo.setting("level_from")

kopplo.entity{key = "active", name = "Enough sun to spare", type = "binary_sensor"}
kopplo.entity{key = "spare", name = "Sun to spare", unit = "W", class = "power"}

local active, since, on_at, seen = false, nil, nil, kopplo.now()

-- What goes out to the grid. What goes into the battery counts too, once the battery is full enough to wait.
local function spare()
  local g = kopplo.get(grid)
  if type(g) ~= "number" then return end
  local free = sells and g or -g
  local b = battery and kopplo.get(battery)
  if type(b) == "number" then
    if not charges then b = -b end                      -- now plus goes in
    local l = level and kopplo.get(level)
    if b < 0 or type(l) ~= "number" or l >= first_to then free = free + b end
  end
  return free
end

local function set(on, now)
  active, since = on, nil
  if on then on_at = now end
end

local function update()
  local now, free = kopplo.now(), spare()
  kopplo.update("spare", free and math.floor(free + 0.5))
  if not free then
    kopplo.status("Waits for %s", grid)
    if active and now - seen >= 300 then set(false, now) end     -- nobody knows: better off than on for nothing
    return kopplo.update("active", active)
  end
  kopplo.status()
  seen = now
  -- While it is on, the device is in the numbers already: it goes on as long as nothing much is bought for it.
  local change
  if active then change = free < -0.1 * need else change = free >= need end
  if not change then since = nil else since = since or now end
  if since and now - since >= lasts and not (active and now - on_at < shortest) then set(not active, now) end
  kopplo.update("active", active)
end

kopplo.on_change(grid, update)
kopplo.every(20, update)
kopplo.after(1, update)
