--@use web
--@use departures
local url = trim(kopplo.setting("url")):gsub("^webcal://", "https://")
local HORIZON, events = 60 * 86400, {}
local DAY = {MO = 1, TU = 2, WE = 3, TH = 4, FR = 5, SA = 6, SU = 7}
local function clean(s) return trim((s:gsub("\\n", " "):gsub("\\N", " "):gsub("\\([,;\\])", "%1"))) end
-- "20261224", "20261224T073000" or "...Z": seconds since 1970, and whether it is a whole day.
local function moment(s)
  local y, m, d, rest = s:match("^(%d%d%d%d)(%d%d)(%d%d)(.*)$")
  if not y then return nil end
  local h, mi, z = rest:match("^T(%d%d)(%d%d)%d*(Z?)")
  local text = y .. "-" .. m .. "-" .. d .. "T" .. (h or "00") .. ":" .. (mi or "00") .. ":00" .. (z or "")
  if z == "Z" then return epoch(text), false end
  return wall(text), not h
end
-- The same time of the day n days, months or years later, also over a change to summer time.
local function later(t, days, months)
  local d = kopplo.time(t)
  local month = d.month - 1 + months
  local year = d.year + month // 12
  month = month % 12 + 1
  local at = epoch(string.format("%04d-%02d-%02dT%02d:%02d:00", year, month, d.day, d.hour, d.min))
  local x = kopplo.time(at)
  if months > 0 and x and epoch(string.format("%04d-%02d-01T00:00:00", year, month)) // 86400 + d.day - 1 ~= at // 86400 then return nil end
  local w = kopplo.time(at + days * 86400)
  if not w then return nil end
  -- Back from the reckoning in days to the clock on the wall.
  local off = epoch(string.format("%04d-%02d-%02dT%02d:%02d:00", w.year, w.month, w.day, w.hour, w.min)) - (at + days * 86400)
  local guess = at + days * 86400 - off
  local g = kopplo.time(guess)
  local again = epoch(string.format("%04d-%02d-%02dT%02d:%02d:00", g.year, g.month, g.day, g.hour, g.min)) - guess
  return at + days * 86400 - again
end
local function add(e, t, now) if t and t + e.long > now - 3600 and t < now + HORIZON and not e.except[t] then events[#events + 1] = {t, t + e.long, e.name, e.whole} end end
local function take(e, now)
  if not e.start or not e.name then return end
  local long = e.stop and e.stop - e.start or e.whole and 86400 or 0
  local x = {long = math.max(long, 0), name = e.name, whole = e.whole, except = e.except}
  if not e.rule then return add(x, e.start, now) end
  local rule = {}
  for k, v in e.rule:gmatch("([%a]+)=([^;]+)") do rule[k] = v end
  local step, left, ends = math.max(1, tonumber(rule.INTERVAL) or 1), tonumber(rule.COUNT), rule["UNTIL"] and (moment(rule["UNTIL"]) or 0) + (#rule["UNTIL"] == 8 and 86399 or 0)
  local far = now + HORIZON
  if ends and ends < far then far = ends end
  local unit = rule.FREQ
  local days = {}
  for d in (unit == "WEEKLY" and rule.BYDAY or ""):gmatch("%a%a") do days[#days + 1] = DAY[d] end
  local first = kopplo.time(e.start)
  if not first then return end
  if #days == 0 then days[1] = first.wday end
  table.sort(days)
  local i = 0
  -- Old series without a number of times start close to today.
  if not left then
    if unit == "DAILY" then i = math.max(0, (now - e.start) // (86400 * step) - 1)
    elseif unit == "WEEKLY" then i = math.max(0, (now - e.start) // (604800 * step) - 1)
    elseif unit == "MONTHLY" then i = math.max(0, (now - e.start) // (2678400 * step) - 1)
    elseif unit == "YEARLY" then i = math.max(0, (now - e.start) // (31622400 * step) - 1) end
  end
  for _ = 1, 400 do
    if unit == "WEEKLY" then
      for _, d in ipairs(days) do
        local t = later(e.start, i * 7 * step + d - first.wday, 0)
        if t and t >= e.start then
          if t > far or left and left <= 0 then return end
          left = left and left - 1
          add(x, t, now)
        end
      end
    else
      local t = unit == "DAILY" and later(e.start, i * step, 0) or unit == "MONTHLY" and later(e.start, 0, i * step) or unit == "YEARLY" and later(e.start, 0, i * step * 12)
      if t then
        if t > far or left and left <= 0 then return end
        left = left and left - 1
        add(x, t, now)
      elseif unit ~= "MONTHLY" and unit ~= "YEARLY" then return end
    end
    i = i + 1
  end
end
local words = {}
for w in tostring(option("words") or ""):gmatch("[^,]+") do if trim(w) ~= "" then words[#words + 1] = trim(w) end end
local ready = false
local function tell()
  local now, d = kopplo.now(), kopplo.time()
  if not d or not ready then return end
  local after = kopplo.time(d.tomorrow + 90000).midnight
  local function clock(e) local t = kopplo.time(e[1]) return e[4] and e[3] or string.format("%02d:%02d %s", t.hour, t.min, e[3]) end
  local on, today, tomorrow, next_one = nil, {}, {}, nil
  for _, e in ipairs(events) do
    if e[1] <= now and e[2] > now then on = on or e end
    if e[1] > now and not next_one then next_one = e end
    if e[1] < d.tomorrow and e[2] > d.midnight and (e[2] > now or e[1] >= d.midnight) then today[#today + 1] = clock(e) end
    if e[1] < after and e[2] > d.tomorrow then tomorrow[#tomorrow + 1] = clock(e) end
  end
  show("on", on ~= nil, {name = "Something is on now", type = "binary_sensor"})
  show("now", on and on[3] or "", {name = "On now", type = "sensor"})
  show("today", table.concat(today, ", "):sub(1, 250), {name = "Today", type = "sensor"})
  show("tomorrow", table.concat(tomorrow, ", "):sub(1, 250), {name = "Tomorrow", type = "sensor"})
  show("next", next_one and next_one[3] or "", {name = "Next", type = "sensor"})
  local n = next_one and kopplo.time(next_one[1])
  show("next_at", n and string.format(next_one[4] and "%04d-%02d-%02d" or "%04d-%02d-%02d %02d:%02d", n.year, n.month, n.day, n.hour, n.min) or "", {name = "Next, starts", type = "sensor"})
  show("next_in", next_one and (next_one[1] - now) // 60, {name = "Next, starts in", unit = "min", class = "duration"})
  for i, w in ipairs(words) do
    local days
    for _, e in ipairs(events) do
      if not days and e[2] > now and e[3]:lower():find(w:lower(), 1, true) then days = math.max(0, (e[1] - d.midnight + 43200) // 86400) end
    end
    show("word_" .. i, days, {name = w .. ", days until", unit = "d", class = "duration"})
    show("word_" .. i .. "_tomorrow", days == 1, {name = w .. " tomorrow", type = "binary_sensor"})
  end
end
poll{who = "The calendar", every = option("interval"), ask = function(r, done)
  kopplo.http({url = r.url, timeout = 30, max_body = 262144}, function(res)
    local ok = res.status == 200 and res.body:find("BEGIN:VCALENDAR", 1, true)
    if (res.status == 301 or res.status == 302) then res = {status = res.status, error = "the link has moved; open it in a browser and copy the new one"} end
    done(ok and {text = res.body} or nil, res)
  end)
end, url = url, use = function(d)
  local now = kopplo.now()
  if not now then return "the clock is not set yet" end
  events = {}
  local e, held
  local function line(l)
    local name, value = l:match("^([%a%-]+)[^:]-:(.*)$")
    if l:find('^[%a%-]+;[^:]*"') then name, value = l:match('^([%a%-]+);.-":(.*)$') end
    if l == "BEGIN:VEVENT" then e = {except = {}} elseif l == "END:VEVENT" and e then take(e, now) e = nil
    elseif e and name == "DTSTART" then e.start, e.whole = moment(value) elseif e and name == "DTEND" then e.stop = moment(value)
    elseif e and name == "SUMMARY" then e.name = clean(value):sub(1, 80) elseif e and name == "RRULE" then e.rule = value
    elseif e and name == "STATUS" and value == "CANCELLED" then e.start = nil
    elseif e and name == "EXDATE" then for x in value:gmatch("[^,]+") do local t = moment(x) if t then e.except[t] = true end end end
  end
  -- A line that begins with a space belongs to the one before.
  for l in d.text:gmatch("[^\r\n]+") do
    if l:find("^[ \t]") and held then held = #held < 400 and held .. l:sub(2) or held else if held then line(held) end held = l end
  end
  if held then line(held) end
  table.sort(events, function(a, b) return a[1] < b[1] end)
  ready = true
  tell()
end}
kopplo.every(60, tell)
