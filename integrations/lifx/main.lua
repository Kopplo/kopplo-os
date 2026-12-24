--@use wire
-- LIFX speaks in short packets over UDP. A lamp that is spoken to alone does not need its own number in them.
local w
local function packet(kind, body) return string.pack("<I2I2I4", 36 + #body, 0x3400, 0x6F707021) .. string.rep("\0", 24) .. string.pack("<I2I2", kind, 0) .. body end
local now
local function colour(set, name)
  local c = {}
  for k, v in pairs(now) do c[k] = v end
  for k, v in pairs(set) do c[k] = v end
  order_line(w, packet(102, string.pack("<BI2I2I2I2I4", 0, c.hue, c.sat, c.level, c.kelvin, 400)), name)
end
w = wire{who = "The lamp", host = trim(kopplo.setting("address")), port = 56700, udp = true, ask = function() w.send(packet(101, "")) end, hear = function(s)
  if #s < 36 then return false end
  if string.unpack("<I2", s, 33) ~= 107 or #s < 36 + 12 then return false end
  local hue, sat, level, kelvin, _, power = string.unpack("<I2I2I2I2i2I2", s, 37)
  now = {hue = hue, sat = sat, level = level, kelvin = kelvin}
  show("on", power > 0, {name = "On", type = "switch", on_set = function(v) order_line(w, packet(117, string.pack("<I2I4", v and 65535 or 0, 400)), "On") end})
  show("brightness", math.max(1, math.floor(level / 655.35 + 0.5)), {name = "Brightness", unit = "%", type = "number", min = 1, max = 100, step = 1, on_set = function(v) colour({level = math.floor(v * 655.35)}, "Brightness") end})
  show("temperature", kelvin, {name = "Colour temperature", unit = "K", type = "number", min = 1500, max = 9000, step = 100, on_set = function(v) colour({kelvin = math.floor(v), sat = 0}, "Colour temperature") end})
  show("colour", math.floor(hue / 65536 * 360 + 0.5) % 360, {name = "Colour", unit = "°", type = "number", min = 0, max = 359, step = 1, on_set = function(v) colour({hue = math.floor(v / 360 * 65536 + 0.5) % 65536, sat = sat > 0 and sat or 65535}, "Colour") end})
  show("saturation", math.floor(sat / 655.35 + 0.5), {name = "Strength of the colour", unit = "%", type = "number", min = 0, max = 100, step = 1, on_set = function(v) colour({sat = math.floor(v * 655.35)}, "Strength of the colour") end})
end}
