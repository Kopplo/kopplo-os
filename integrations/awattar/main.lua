--@use prices
local host = kopplo.setting("country") == "Austria" and "api.awattar.at" or "api.awattar.de"
prices{unit = "EUR/kWh", hour = 14,
  request = function(t) return {url = string.format("https://%s/v1/marketdata?start=%d000&end=%d000", host, t.midnight, t.tomorrow)} end,
  use = function(d)
    local out = {}
    for _, x in ipairs(type(d.data) == "table" and d.data or {}) do
      local a, b, p = tonumber(x.start_timestamp), tonumber(x.end_timestamp), tonumber(x.marketprice)
      if a and b and p then out[#out + 1] = {a // 1000, b // 1000, tonumber(string.format("%.5f", (p / 1000 + kopplo.setting("add") / 100) * (1 + kopplo.setting("vat") / 100)))} end
    end
    return out
  end}
