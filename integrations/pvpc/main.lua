--@use prices
local field = kopplo.setting("area") == "Ceuta, Melilla" and "CYM" or "PCB"
prices{unit = "EUR/kWh", hour = 21,
  request = function(t) return {url = string.format("https://api.esios.ree.es/archives/70/download_json?locale=es&date=%04d-%02d-%02d", t.year, t.month, t.day), max_body = 131072} end,
  use = function(d)
    local out = {}
    for i, x in ipairs(type(d.PVPC) == "table" and d.PVPC or {}) do
      local day, m, y = tostring(x.Dia):match("^(%d+)/(%d+)/(%d+)$")
      local p = tonumber((tostring(x[field]):gsub("%.", ""):gsub(",", ".")))
      local noon = y and epoch(string.format("%s-%s-%sT12:00:00", y, m, day))
      local t = noon and kopplo.time(noon)
      if t and p then out[#out + 1] = {t.midnight + (i - 1) * 3600, t.midnight + i * 3600, tonumber(string.format("%.5f", p / 1000))} end
    end
    return out
  end}
