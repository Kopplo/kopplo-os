local area = kopplo.setting("area")
local days = {}          -- midnight -> list of {start, end, price}
local busy, wait_until = false, 0

kopplo.entity{key = "price", name = "Electricity price", unit = "SEK/kWh", class = "monetary"}

-- "2026-12-22T00:15:00+01:00" -> epoch seconds
local function epoch(s)
  local y, m, d, h, mi, sec, sign, oh, om =
    s:match("^(%d%d%d%d)%-(%d%d)%-(%d%d)T(%d%d):(%d%d):(%d%d)([+-])(%d%d):(%d%d)$")
  if not y then return nil end
  y, m, d = tonumber(y), tonumber(m), tonumber(d)
  if m <= 2 then y, m = y - 1, m + 12 end
  local n = 365 * y + y // 4 - y // 100 + y // 400 + (153 * (m - 3) + 2) // 5 + d - 719469
  local off = (tonumber(oh) * 60 + tonumber(om)) * 60
  if sign == "-" then off = -off end
  return n * 86400 + tonumber(h) * 3600 + tonumber(mi) * 60 + tonumber(sec) - off
end

local function show()
  local t, now = kopplo.time(), kopplo.now()
  if not t then return end
  local all, price = {}, nil
  for _, day in ipairs{t.midnight, t.tomorrow} do
    for _, p in ipairs(days[day] or {}) do
      all[#all + 1] = p
      if now >= p[1] and now < p[2] then price = p[3] end
    end
  end
  for day in pairs(days) do if day < t.midnight then days[day] = nil end end
  kopplo.series("price", all)
  kopplo.update("price", price)
end

local function fetch(day)
  local t = kopplo.time(day)
  busy = true
  kopplo.http({url = string.format("https://www.elprisetjustnu.se/api/v1/prices/%d/%02d-%02d_%s.json", t.year, t.month, t.day, area)},
    function(res)
      busy = false
      local list = res.status == 200 and kopplo.json_decode(res.body)
      local out = {}
      for _, p in ipairs(type(list) == "table" and list or {}) do
        local a, b = epoch(p.time_start or ""), epoch(p.time_end or "")
        if a and b and type(p.SEK_per_kWh) == "number" then out[#out + 1] = {a, b, p.SEK_per_kWh} end
      end
      if #out > 0 then
        days[day] = out
        kopplo.status()
        show()
        return
      end
      wait_until = kopplo.now() + (res.status == 0 and 60 or 600)   -- no contact: soon again
      if day == kopplo.time().midnight then
        kopplo.status("No prices for today: %s", res.error or res.status)
      end
    end)
end

local function tick()
  local t = kopplo.time()
  if not t then return kopplo.status("Waiting for the clock") end
  show()
  if busy or kopplo.now() < wait_until then return end
  if not days[t.midnight] then
    fetch(t.midnight)
  elseif t.hour >= 13 and not days[t.tomorrow] then   -- tomorrow's prices are published around 13
    fetch(t.tomorrow)
  end
end

kopplo.after(1, tick)
kopplo.every(30, tick)
