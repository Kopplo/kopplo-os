--@use web
local host = "http://" .. trim(kopplo.setting("address"))

local names = {}
poll{who = "The IoTaWatt", url = host .. "/query?show=series", every = 3600, keys = {}, use = function(d)
  if type(d.series) ~= "table" then return "not understood" end
  names = {}
  for _, s in ipairs(d.series) do if s.unit == "Watts" and tostring(s.name):match("^[%w_]+$") and #names < 24 then names[#names + 1] = s.name end end
  if #names == 0 then return "no circuits" end
end}
local function ask(unit, begin, use) return {who = "The IoTaWatt", first = 4, request = function()
  if #names == 0 then return {skip = true} end
  local what = {}
  for i, n in ipairs(names) do what[i] = n .. "." .. unit end
  return {url = host .. "/query?select=[" .. table.concat(what, ",") .. "]&begin=" .. begin .. "&end=s&group=all&format=json&header=no"}
end, use = function(d)
  if type(d[1]) ~= "table" then return "not understood" end
  for i, n in ipairs(names) do if type(d[1][i]) == "number" then use(key_of(n), n:gsub("_", " "), d[1][i]) end end
end} end
poll(ask("watts.d1", "s-" .. math.floor(option("interval")) .. "s", function(k, n, x) show(k .. "_power", x, {name = n .. ": power", unit = "W", class = "power"}) end))
local day = ask("wh.d1", "d", function(k, n, x) show(k .. "_today", tonumber(string.format("%.3f", x / 1000)), {name = n .. ": energy today", unit = "kWh", class = "energy"}) end)
day.every, day.keys = 120, {}
poll(day)
