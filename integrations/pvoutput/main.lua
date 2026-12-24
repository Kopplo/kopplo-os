--@use web
poll{who = "PVOutput", denied = "PVOutput refuses the key", ask = function(r, done)
  kopplo.http({url = r.url, headers = {["X-Pvoutput-Apikey"] = trim(kopplo.setting("key")), ["X-Pvoutput-SystemId"] = trim(kopplo.setting("system"))}, max_body = 4096}, function(res)
    -- A line of texts with commas between; NaN is what the system does not measure.
    local list = {}
    for x in (res.body or ""):gmatch("[^,]+") do list[#list + 1] = x end
    local good = res.status == 200 and #list >= 9 and list[1]:match("^%d%d%d%d%d%d%d%d$")
    done(good and list or nil, res.status == 400 and {status = 400, error = "no output yet"} or res)
  end)
end, url = "https://pvoutput.org/service/r2/getstatus.jsp", use = function(d)
  local function n(i) return d[i] ~= "NaN" and tonumber(d[i]) or nil end
  show("power", n(4), {name = "Solar power", unit = "W", class = "power"})
  show("energy", n(3) and n(3) / 1000, {name = "Solar energy today", unit = "kWh", class = "energy"})
  if n(6) then show("used_power", n(6), {name = "Power used", unit = "W", class = "power"}) end
  if n(5) then show("used_energy", n(5) / 1000, {name = "Energy used today", unit = "kWh", class = "energy"}) end
  if n(8) then show("temperature", n(8), {name = "Temperature", unit = "°C", class = "temperature"}) end
  if n(9) then show("voltage", n(9), {name = "Voltage", unit = "V", class = "voltage"}) end
  show("time", d[2], {name = "Last report", type = "sensor"})
end}
