--@use web
--@use time
local country, region, days, from = trim(kopplo.setting("country")):upper(), trim(option("region") or ""):upper(), {}, nil
local function tell()
  local now = kopplo.time()
  if not now or not from then return end
  local today = string.format("%04d-%02d-%02d", now.year, now.month, now.day)
  local t = kopplo.time(now.tomorrow + 43200)
  local tomorrow = string.format("%04d-%02d-%02d", t.year, t.month, t.day)
  local next_one
  for _, x in ipairs(days) do if x[1] > today and not next_one then next_one = x end end
  local function name(day) for _, x in ipairs(days) do if x[1] == day then return x[2] end end return "" end
  show("today", name(today) ~= "", {name = "Holiday today", type = "binary_sensor"})
  show("today_name", name(today), {name = "Today", type = "sensor"})
  show("tomorrow", name(tomorrow) ~= "", {name = "Holiday tomorrow", type = "binary_sensor"})
  show("workday", now.wday < 6 and name(today) == "", {name = "Working day today", type = "binary_sensor"})
  show("workday_tomorrow", t.wday < 6 and name(tomorrow) == "", {name = "Working day tomorrow", type = "binary_sensor"})
  show("next_name", next_one and next_one[2] or "", {name = "Next holiday", type = "sensor"})
  show("next_date", next_one and next_one[1] or "", {name = "Next holiday, date", type = "sensor"})
  show("next_days", next_one and (epoch(next_one[1] .. "T12:00:00") - epoch(today .. "T12:00:00")) // 86400, {name = "Days until the next holiday", unit = "d", class = "duration"})
end
poll{who = "date.nager.at", every = 86400, line = contact(), ask = function(r, done)
  local now = kopplo.time()
  if not now then return done(nil, {status = 0, error = "the clock is not set yet"}) end
  local all = {}
  request({url = r.url .. now.year .. "/" .. country}, function(a, res)
    if not a then return done(nil, res) end
    request({url = r.url .. now.year + 1 .. "/" .. country}, function(b)
      for _, l in ipairs{a, b or {}} do for _, x in ipairs(l) do all[#all + 1] = x end end
      done(all, res)
    end)
  end)
end, url = "https://date.nager.at/api/v3/PublicHolidays/", use = function(d)
  local list = {}
  for _, x in ipairs(d) do
    local here = x.global ~= false
    for _, c in ipairs(type(x.counties) == "table" and x.counties or {}) do here = here or c == region end
    if type(x.date) == "string" and here then list[#list + 1] = {x.date, x.localName or x.name} end
  end
  if not list[1] then return "no holidays for that country" end
  table.sort(list, function(a, b) return a[1] < b[1] end)
  days, from = list, true
  tell()
end}
kopplo.every(600, tell)
