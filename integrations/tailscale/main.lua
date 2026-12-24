--@use web
--@use time
poll{who = "Tailscale", denied = "Tailscale refuses the key. It may have ended: they last at most 90 days", url = "https://api.tailscale.com/api/v2/tailnet/-/devices", headers = {Authorization = "Bearer " .. trim(kopplo.setting("key"))}, max_body = 262144, use = function(d)
  if type(d.devices) ~= "table" then return "not understood" end
  local on, new = 0, 0
  for i, x in ipairs(d.devices) do
    local up = x.connectedToControl == true
    if up then on = on + 1 end
    if x.updateAvailable then new = new + 1 end
    if i <= 40 and x.id then
      local k = "d" .. tostring(x.id):gsub("%W", ""):sub(-24):lower()
      local dev = {id = k, name = x.name and x.name:match("^[^.]+") or x.hostname, model = x.os}
      show(k .. "_on", up, {name = "Connected", type = "binary_sensor", class = "connectivity", device = dev})
      show(k .. "_new", x.updateAvailable == true, {name = "Update waiting", type = "binary_sensor", class = "update", device = dev})
      local ends = not x.keyExpiryDisabled and x.expires and epoch(x.expires)
      if ends and kopplo.now() > 1600000000 then show(k .. "_key", math.floor((ends - kopplo.now()) / 86400), {name = "Key ends in", unit = "d", class = "duration", device = dev}) end
    end
  end
  show("on", on, {name = "Connected devices"})
  show("count", #d.devices, {name = "Devices"})
  show("updates", new, {name = "Updates waiting"})
end}
