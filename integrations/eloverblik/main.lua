--@use session
--@use time
local base = "https://api.eloverblik.dk/customerapi/api/"
local cloud = session{sign_in = function() return {url = base .. "token", headers = {Authorization = "Bearer " .. trim(kopplo.setting("token"))}} end, use = function(d) return type(d.result) == "string" and d.result, 82800 end}
local point = trim(kopplo.setting("point")):gsub("%s", "")
local function day(t) return string.format("%04d-%02d-%02d", t.year, t.month, t.day) end
poll{who = "Eloverblik", denied = "Eloverblik refuses the token", every = 10800, max_body = 262144, request = function()
  local t = kopplo.time()
  if not t then return {skip = true} end
  return {url = base .. "meterdata/gettimeseries/" .. t.year - (t.month == 1 and 1 or 0) .. "-01-01/" .. day(t) .. "/Day", json = {meteringPoints = {meteringPoint = {point}}}, max_body = 262144}
end, ask = function(r, done)
  if not r.url then return done(nil, {status = 0, error = "the clock is not set yet"}) end
  cloud(r, done)
end, use = function(d)
  local all = pick(d, "result.1.MyEnergyData_MarketDocument.TimeSeries")
  if type(all) ~= "table" then return tostring(pick(d, "result.1.errorText") or "not understood") end
  local now, days = kopplo.time(), {}
  for _, s in ipairs(all) do
    for _, p in ipairs(type(s.Period) == "table" and s.Period or {}) do
      local a = epoch(pick(p, "timeInterval.start"))
      for _, x in ipairs(type(p.Point) == "table" and p.Point or {}) do
        local n, q = tonumber(x.position), tonumber(x["out_Quantity.quantity"])
        -- A02: not there; A05: not whole yet.
        if a and n and q and x["out_Quantity.quality"] ~= "A02" and x["out_Quantity.quality"] ~= "A05" then
          local t = kopplo.time(a + (n - 1) * 86400 + 43200)
          days[#days + 1] = {day(t), q, t}
        end
      end
    end
  end
  table.sort(days, function(a, b) return a[1] < b[1] end)
  local last, month, year = days[#days], 0, 0
  for _, x in ipairs(days) do
    if x[3].year == now.year then year = year + x[2] if x[3].month == now.month then month = month + x[2] end end
  end
  local function round(x) return tonumber(string.format("%.2f", x)) end
  show("day", last and round(last[2]), {name = "The last whole day", unit = "kWh", class = "energy"})
  show("date", last and last[1] or "None", {name = "The last whole day, date", type = "sensor"})
  show("month", round(month), {name = "This month", unit = "kWh", class = "energy"})
  show("year", round(year), {name = "This year", unit = "kWh", class = "energy"})
end}
