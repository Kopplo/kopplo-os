--@use stored
local source, price, money = kopplo.setting("source"), kopplo.setting("price"), kopplo.setting("money")
local s = stored{total = 0, today = 0, month = 0}
for _, n in ipairs{{"today", "Today"}, {"yesterday", "Yesterday"}, {"month", "This month"}, {"last_month", "Last month"}, {"total", "Since it was added"}} do
  kopplo.entity{key = n[1], name = n[2], unit = money, class = "monetary"}
end
kopplo.entity{key = "mean", name = "Mean price this month", unit = money .. "/kWh"}
local function look()
  local t, v, p = kopplo.time(), kopplo.get(source), kopplo.get(price)
  if not t then return end
  local month, new = t.year * 12 + t.month, false
  if s.at_day ~= t.midnight then
    if s.at_day then s.yesterday = s.today end
    s.at_day, s.today, new = t.midnight, 0, true
  end
  if s.at_month ~= month then
    if s.at_month then s.last_month = s.month end
    s.at_month, s.month, s.kwh, new = month, 0, 0, true
  end
  if type(v) ~= "number" then kopplo.status("Waiting for the meter")
  elseif type(p) ~= "number" then kopplo.status("Waiting for the price")      -- the energy is counted when there is a price again
  else
    kopplo.status()
    local kwh = s.meter and v - s.meter or 0
    if kwh < 0 then kwh = v < s.meter * 0.5 and v or 0 end
    if kwh > 0 or not s.meter or v < s.meter * 0.5 then s.meter = v end
    if kwh > 0 then
      local cost = kwh * (p + kopplo.setting("fee"))
      s.total, s.today, s.month, s.kwh = s.total + cost, s.today + cost, s.month + cost, s.kwh + kwh
      s:keep()
    end
    if new then s:keep(true) end
  end
  for _, k in ipairs{"today", "yesterday", "month", "last_month", "total"} do kopplo.update(k, s[k] and math.floor(s[k] * 100 + 0.5) / 100) end
  kopplo.update("mean", (s.kwh or 0) > 0 and math.floor(s.month / s.kwh * 1000 + 0.5) / 1000 or nil)
end
kopplo.on_change(source, look)
kopplo.on_change(price, look)
kopplo.every(60, look)
kopplo.after(1, look)
