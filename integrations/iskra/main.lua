--@use web
local host = "http://" .. trim(kopplo.setting("address"))
local headers = option("user") and {cookie = "Authorization=Basic " .. kopplo.base64(kopplo.setting("user") .. ":" .. (option("password") or ""))} or nil
local index = kopplo.setting("device") // 1
local FACTOR = {k = 1000, M = 1e6, m = 0.001}
local function number(x)
  local v, unit = x, nil
  if type(x) == "table" then v, unit = x.value, x.unit elseif type(x) == "string" then v, unit = x:match("^%s*([%-%d%.]+)%s*(%S*)") end
  v = tonumber(v)
  return v and v * (unit and #unit > 1 and FACTOR[unit:sub(1, 1)] or 1)
end
local LIST = {{"P", "active_power", "power", "Power", "W", "power"}, {"U", "voltage", "voltage", "Voltage", "V", "voltage"}, {"I", "current", "current", "Current", "A", "current"}, {"Q", "reactive_power", "reactive", "Reactive power", "var", "reactive_power"}, {"PF", "power_factor", "factor", "Power factor", nil, "power_factor"}}
local function put(from, tail, name)
  for _, v in ipairs(LIST) do
    local x = number(from[v[1]] or from[v[2]])
    if x then show(v[3] .. tail, tonumber(string.format("%.3f", x)), {name = v[4] .. name, unit = v[5], class = v[6]}) end
  end
end
local denied, measure, count = "The Iskra device refuses the login", nil, nil
local function start(n)
  measure = poll{who = "The Iskra device", denied = denied, url = host .. "/api/measurement/" .. n, headers = headers, use = function(d)
    local m = d.measurements
    if type(m) ~= "table" then return "not understood" end
    for i, p in ipairs(type(m.Phases) == "table" and m.Phases or {}) do put(p, "_l" .. i, " L" .. i) end
    if type(m.Total) == "table" then put(m.Total, "", "") end
    if number(m.Frequency or m.frequency) then show("frequency", number(m.Frequency or m.frequency), {name = "Frequency", unit = "Hz", class = "frequency"}) end
  end}
  count = poll{who = "The Iskra device", denied = denied, url = host .. "/api/counter/" .. n, headers = headers, first = 3, every = 60, use = function(d)
    local c = d.counters
    if type(c) ~= "table" then return "not understood" end
    for _, kind in ipairs{"non_resettable", "resettable"} do
      for i, x in ipairs(type(c[kind]) == "table" and c[kind] or {}) do
        local v, unit = tonumber(x.value), tostring(x.unit)
        if v and unit:find("Wh$") then
          v = v * (unit == "Wh" and 0.001 or unit == "MWh" and 1000 or 1)
          show((kind == "resettable" and "own_" or "energy_") .. i, tonumber(string.format("%.3f", v)), {name = (x.direction == "Export" and "Energy to the grid" or "Energy from the grid") .. (kind == "resettable" and ", counter " or " ") .. i, unit = "kWh", class = "energy"})
        end
      end
    end
  end}
end
start(index < 0 and 0 or index)
