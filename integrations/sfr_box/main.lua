--@use several
--@use xml
local base = "http://" .. trim(kopplo.setting("address")) .. "/api/1.0/?method="
poll{who = "The box", ask = several(plain), request = function() return {list = {{url = base .. "system.getInfo"}, {url = base .. "wan.getInfo"}, {url = base .. "dsl.getInfo"}, {url = base .. "ftth.getInfo"}}} end, use = function(d)
  local s = d[1].s:match("<system(.-)/?>")
  if not s then return "not understood" end
  show("temperature", tonumber(attr(s, "temperature")) and tonumber(attr(s, "temperature")) / 1000, {name = "Temperature", unit = "°C", class = "temperature"})
  show("voltage", tonumber(attr(s, "alimvoltage")) and tonumber(attr(s, "alimvoltage")) / 1000, {name = "Voltage of the supply", unit = "V", class = "voltage"})
  show("uptime", tonumber(attr(s, "uptime")) and math.floor(tonumber(attr(s, "uptime")) / 8640) / 10, {name = "Running for", unit = "d", class = "duration"})
  show("infra", attr(s, "net_infra"), {name = "Kind of line"})
  local w = (d[2].s or ""):match("<wan(.-)/?>")
  if w then show("online", attr(w, "status") == "up", {name = "Internet", type = "binary_sensor", class = "connectivity"}) end
  local l = (d[3].s or ""):match("<dsl(.-)/?>")
  if l and attr(l, "status") == "up" then
    for _, x in ipairs{{"rate_down", "down", "Line down", "Mbit/s", "data_rate", 0.001}, {"rate_up", "up", "Line up", "Mbit/s", "data_rate", 0.001}, {"noise_down", "noise_down", "Noise margin down", "dB"}, {"noise_up", "noise_up", "Noise margin up", "dB"}, {"crc", "faults", "Faults on the line"}} do
      local v = tonumber(attr(l, x[1]))
      show(x[2], v and v * (x[6] or 1), {name = x[3], unit = x[4], class = x[5]})
    end
  end
  local f = (d[4].s or ""):match("<ftth(.-)/?>")
  if f and attr(f, "status") then show("fibre", attr(f, "status") == "up", {name = "Fibre", type = "binary_sensor", class = "connectivity"}) end
end}
