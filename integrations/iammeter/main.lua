--@use web
local host = "http://" .. trim(kopplo.setting("address"))

local function row(r, key, name)
  show_all(r, {{"1", "voltage" .. key, "Voltage" .. name, "V", "voltage"}, {"2", "current" .. key, "Current" .. name, "A", "current"}, {"3", "power" .. key, "Power" .. name, "W", "power"},
    {"4", "bought" .. key, "Energy bought" .. name, "kWh", "energy"}, {"5", "sold" .. key, "Energy sold" .. name, "kWh", "energy"}})
end
poll{who = "The meter", url = host .. "/api/monitorjson", use = function(d)
  if type(d.Data) == "table" and #d.Data >= 5 then return row(d.Data, "", "") end
  if type(d.Datas) ~= "table" or #d.Datas == 0 then return "not understood" end
  local p, i, o = 0, 0, 0
  for n = 1, math.min(#d.Datas, 3) do
    local r = d.Datas[n]
    row(r, "_" .. n, ", phase " .. n)
    p, i, o = p + (tonumber(r[3]) or 0), i + (tonumber(r[4]) or 0), o + (tonumber(r[5]) or 0)
  end
  local all = d.Datas[4]                                          -- newer firmware has the sum by itself
  if type(all) == "table" then p, i, o = all[3] or p, all[4] or i, all[5] or o end
  local function round(x) return tonumber(string.format("%.3f", x)) end
  show("power", round(p), {name = "Power from the grid", unit = "W", class = "power"})
  show("bought", round(i), {name = "Energy bought", unit = "kWh", class = "energy"})
  show("sold", round(o), {name = "Energy sold", unit = "kWh", class = "energy"})
end}
