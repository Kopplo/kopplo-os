local source, hours, from, ready, apart = kopplo.setting("price"), kopplo.setting("hours"), kopplo.setting("from"), kopplo.setting("ready"), kopplo.setting("apart")

kopplo.entity{key = "active", name = "Cheapest period now", type = "binary_sensor"}
kopplo.entity{key = "start", name = "Cheapest period starts", class = "timestamp"}

local plan                                              -- {first, last, chosen = {{start, stop}, ...}}: the time it was made for, and what was chosen
local seen                                              -- the prices it was made with

-- It is kept over a restart, for the same reason as below.
local function keep()
  local w = {source, hours, from, ready, tostring(apart), plan.first, plan.last}
  for _, x in ipairs(plan.chosen) do w[#w + 1] = x[1]; w[#w + 1] = x[2] end
  w = table.concat(w, " ")
  if w ~= kopplo.kept("plan") then kopplo.keep("plan", w) end
end
local function kept()
  local w = {}
  for x in (kopplo.kept("plan") or ""):gmatch("%S+") do w[#w + 1] = x end
  if #w < 9 or table.concat(w, " ", 1, 5) ~= table.concat({source, hours, from, ready, tostring(apart)}, " ") then return end
  local p = {first = tonumber(w[6]), last = tonumber(w[7]), chosen = {}}
  for i = 8, #w - 1, 2 do p.chosen[#p.chosen + 1] = {tonumber(w[i]), tonumber(w[i + 1])} end
  return p
end
plan = kept()

-- The time to choose in: the one that is now, or the next. Without hours to keep to it is the whole day.
local function window(t, now)
  local function at(day, hour)                          -- by the clock on the wall, also when summer time begins
    local x = day + hour * 3600
    return x + (hour - kopplo.time(x).hour) * 3600
  end
  local yesterday = kopplo.time(t.midnight - 43200).midnight
  if from == ready then
    if now < at(t.midnight, from) then return at(yesterday, from), at(t.midnight, from) end
    return at(t.midnight, from), at(t.tomorrow, from)
  end
  if from < ready then
    if now < at(t.midnight, ready) then return at(t.midnight, from), at(t.midnight, ready) end
    return at(t.tomorrow, from), at(t.tomorrow, ready)
  end
  if now < at(t.midnight, ready) then return at(yesterday, from), at(t.midnight, ready) end
  return at(t.midnight, from), at(t.tomorrow, ready)
end

local function choose(p, need)
  if apart then
    local order, out = {}, {}
    for i, x in ipairs(p) do order[i] = x end
    table.sort(order, function(a, b) return a[3] < b[3] or a[3] == b[3] and a[1] < b[1] end)
    for _, x in ipairs(order) do
      if need <= 0 then break end
      local long = math.min(need, x[2] - x[1])
      out[#out + 1] = {x[1], x[1] + long}
      need = need - long
    end
    table.sort(out, function(a, b) return a[1] < b[1] end)
    return need <= 0 and out
  end
  local best, start
  for i = 1, #p do
    local sum, j, stop = 0, i, p[i][1] + need
    while p[j] and p[j][2] <= stop and (j == i or p[j][1] == p[j - 1][2]) do sum = sum + p[j][3] * (p[j][2] - p[j][1]); j = j + 1 end
    if j > i and p[j - 1][2] == stop and (not best or sum < best) then best, start = sum, p[i][1] end
  end
  return best and {{start, start + need}}
end

-- The first time all of the hours. When other prices come later, what has run counts, and only what is to come is chosen again.
local function make(first, last, now)
  local p, sum = {}, 0
  for _, x in ipairs(kopplo.get_series(source)) do
    if x[1] >= first and x[2] <= last then p[#p + 1] = x; sum = sum + x[3] * (x[1] - first + 1) end
  end
  local mark = #p .. " " .. sum
  if mark == seen and plan and plan.first == first then return end
  seen = mark
  if not (plan and plan.first == first and plan.last == last) then
    local chosen = choose(p, hours * 3600)
    plan = chosen and {first = first, last = last, chosen = chosen}
  else
    local done, need, rest = {}, hours * 3600, {}
    for _, x in ipairs(plan.chosen) do
      if x[1] <= now then
        local stop = apart and math.min(x[2], now) or x[2]       -- in one piece: what has begun goes on
        done[#done + 1] = {x[1], stop}
        need = need - (stop - x[1])
      end
    end
    if need <= 0 then return end
    for _, x in ipairs(p) do if x[2] > now then rest[#rest + 1] = {math.max(x[1], now), x[2], x[3]} end end
    if not apart and rest[1] and rest[1][1] == now then table.remove(rest, 1) end
    local more = choose(rest, need)
    if not more then return end
    for _, x in ipairs(more) do done[#done + 1] = x end
    plan.chosen = done
  end
  if plan then keep() end
end

local function update(again)
  local t, now = kopplo.time(), kopplo.now()
  if not t then return end
  local first, last = window(t, now)
  if again == true or not plan or plan.first ~= first or plan.last ~= last or t.min % 5 == 0 then make(first, last, now) end
  if not plan then
    if first > now then kopplo.status("Waits for the prices of the hours from %02d:00", from) else kopplo.status("No prices from %s", source) end
    if first > now then kopplo.update("active", false) else kopplo.update("active", nil) end
    return kopplo.update("start", nil)
  end
  local active, start = false, plan.chosen[#plan.chosen][1]
  for i = #plan.chosen, 1, -1 do
    local x = plan.chosen[i]
    if now < x[2] then start = x[1] end
    if now >= x[1] and now < x[2] then active = true end
  end
  kopplo.status()
  kopplo.update("start", start)
  kopplo.update("active", active)
end

kopplo.on_change(source, function() update(true) end)
kopplo.every(60, update)
kopplo.after(1, update)
