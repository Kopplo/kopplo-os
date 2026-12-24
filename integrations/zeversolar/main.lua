--@use xml
local host = "http://" .. trim(kopplo.setting("address"))
poll{who = "The inverter", ask = plain, url = host .. "/home.cgi", use = function(d)
  local p = {}
  for word in d.s:gmatch("%S+") do p[#p + 1] = word if #p > 40 then break end end
  -- 1 wifi, 3 number, 4 key, 5 hardware, 6 software, 7 time, 8 date, 9 cloud, 10 how many, then the inverter
  if not (p[7] or ""):find("^%d+:%d+$") or not tonumber(p[10]) or tonumber(p[10]) < 1 then return "not understood" end
  local i = 12
  if not tonumber(p[i]) then i = i + 1 end
  local power, today = tonumber(p[i]), p[i + 1] or ""
  if not power then return "not understood" end
  -- The inverter writes 1.05 as 1.5.
  local whole, rest = today:match("^(%d+)%.(%d)$")
  show("power", power, {name = "Power", unit = "W", class = "power"})
  show("today", tonumber(whole and whole .. ".0" .. rest or today), {name = "Energy today", unit = "kWh", class = "energy"})
  show("problem", (p[i + 2] or ""):upper() == "ERROR", {name = "Fault", type = "binary_sensor", class = "problem"})
  show("cloud", p[9] == "0" or p[9]:upper() == "OK", {name = "Connected to ZeverCloud", type = "binary_sensor", class = "connectivity"})
end}
