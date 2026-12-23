-- Electricity prices for today and tomorrow, asked once a day each.
-- prices{unit = "SEK/kWh", request = function(day) return {url = ...} end, use = function(d) return {{start, end, price}, ...} end}
-- day is the table of kopplo.time() for the day that is asked. hour: when tomorrow's prices come (13). both: one answer has both days.
--@use web
--@use time
local function prices(p)
  local days, busy, wait_until = {}, false, 0
  kopplo.entity{key = "price", name = "Electricity price", unit = p.unit, class = "monetary"}
  local function display()
    local t, now = kopplo.time(), kopplo.now()
    local all, price = {}, nil
    for _, day in ipairs{t.midnight, t.tomorrow} do
      for _, x in ipairs(days[day] or {}) do
        all[#all + 1] = x
        if now >= x[1] and now < x[2] then price = x[3] end
      end
    end
    for day in pairs(days) do if day < t.midnight then days[day] = nil end end
    kopplo.series("price", all)
    kopplo.update("price", price)
  end
  local function fetch(day)
    busy = true
    request(p.request(kopplo.time(day)), function(d, res)
      busy = false
      local t = kopplo.time()
      local list, new = d and p.use(d) or {}, {}
      table.sort(list, function(a, b) return a[1] < b[1] end)
      for _, x in ipairs(list) do
        local at = p.both and (x[1] >= t.tomorrow and t.tomorrow or x[1] >= t.midnight and t.midnight) or not p.both and day
        if at then new[at] = new[at] or {} table.insert(new[at], x) end
      end
      for at, l in pairs(new) do days[at] = l end
      if days[t.midnight] then kopplo.status() end
      if new[day] then return display() end
      wait_until = kopplo.now() + (res.status == 0 and 60 or 600)      -- no contact: soon again
      if day == t.midnight then kopplo.status("No prices for today: %s", res.error or (res.status == 200 and "not understood" or "HTTP " .. res.status)) end
    end)
  end
  local function tick()
    local t = kopplo.time()
    if not t then return kopplo.status("Waiting for the clock") end
    display()
    if busy or kopplo.now() < wait_until then return end
    if not days[t.midnight] then fetch(t.midnight)
    elseif t.hour >= (p.hour or 13) and not days[t.tomorrow] then fetch(t.tomorrow) end
  end
  kopplo.after(1, tick)
  kopplo.every(30, tick)
end
