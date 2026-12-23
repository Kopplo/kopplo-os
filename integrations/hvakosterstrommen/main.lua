--@use prices
prices{unit = "NOK/kWh",
  request = function(t) return {url = string.format("https://www.hvakosterstrommen.no/api/v1/prices/%d/%02d-%02d_%s.json", t.year, t.month, t.day, kopplo.setting("area"))} end,
  use = function(d)
    local out = {}
    for _, p in ipairs(d) do
      local a, b = epoch(p.time_start), epoch(p.time_end)
      if a and b and type(p.NOK_per_kWh) == "number" then out[#out + 1] = {a, b, p.NOK_per_kWh} end
    end
    return out
  end}
