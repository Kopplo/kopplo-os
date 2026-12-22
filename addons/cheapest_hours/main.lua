local source, hours = kopplo.setting("price"), kopplo.setting("hours")

kopplo.entity{key = "active", name = "Cheapest period now", type = "binary_sensor"}
kopplo.entity{key = "start", name = "Cheapest period starts", class = "timestamp"}

local function update()
  local t = kopplo.time()
  if not t then return end
  local p, today = kopplo.get_series(source), {}
  for _, x in ipairs(p) do
    if x[1] >= t.midnight and x[1] < t.tomorrow then today[#today + 1] = x end
  end
  local best, best_start
  for i = 1, #today do
    local sum, j, stop = 0, i, today[i][1] + hours * 3600
    while today[j] and today[j][2] <= stop do sum = sum + today[j][3] * (today[j][2] - today[j][1]); j = j + 1 end
    if j > i and today[j - 1][2] == stop and (not best or sum < best) then best, best_start = sum, today[i][1] end
  end
  if not best then
    kopplo.status("No prices from " .. source)
    kopplo.update("active", nil)
    return kopplo.update("start", nil)
  end
  local now = kopplo.now()
  kopplo.status()
  kopplo.update("start", best_start)
  kopplo.update("active", now >= best_start and now < best_start + hours * 3600)
end

kopplo.on_change(source, update)
kopplo.every(60, update)
kopplo.after(1, update)
