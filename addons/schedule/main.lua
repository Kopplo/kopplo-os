local wrong
-- "06:30-08:30, 22:00-02:00" as minutes from midnight; one that ends before it begins goes on over midnight.
local function read(text)
  local list = {}
  for part in (text or ""):gmatch("[^,;]+") do
    local a, b, c, d = part:match("^%s*(%d%d?)[:.](%d%d)%s*%-%s*(%d%d?)[:.](%d%d)%s*$")
    a, b, c, d = tonumber(a), tonumber(b), tonumber(c), tonumber(d)
    if a and a < 24 and b < 60 and c <= 24 and d < 60 then list[#list + 1] = {a * 60 + b, c * 60 + d}
    elseif part:find("%S") then wrong = part end
  end
  return list
end
local week, weekend, holiday = read(kopplo.setting("week")), read(kopplo.setting("weekend")), kopplo.setting("holiday")
kopplo.entity{key = "on", name = "On now", type = "binary_sensor"}
kopplo.entity{key = "next", name = "Next change", class = "timestamp"}
local function plan(wday, today)
  local free = wday >= 6
  if today and holiday and holiday ~= "" and kopplo.get(holiday) == false then free = true end
  return free and weekend or week
end
local function at(minute, wday)
  for _, p in ipairs(plan(wday, true)) do
    if p[1] < p[2] and minute >= p[1] and minute < p[2] or p[1] >= p[2] and minute >= p[1] then return true end
  end
  for _, p in ipairs(plan((wday - 2) % 7 + 1)) do if p[1] >= p[2] and minute < p[2] then return true end end      -- since yesterday
  return false
end
local function look()
  local t = kopplo.time()
  if not t then return end
  if wrong then return kopplo.status("Not a time: %s. Write it like 06:30-08:30", wrong) end
  kopplo.status()
  local minute = t.hour * 60 + t.min
  local now, next_ = at(minute, t.wday), nil
  for m = minute + 1, 1440 do
    local on
    if m < 1440 then on = at(m, t.wday) else on = nil end
    if on ~= nil and on ~= now then next_ = t.midnight + m * 60 break end
  end
  kopplo.update("on", now)
  kopplo.update("next", next_)
end
if holiday and holiday ~= "" then kopplo.on_change(holiday, look) end
kopplo.every(20, look)
kopplo.after(1, look)
