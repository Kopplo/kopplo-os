--@use web
local host = "http://" .. trim(kopplo.setting("address"))
poll{who = "The gateway", denied = "The gateway refuses the token", url = host .. "/history", headers = {Authorization = "Bearer " .. trim(kopplo.setting("token"))}, max_body = 131072, use = function(d)
  if type(pick(d, "data.gw_mac")) ~= "string" then return "not understood" end
  local now = tonumber(d.data.timestamp) or 0
  for mac, tag in pairs(type(d.data.tags) == "table" and d.data.tags or {}) do
    local raw = (tostring(tag.data):gsub("%x%x", function(x) return string.char(tonumber(x, 16)) end))
    local at = raw:find("\xFF\x99\x04\x05", 1, true)                         -- the maker's number and format 5
    if at and #raw >= at + 21 and now - (tonumber(tag.timestamp) or 0) < 600 then
      local t, h, p, x, y, z, power = string.unpack(">i2I2I2i2i2i2I2", raw, at + 4)
      local k = key_of(mac:gsub(":", ""))
      local about = {id = k, name = "RuuviTag " .. mac:sub(-5), model = "RuuviTag"}
      if t ~= -32768 then show(k .. "_temperature", tonumber(string.format("%.2f", t * 0.005)), {name = "Temperature", unit = "°C", class = "temperature", device = about}) end
      if h ~= 65535 then show(k .. "_humidity", tonumber(string.format("%.1f", h * 0.0025)), {name = "Humidity", unit = "%", class = "humidity", device = about}) end
      if p ~= 65535 then show(k .. "_pressure", tonumber(string.format("%.1f", (p + 50000) / 100)), {name = "Air pressure", unit = "hPa", class = "atmospheric_pressure", device = about}) end
      if power >> 5 ~= 2047 then show(k .. "_battery", (power >> 5) + 1600, {name = "Battery voltage", unit = "mV", class = "voltage", device = about}) end
    end
  end
end}
