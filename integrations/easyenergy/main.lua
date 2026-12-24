--@use prices
local FIELD = {["What you pay"] = "invoicePrice", ["On the exchange, with VAT"] = "priceIncVat", ["On the exchange"] = "price"}
local field = FIELD[kopplo.setting("kind")]
prices{unit = "EUR/kWh", hour = 14,
  request = function(t)
    local n = kopplo.time(t.tomorrow + 7200)
    return {url = string.format("https://price-graph.mijn.easyenergy.com/api/prices?start=%04d-%02d-%02d&end=%04d-%02d-%02d&type=electricity&granularity=hour", t.year, t.month, t.day, n.year, n.month, n.day)}
  end,
  use = function(d)
    local out = {}
    for _, x in ipairs(type(d.prices) == "table" and d.prices or {}) do
      local a, p = epoch(x.from), tonumber(x[field])
      -- The times are those of the clock on the wall, without a zone.
      if a and p then
        local here = kopplo.time(a)
        local off = epoch(string.format("%04d-%02d-%02dT%02d:%02d", here.year, here.month, here.day, here.hour, here.min)) - a
        out[#out + 1] = {a - off, a - off + 3600, p}
      end
    end
    return out
  end}
