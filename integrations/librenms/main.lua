--@use web
local url = trim(kopplo.setting("url")):gsub("/+$", "")
poll{who = "LibreNMS", denied = "LibreNMS refuses the key", url = url .. "/api/v0/devices", headers = {["X-Auth-Token"] = trim(kopplo.setting("key"))}, max_body = 262144, use = function(d)
  if type(d.devices) ~= "table" then return "not understood" end
  local down = 0
  for i, x in ipairs(d.devices) do
    local up = x.status == 1 or x.status == true
    if not up and x.disabled ~= 1 then down = down + 1 end
    if i <= 40 then
      local k = "d" .. tostring(x.device_id)
      local dev = {id = k, name = x.display and not x.display:find("{") and x.display or x.sysName or x.hostname, model = x.hardware}
      show(k .. "_up", up, {name = "Up", type = "binary_sensor", class = "connectivity", device = dev})
      show(k .. "_uptime", tonumber(x.uptime) and math.floor(x.uptime / 8640) / 10, {name = "Running for", unit = "d", class = "duration", device = dev})
      show(k .. "_ping", tonumber(x.last_ping_timetaken), {name = "Answers in", unit = "ms", class = "duration", device = dev})
    end
  end
  show("down", down, {name = "Devices down"})
  show("count", #d.devices, {name = "Devices"})
end}
