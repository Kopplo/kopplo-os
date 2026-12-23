--@use web
--@use time
local key = option("api_key")
local function number(x) return (string.format("%.2f", x):gsub("%.?0+$", "")) end
local function url(direction, size)
  return string.format("https://api.forecast.solar/%sestimate/%.4f/%.4f/%s/%s/%s?time=iso8601", key and trim(key):gsub("%W", "") .. "/" or "", kopplo.setting("latitude"), kopplo.setting("longitude"),
    number(option("tilt") or 35), number(direction), number(size))
end
local roofs = {url(option("direction") or 0, kopplo.setting("size"))}
if option("more_size") and option("more_direction") then roofs[2] = url(option("more_direction"), option("more_size")) end
local got = {}
local function sum()
  local watts, days = {}, {}
  for i = 1, #roofs do
    if not got[i] then return end
    for t, w in pairs(got[i].watts) do watts[t] = (watts[t] or 0) + w end
    for day, wh in pairs(got[i].days) do days[#days + 1] = {day, wh} end
  end
  local times, periods, now = {}, {}, kopplo.now() or 0
  for t in pairs(watts) do times[#times + 1] = t end
  table.sort(times)
  for i, t in ipairs(times) do
    local stop = times[i + 1] or t + 3600
    if stop - t > 7200 then stop = t + 3600 end              -- the night between two days
    if stop > now and #periods < 60 then periods[#periods + 1] = {t, stop, watts[t]} end
  end
  local power = 0
  for _, p in ipairs(periods) do if p[1] <= now and p[2] > now then power = p[3] end end
  show("power", power, {name = "Solar power now, forecast", unit = "W", class = "power"})
  show("power_forecast", power, {name = "Solar power forecast", unit = "W", class = "power"})
  kopplo.series("power_forecast", periods)
  local function on(offset)
    local d, all = kopplo.time(now + offset * 86400), nil
    if not d then return nil end
    local name = string.format("%04d-%02d-%02d", d.year, d.month, d.day)
    for _, x in ipairs(days) do if x[1] == name then all = (all or 0) + x[2] end end
    return all and all / 1000
  end
  show("today", on(0), {name = "Solar energy today, forecast", unit = "kWh", class = "energy"})
  show("tomorrow", on(1), {name = "Solar energy tomorrow, forecast", unit = "kWh", class = "energy"})
end
for i, address in ipairs(roofs) do
  poll{who = "Forecast.Solar", every = 3600, first = i * 2, url = address, use = function(d)
    local r = d.result
    if type(r) ~= "table" or type(r.watts) ~= "table" or type(r.watt_hours_day) ~= "table" then return pick(d, "message.text") or "not understood" end
    local watts = {}
    for text, w in pairs(r.watts) do local t = epoch(text) if t and tonumber(w) then watts[t] = w end end
    got[i] = {watts = watts, days = r.watt_hours_day}
    sum()
  end}
end
