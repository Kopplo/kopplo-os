--@use web
--@use time
local FIELD = ({["Most likely"] = "pv_estimate", Careful = "pv_estimate10", Hopeful = "pv_estimate90"})[kopplo.setting("which")]
local roofs, got = {trim(kopplo.setting("site"))}, {}
if option("site2") then roofs[2] = trim(option("site2")) end
local function tell()
  local now = kopplo.time()
  local t = kopplo.now()
  if not now or not got[1] then return end
  local sums = {}
  for _, l in pairs(got) do for _, x in ipairs(l) do sums[x[1]] = sums[x[1]] or {x[1], x[2], 0} sums[x[1]][3] = sums[x[1]][3] + x[3] end end
  local list, today, left, tomorrow, power, after = {}, 0, 0, 0, 0, kopplo.time(now.tomorrow + 90000).midnight
  for _, x in pairs(sums) do list[#list + 1] = x end
  table.sort(list, function(a, b) return a[1] < b[1] end)
  local ahead = {}
  for _, x in ipairs(list) do
    local e = x[3] * (x[2] - x[1]) / 3600
    if x[1] >= now.midnight and x[1] < now.tomorrow then
      today = today + e
      if x[2] > t then left = left + e * math.min(1, (x[2] - t) / (x[2] - x[1])) end
    elseif x[1] >= now.tomorrow and x[1] < after then tomorrow = tomorrow + e end
    if x[1] <= t and x[2] > t then power = x[3] end
    if x[2] > t then ahead[#ahead + 1] = {x[1], x[2], x[3] * 1000} end
  end
  local function kwh(x) return tonumber(string.format("%.2f", x)) end
  show("power_forecast", power * 1000 // 1, {name = "Solar power forecast", unit = "W", class = "power"})
  kopplo.series("power_forecast", ahead)
  show("left", kwh(left), {name = "Solar energy left today, forecast", unit = "kWh", class = "energy"})
  show("tomorrow", kwh(tomorrow), {name = "Solar energy tomorrow, forecast", unit = "kWh", class = "energy"})
end
for i, site in ipairs(roofs) do
  -- The free account allows ten questions a day, for all roofs together.
  poll{who = "Solcast", denied = "Solcast refuses the key", every = #roofs * 10800, first = i * 3, max_body = 131072, url = "https://api.solcast.com.au/rooftop_sites/" .. site .. "/forecasts?format=json&hours=48", headers = {Authorization = "Bearer " .. trim(kopplo.setting("key"))}, use = function(d)
    if type(d.forecasts) ~= "table" then return "not understood" end
    local list, now = {}, kopplo.now()
    for _, x in ipairs(got[i] or {}) do if x[2] <= now and x[1] > now - 86400 then list[#list + 1] = x end end      -- the hours that have been
    for _, x in ipairs(d.forecasts) do
      local b, long = epoch(x.period_end), (tonumber(tostring(x.period):match("PT(%d+)M")) or 30) * 60
      if b and tonumber(x[FIELD]) and b > now then list[#list + 1] = {b - long, b, x[FIELD]} end
    end
    got[i] = list
    tell()
  end}
end
kopplo.every(300, tell)
