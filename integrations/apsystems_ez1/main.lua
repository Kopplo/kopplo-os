--@use web
local host = "http://" .. trim(kopplo.setting("address"))
if not host:match(":%d+$") then host = host .. ":8050" end
local again
poll{who = "The inverter", url = host .. "/getOutputData", use = function(d)
  local x = d.data
  if type(x) ~= "table" or type(x.p1) ~= "number" then return "not understood" end
  local function sum(a, b) return tonumber(string.format("%.5f", (x[a] or 0) + (x[b] or 0))) end
  show("solar", sum("p1", "p2"), {name = "Solar power", unit = "W", class = "power"})
  show_all(x, {{"p1", "solar_1", "Solar power, panel 1", "W", "power"}, {"p2", "solar_2", "Solar power, panel 2", "W", "power"}})
  show("solar_today", sum("e1", "e2"), {name = "Solar energy today", unit = "kWh", class = "energy"})
  show("solar_total", sum("te1", "te2"), {name = "Solar energy in total", unit = "kWh", class = "energy"})
end}
again = poll{who = "The inverter", url = host .. "/getMaxPower", every = 300, first = 4, keys = {limit = true}, use = function(d)
  local w = tonumber(pick(d, "data.maxPower"))
  if not w then return "not understood" end
  show("limit", w, {name = "Highest power", unit = "W", class = "power", type = "number", min = 30, max = 960, step = 10, on_set = function(v) order({url = host .. "/setMaxPower?p=" .. math.floor(v)}, "Highest power", again) end})
end}
local on
on = poll{who = "The inverter", url = host .. "/getOnOff", every = 300, first = 7, keys = {on = true}, use = function(d)
  local s = tostring(pick(d, "data.status") or "")
  if s == "" then return "not understood" end
  show("on", s:match("^0") ~= nil, {name = "On", type = "switch", on_set = function(v) order({url = host .. "/setOnOff?status=" .. (v and 0 or 1)}, "On", on) end})
end}
