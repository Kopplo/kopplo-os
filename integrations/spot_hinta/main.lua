--@use prices
local key = kopplo.setting("vat") and "PriceWithTax" or "PriceNoTax"
prices{unit = "EUR/kWh", both = true, hour = 14,
  request = function() return {url = "https://api.spot-hinta.fi/TodayAndDayForward?region=" .. kopplo.setting("area")} end,
  use = function(d)
    local out = {}
    for _, p in ipairs(d) do
      local a = epoch(p.DateTime)
      if a and type(p[key]) == "number" then out[#out + 1] = {a, a + 3600, p[key]} end
    end
    table.sort(out, function(a, b) return a[1] < b[1] end)
    for i = 1, #out - 1 do if out[i + 1][1] > out[i][1] and out[i + 1][1] - out[i][1] < 3600 then out[i][2] = out[i + 1][1] end end
    if #out > 1 and out[#out][1] - out[#out - 1][1] < 3600 then out[#out][2] = 2 * out[#out][1] - out[#out - 1][1] end
    return out
  end}
