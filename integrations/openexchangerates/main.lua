--@use web
local base, list = trim(kopplo.setting("base")):upper():sub(1, 3), {}
for c in kopplo.setting("currencies"):upper():gmatch("%u%u%u") do if #list < 20 then list[#list + 1] = c end end
poll{who = "Open Exchange Rates", denied = "Open Exchange Rates refuses the app ID", url = "https://openexchangerates.org/api/latest.json?app_id=" .. trim(kopplo.setting("key")) .. "&symbols=" .. base .. "," .. table.concat(list, ","), use = function(d)
  if type(d.rates) ~= "table" then return "not understood" end
  -- The free account counts in dollars only.
  local mine = d.rates[base]
  if type(mine) ~= "number" or mine <= 0 then return "unknown currency " .. base end
  for _, c in ipairs(list) do
    local r = d.rates[c]
    if type(r) == "number" and r > 0 and c ~= base then show(c:lower(), math.floor(mine / r * 10000 + 0.5) / 10000, {name = "1 " .. c .. " costs", unit = base}) end
  end
end}
