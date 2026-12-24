--@use web
local secure = option("https") == true
local host = (secure and "https://" or "http://") .. trim(kopplo.setting("address"))
local headers = {Authorization = "Basic " .. kopplo.base64(trim(kopplo.setting("user")) .. ":" .. (option("password") or ""))}
local function ask(first, path, keys, use) poll{who = "The router", url = host .. "/rest/" .. path, headers = headers, own_certificate = secure or nil, max_body = 131072, first = first, keys = keys, use = use} end
ask(1, "system/resource", {cpu = true, memory = true, uptime = true}, function(d)
  if not tonumber(d["cpu-load"]) then return "not understood" end
  show("cpu", tonumber(d["cpu-load"]), {name = "Processor", unit = "%"})
  local all, free = tonumber(d["total-memory"]), tonumber(d["free-memory"])
  if all and free and all > 0 then show("memory", tonumber(string.format("%.1f", (all - free) / all * 100)), {name = "Memory used", unit = "%"}) end
  local n = 0
  for x, u in tostring(d.uptime or ""):gmatch("(%d+)([wdhms])") do n = n + x * ({w = 604800, d = 86400, h = 3600, m = 60, s = 1})[u] end
  show("uptime", tonumber(string.format("%.1f", n / 86400)), {name = "Running for", unit = "d", class = "duration"})
end)
local health, ports, last = {}, {}, {}
ask(2, "system/health", health, function(d)
  for _, x in ipairs(d) do
    if x.name and tonumber(x.value) and (x.type == "C" or x.type == "V" or x.type == "W") then
      local k = "h_" .. key_of(x.name)
      health[k] = true
      show(k, tonumber(x.value), {name = x.name:gsub("-", " "):gsub("^%l", string.upper), unit = x.type == "C" and "°C" or x.type, class = x.type == "C" and "temperature" or x.type == "V" and "voltage" or "power"})
    end
  end
end)
ask(4, "interface?.proplist=name,running,disabled,rx-byte,tx-byte,type", ports, function(d)
  local now = kopplo.now()
  for _, x in ipairs(d) do
    if x.name and x.disabled ~= "true" and (x.type == "ether" or x.type == "wlan" or x.type == "wifi" or x.type == "lte" or x.type == "pppoe-out") then
      local k, rx, tx, old = "p_" .. key_of(x.name), tonumber(x["rx-byte"]), tonumber(x["tx-byte"]), last[x.name]
      for _, y in ipairs{"", "_in", "_out"} do ports[k .. y] = true end
      show(k, x.running == "true", {name = x.name, type = "binary_sensor", class = "connectivity"})
      if rx and tx and now then
        if old and now > old[3] and rx >= old[1] and tx >= old[2] then
          local s = (now - old[3]) * 125000
          show(k .. "_in", tonumber(string.format("%.2f", (rx - old[1]) / s)), {name = x.name .. ", in", unit = "Mbit/s", class = "data_rate"})
          show(k .. "_out", tonumber(string.format("%.2f", (tx - old[2]) / s)), {name = x.name .. ", out", unit = "Mbit/s", class = "data_rate"})
        end
        last[x.name] = {rx, tx, now}
      end
    end
  end
end)
