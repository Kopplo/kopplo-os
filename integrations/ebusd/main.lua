--@use web
--@use once
local host = "http://" .. trim(kopplo.setting("address"))
if not host:match(":%d+$") then host = host .. ":8889" end
local function set_of(text) local t, n = {}, 0 for x in tostring(text or ""):gmatch("[^,%s]+") do t[x:lower()] = true n = n + 1 end return n > 0 and t or nil end
local circuits, only, LIMITS = set_of(option("circuits")), set_of(option("only")), {}
for x in tostring(option("change") or ""):gmatch("[^,]+") do
  local name, lo, hi = trim(x):match("^([^:]+):(%-?[%d.]+):(%-?[%d.]+)$")
  if name then LIMITS[name:lower()] = {tonumber(lo), tonumber(hi)} end
end
local CLASS = {["°C"] = "temperature", bar = "pressure", kWh = "energy", W = "power", kW = "power", ["%"] = nil, V = "voltage", A = "current", Hz = "frequency", h = "duration"}
local again
-- Orders go to its command port, one line each; it answers "done".
local function write(circuit, name, to)
  once({host = host:match("^http://([^:/]+)"), port = 8888, send = "write -c " .. circuit .. " " .. name .. " " .. string.format("%g", to) .. "\n", want = function(b) return b:match("^(.-)\r?\n") end}, function(answer, why)
    if not answer or not answer:find("^done") then kopplo.log("The device did not accept the change", name, answer or why) end
    kopplo.after(1, again)
  end)
end
again = poll{who = "ebusd", url = host .. "/data?verbose&since=0&maxage=600", max_body = 262144, use = function(d)
  if type(d.global) ~= "table" then return "not understood" end
  show("signal", d.global.signal == 1 or d.global.signal == true, {name = "Signal on the bus", type = "binary_sensor", class = "connectivity"})
  local n, names = 0, {}
  for circuit in pairs(d) do names[#names + 1] = circuit end
  table.sort(names)
  for _, circuit in ipairs(names) do
    local list = circuit ~= "global" and type(d[circuit]) == "table" and d[circuit].messages
    if type(list) == "table" and not circuit:find("^scan") and (not circuits or circuits[circuit:lower()]) then
      for id, m in pairs(list) do
        local name = m.name or id
        if type(m.fields) == "table" and (tonumber(m.lastup) or 0) > 0 and (not only or only[name:lower()]) and n < 100 then
          local parts = 0
          for _ in pairs(m.fields) do parts = parts + 1 end
          for field, f in pairs(m.fields) do
            local v = f.value
            if v ~= nil and field ~= "sensor" and n < 100 then
              n = n + 1
              local unit = f.unit ~= "" and f.unit or nil
              local limit = LIMITS[(circuit .. "." .. name):lower()]
              local key = key_of(circuit .. "_" .. name .. (parts > 2 and "_" .. field or ""))
              if #key > 32 then key = key:sub(1, 25) .. "_" .. kopplo.hash("md5", key, nil, "hex"):sub(1, 6) end
              show(key, type(v) == "table" and nil or v, {name = name .. (parts > 2 and ", " .. field or ""), unit = type(v) == "number" and unit or nil, class = type(v) == "number" and unit and CLASS[unit] or nil,
                type = limit and type(v) == "number" and "number" or type(v) ~= "number" and "sensor" or nil, min = limit and limit[1], max = limit and limit[2], step = limit and 0.5, device = {id = key_of(circuit), name = circuit},
                on_set = limit and type(v) == "number" and function(to) write(circuit, name, to) end or nil})
            end
          end
        end
      end
    end
  end
  if n == 0 then return "no values yet" end
end}
