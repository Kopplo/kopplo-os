--@use web
local host = "http://" .. trim(kopplo.setting("address"))
local only, KIND = nil, {W = "power", kW = "power", kWh = "energy", Wh = "energy", V = "voltage", A = "current", ["°C"] = "temperature", Hz = "frequency", ["%"] = nil}
for id in tostring(option("feeds") or ""):gmatch("%d+") do only = only or {} only[id] = true end
poll{who = "Emoncms", denied = "Emoncms refuses the key", url = host:gsub("/$", "") .. "/feed/list.json?apikey=" .. trim(kopplo.setting("key")), max_body = 131072, use = function(d)
  if d.success == false then return tostring(d.message or "not understood") end
  local n = 0
  for _, f in ipairs(d) do
    local id = tostring(f.id or "")
    if id ~= "" and (not only or only[id]) and n < 60 then
      n = n + 1
      local unit = f.unit ~= "" and f.unit or nil
      show("feed_" .. id, tonumber(f.value), {name = (f.tag and f.tag ~= "" and f.tag .. ", " or "") .. tostring(f.name), unit = unit, class = unit and KIND[unit]})
    end
  end
  if n == 0 then return "no feeds" end
end}
