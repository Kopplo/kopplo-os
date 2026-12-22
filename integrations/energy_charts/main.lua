local zone = kopplo.setting("zone")
local prices = {}                 -- {start, end, EUR per kWh}
local busy, next_try, fails = false, 0, 0

kopplo.entity{key = "price", name = "Electricity price", unit = "EUR/kWh", class = "monetary"}

local function show()
  local now, price = kopplo.now(), nil
  for _, p in ipairs(prices) do
    if now >= p[1] and now < p[2] then price = p[3] end
  end
  kopplo.update("price", price)
end

local function read(body)
  local d = kopplo.json_decode(body)
  if type(d) ~= "table" or type(d.unix_seconds) ~= "table" or type(d.price) ~= "table" then return nil end
  local out, times = {}, d.unix_seconds
  for i, t in ipairs(times) do
    -- The last period is as long as the one before it.
    local stop = times[i + 1] or (t + (i > 1 and t - times[i - 1] or 3600))
    if d.price[i] then out[#out + 1] = {t, stop, d.price[i] / 1000} end   -- from EUR/MWh
  end
  return #out > 0 and out or nil
end

local function fetch(today, tomorrow)
  local a, b = kopplo.time(today), kopplo.time(tomorrow)
  busy = true
  kopplo.http({url = string.format("https://api.energy-charts.info/price?bzn=%s&start=%d-%02d-%02d&end=%d-%02d-%02d",
    zone, a.year, a.month, a.day, b.year, b.month, b.day)}, function(res)
    busy = false
    local new = res.status == 200 and read(res.body)
    if new then
      prices, fails = new, 0
      next_try = kopplo.now() + 1800
      kopplo.series("price", prices)
      kopplo.status()
    else
      fails = fails + 1
      next_try = kopplo.now() + math.min(120 * 2 ^ fails, 3600)
      kopplo.status("No prices: %s", res.error or res.status)
    end
    show()
  end)
end

local function tick()
  local t = kopplo.time()
  if not t then return kopplo.status("Waiting for the clock") end
  show()
  if busy or kopplo.now() < next_try then return end
  local last = #prices > 0 and prices[#prices][2] or 0
  -- Tomorrow's prices are published early in the afternoon.
  if last < t.tomorrow or (t.hour >= 13 and last <= t.tomorrow) then fetch(t.midnight, t.tomorrow) end
end

kopplo.after(1, tick)
kopplo.every(30, tick)
