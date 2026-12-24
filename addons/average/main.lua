local list, unit = {}, kopplo.setting("unit")
local class = ({["°C"] = "temperature", ["°F"] = "temperature", W = "power", kW = "power", kWh = "energy", A = "current", V = "voltage"})[unit]
if unit == "none" then unit = nil end
for _, k in ipairs{"a", "b", "c", "d", "e", "f"} do
  local id = kopplo.setting(k)
  if id and id ~= "" then list[#list + 1] = id end
end
for _, n in ipairs{{"mean", "Mean"}, {"lowest", "Lowest"}, {"highest", "Highest"}, {"sum", "Sum"}} do kopplo.entity{key = n[1], name = n[2], unit = unit, class = class} end
kopplo.entity{key = "count", name = "Values that answer"}
local function look()
  local n, sum, low, high = 0, 0, nil, nil
  for _, id in ipairs(list) do
    local v = kopplo.get(id)
    if type(v) == "number" then n, sum, low, high = n + 1, sum + v, math.min(low or v, v), math.max(high or v, v) end
  end
  kopplo.status(n == 0 and "None of the values answers" or nil)
  local function round(v) return v and math.floor(v * 100 + 0.5) / 100 end
  kopplo.update("mean", n > 0 and round(sum / n) or nil)
  kopplo.update("lowest", low)
  kopplo.update("highest", high)
  kopplo.update("sum", n == #list and round(sum) or nil)          -- a sum with one missing would be wrong
  kopplo.update("count", n)
end
for _, id in ipairs(list) do kopplo.on_change(id, look) end
kopplo.after(1, look)
kopplo.every(60, look)
