--@use web
local host = "http://" .. trim(kopplo.setting("address"))
local AC = {{3, "power", "Power", "W", "power"}, {8, "today", "Energy today", "kWh", "energy", 0.001}, {7, "energy", "Energy in total", "kWh", "energy"}, {1, "voltage", "Voltage", "V", "voltage"}, {2, "current", "Current", "A", "current"}, {4, "frequency", "Frequency", "Hz", "frequency"}, {6, "temperature", "Temperature", "°C", "temperature"}, {9, "panels", "Power from the panels", "W", "power"}}
local DC = {{3, "power", "power", "W", "power"}, {4, "today", "energy today", "kWh", "energy", 0.001}, {1, "voltage", "voltage", "V", "voltage"}}
local known, token = {}, "*"
local function order_to(id, cmd, val, name, again)
  local function send() order({url = host .. "/api/ctrl", json = {id = id, cmd = cmd, val = val, token = token}}, name, again) end
  if not option("password") then return send() end
  request({url = host .. "/api/ctrl", json = {auth = kopplo.setting("password")}}, function(d)
    if not d or not d.token then return kopplo.log("The AhoyDTU refuses the password", name) end
    token = d.token
    send()
  end)
end
local function inverter(x, n)
  local k = "i" .. math.floor(x.id) .. "_"
  local about = {id = k:sub(1, -2), name = x.name or "Inverter", model = tonumber(x.max_pwr) and x.max_pwr > 0 and x.max_pwr // 1 .. " W" or nil}
  local again
  again = poll{who = "The AhoyDTU", first = 2 + n * 2, url = host .. "/api/inverter/id/" .. math.floor(x.id), use = function(d)
    if type(d.ch) ~= "table" or type(d.ch[1]) ~= "table" then return "not understood" end
    -- At night the inverters sleep: no power, and the energy is as it was.
    local now, last = kopplo.now(), tonumber(d.ts_last_success) or 0
    local awake = not now or last == 0 or now - last < 900
    show(k .. "contact", awake and last > 0, {name = "In contact", type = "binary_sensor", class = "connectivity", device = about})
    for _, v in ipairs(AC) do
      local q = tonumber(d.ch[1][v[1]])
      if q then show(k .. v[2], not awake and (v[5] == "power" or v[5] == "current") and 0 or tonumber(string.format("%.3f", q * (v[6] or 1))), {name = v[3], unit = v[4], class = v[5], device = about}) end
    end
    for i = 2, #d.ch do
      for _, v in ipairs(DC) do
        local q, name = tonumber(d.ch[i][v[1]]), type(d.ch_name) == "table" and d.ch_name[i] ~= "" and d.ch_name[i] or nil
        if q then show(k .. "p" .. i - 1 .. "_" .. v[2], not awake and v[5] == "power" and 0 or tonumber(string.format("%.3f", q * (v[6] or 1))), {name = (name or "Panel " .. i - 1) .. ", " .. v[3], unit = v[4], class = v[5], device = about}) end
      end
    end
    local limit = tonumber(d.power_limit_read)
    show(k .. "limit", limit and limit <= 100 and limit or 100, {name = "Give at most", unit = "%", type = "number", min = 2, max = 100, step = 1, device = about, on_set = function(v) order_to(x.id, "limit_nonpersistent_relative", v // 1, "Give at most", again) end})
    show(k .. "on", d.enabled ~= false and (awake and (tonumber(d.ch[1][3]) or 0) > 0 or false), {name = "On", type = "switch", device = about, on_set = function(v) order_to(x.id, "power", v and 1 or 0, "On", again) end})
  end}
end
poll{who = "The AhoyDTU", url = host .. "/api/inverter/list", every = 600, keys = {}, use = function(d)
  if type(d.inverter) ~= "table" then return "not understood" end
  local n = 0
  for _, x in ipairs(d.inverter) do if x.enabled and x.id and not known[x.id] then known[x.id], n = true, n + 1 inverter(x, n) end end
end}
