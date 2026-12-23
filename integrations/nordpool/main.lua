--@use prices
local area, currency = kopplo.setting("area"), kopplo.setting("currency")
prices{unit = currency .. "/kWh",
  request = function(t) return {url = string.format("https://dataportal-api.nordpoolgroup.com/api/DayAheadPrices?date=%d-%02d-%02d&market=DayAhead&deliveryArea=%s&currency=%s", t.year, t.month, t.day, area, currency)} end,
  use = function(d)
    local out = {}
    for _, p in ipairs(type(d.multiAreaEntries) == "table" and d.multiAreaEntries or {}) do
      local a, b, x = epoch(p.deliveryStart), epoch(p.deliveryEnd), type(p.entryPerArea) == "table" and p.entryPerArea[area]
      if a and b and type(x) == "number" then out[#out + 1] = {a, b, tonumber(string.format("%.5f", x / 1000))} end
    end
    return out
  end}
