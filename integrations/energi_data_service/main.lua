--@use prices
local area = kopplo.setting("area")
prices{unit = "DKK/kWh", both = true,
  request = function() return {max_body = 131072, url = "https://api.energidataservice.dk/dataset/DayAheadPrices?start=StartOfDay&end=StartOfDay%2BP2D&sort=TimeUTC&columns=TimeUTC,DayAheadPriceDKK&filter=%7B%22PriceArea%22:%22" .. area .. "%22%7D"} end,
  use = function(d)
    local out, r = {}, type(d.records) == "table" and d.records or {}
    for i, p in ipairs(r) do
      local a = epoch(p.TimeUTC)
      local next = r[i + 1] and epoch(r[i + 1].TimeUTC)
      if a and type(p.DayAheadPriceDKK) == "number" then out[#out + 1] = {a, next and next > a and next - a <= 3600 and next or a + 900, tonumber(string.format("%.5f", p.DayAheadPriceDKK / 1000))} end
    end
    return out
  end}
