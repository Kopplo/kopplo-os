--@use prices
prices{unit = "EUR/kWh", both = true, hour = 17,
  request = function() return {url = "https://apis.smartenergy.at/market/v1/price"} end,
  use = function(d)
    local out, long = {}, (tonumber(d.interval) or 15) * 60
    for _, x in ipairs(type(d.data) == "table" and d.data or {}) do
      local a, p = epoch(x.date), tonumber(x.value)
      if a and p then out[#out + 1] = {a, a + long, tonumber(string.format("%.5f", p / 100 / (kopplo.setting("net") and 1.2 or 1)))} end
    end
    return out
  end}
