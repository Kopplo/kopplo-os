--@use prices
prices{unit = "EUR/kWh", hour = 14,
  request = function(t) return {url = string.format("https://public.api.energyzero.nl/public/v1/prices?energyType=ENERGY_TYPE_ELECTRICITY&date=%02d-%02d-%04d&interval=INTERVAL_HOUR", t.day, t.month, t.year)} end,
  use = function(d)
    local out = {}
    for _, x in ipairs(type(d.base) == "table" and d.base or {}) do
      local a, b, p = epoch(x.start), epoch(x["end"]), tonumber(pick(x, "price.value"))
      if a and b and p then out[#out + 1] = {a, b, tonumber(string.format("%.5f", (p + kopplo.setting("add")) * (1 + kopplo.setting("vat") / 100)))} end
    end
    return out
  end}
