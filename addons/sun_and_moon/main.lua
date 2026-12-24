local lat, lon = kopplo.setting("latitude"), kopplo.setting("longitude")
local rad, deg = math.rad, math.deg
for _, e in ipairs{{"up", "Sun is up", type = "binary_sensor"}, {"height", "Height of the sun", unit = "°"}, {"direction", "Direction of the sun", unit = "°"}, {"rises", "Sun rises", class = "timestamp"}, {"sets", "Sun sets", class = "timestamp"},
  {"length", "Length of the day", unit = "h", class = "duration"}, {"moon", "Moon", type = "text"}, {"lit", "Moon that is lit", unit = "%"}, {"season", "Season", type = "text"}} do
  kopplo.entity{key = e[1], name = e[2], type = e.type, unit = e.unit, class = e.class}
end
-- Height and direction of the sun, good to about 0.02 degrees (the short formulas of the Astronomical Almanac).
local function sun(t)
  local n = t / 86400 - 10957.5
  local g, q = rad((357.529 + 0.98560028 * n) % 360), (280.459 + 0.98564736 * n) % 360
  local l, e = rad(q + 1.915 * math.sin(g) + 0.020 * math.sin(2 * g)), rad(23.439 - 0.00000036 * n)
  local up, right = math.asin(math.sin(e) * math.sin(l)), math.atan(math.cos(e) * math.sin(l), math.cos(l))
  local hour = rad((18.697374558 + 24.06570982441908 * n) % 24 * 15 + lon) - right
  local la = rad(lat)
  local h = math.asin(math.sin(la) * math.sin(up) + math.cos(la) * math.cos(up) * math.cos(hour))
  local a = math.atan(-math.sin(hour), math.tan(up) * math.cos(la) - math.sin(la) * math.cos(hour))
  return deg(h), deg(a) % 360, deg(l) % 360
end
-- The next time after `from` when the sun passes -0.833 degrees, upwards or downwards; nil when it does not within two days.
local function passes(from, upwards)
  local was = sun(from) + 0.833
  for t = from + 1200, from + 172800, 1200 do
    local h = sun(t) + 0.833
    if (h > 0) ~= (was > 0) and (h > 0) == upwards then
      local a, b = t - 1200, t
      for _ = 1, 11 do
        local m = (a + b) / 2
        if ((sun(m) + 0.833) > 0) == upwards then b = m else a = m end
      end
      return math.floor(b + 0.5)
    end
    was = h
  end
end
local MOON = {"New moon", "Waxing crescent", "First quarter", "Waxing gibbous", "Full moon", "Waning gibbous", "Last quarter", "Waning crescent"}
local day, rises, sets
local function look()
  local t, now = kopplo.time(), kopplo.now()
  if not t then return end
  local h, a, l = sun(now)
  kopplo.update("up", h > -0.833)
  kopplo.update("height", math.floor(h * 10 + 0.5) / 10)
  kopplo.update("direction", math.floor(a * 10 + 0.5) / 10 % 360)
  if not rises or rises <= now then rises = passes(now, true) or nil end
  if not sets or sets <= now then sets = passes(now, false) or nil end
  kopplo.update("rises", rises)
  kopplo.update("sets", sets)
  if day == t.midnight then return end
  day = t.midnight
  -- The sun's height over the whole day, in steps of five minutes.
  local up = 0
  for x = t.midnight, t.tomorrow - 1, 300 do if sun(x) > -0.833 then up = up + 1 end end
  kopplo.update("length", math.floor(up / 12 * 10 + 0.5) / 10)
  local d = now / 86400 - 10957.5
  local s = rad((357.529 + 0.98560028 * d) % 360)
  local m, f = rad((134.963 + 13.06499295 * d) % 360), rad((93.272 + 13.22935 * d) % 360)
  local e = rad((297.850 + 12.19074912 * d) % 360)
  local angle = (deg(e) + 6.289 * math.sin(m) - 2.1 * math.sin(s) + 1.274 * math.sin(2 * e - m) + 0.658 * math.sin(2 * e) - 0.114 * math.sin(2 * f)) % 360
  kopplo.update("moon", MOON[math.floor(angle / 45 + 0.5) % 8 + 1])
  kopplo.update("lit", math.floor((1 - math.cos(rad(angle))) * 50 + 0.5))
  local q = math.floor(l / 90) % 4 + 1
  if lat < 0 then q = (q + 1) % 4 + 1 end
  kopplo.update("season", ({"Spring", "Summer", "Autumn", "Winter"})[q])
end
kopplo.every(60, look)
kopplo.after(1, look)
