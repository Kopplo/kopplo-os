--@use once
local host, line, busy, again = trim(kopplo.setting("address")), contact(), false, nil
local MODES = {[0] = "Demand", "Program", "Manual"}
local rest = 0
local READ = {{0x01041412, "mode"}, {0x04041475, "exhaust"}, {0x04041473, "supply"}, {0x04041474, "extract"}, {0x04041472, "outside"}, {0x01040300, "room"}, {0x01041470, "humidity"}, {0x01041460, "bypass"}, {0x0104146a, "filter"}, {0x01041530, "boost"}, {0x00041450, "fan_supply"}, {0x00041451, "fan_exhaust"}, {0x01041561, "step"}, {0x01041522, "away"}, {0x0104030f, "battery"}, {0x01041706, "auto_bypass"}}
local function send(address, value, name)
  once({host = host, port = 30046, send = string.pack(">I4B", address, value), want = function(b) return #b > 0 and b or nil end}, function(b, why)
    if not b then kopplo.log("The device did not accept the change", name, why) end
    kopplo.after(1, again)
  end)
end
function again()
  if busy then return end
  busy = true
  local at, v = 1, {}
  once({host = host, port = 30046, send = string.pack(">I4", READ[1][1]), timeout = 20, want = function(b)
    if #b == 0 then return nil end
    v[READ[at][2]] = b
    at = at + 1
    if READ[at] then return nil, string.pack(">I4", READ[at][1]) end
    return true
  end}, function(ok, why)
    busy = false
    if not ok then return line.failed("Danfoss Air does not answer: %s", why or "not understood") end
    line.ok()
    local function short(k) return #v[k] >= 2 and string.unpack(">i2", v[k]) or nil end
    local function byte(k) return v[k]:byte() end
    for _, x in ipairs{{"outside", "Outside air"}, {"supply", "Supply air"}, {"extract", "Extract air"}, {"exhaust", "Exhaust air"}, {"room", "Room"}} do
      local t = short(x[1])
      if t then show(x[1], t / 100, {name = x[2], unit = "°C", class = "temperature"}) end
    end
    show("humidity", math.floor(byte("humidity") * 1000 / 255 + 0.5) / 10, {name = "Humidity", unit = "%", class = "humidity"})
    show("filter", math.floor(byte("filter") * 100 / 255 + 0.5), {name = "Filter left", unit = "%"})
    show("battery", byte("battery"), {name = "Battery of the remote", unit = "%", class = "battery"})
    show("fan_supply", short("fan_supply"), {name = "Supply fan", unit = "rpm"})
    show("fan_exhaust", short("fan_exhaust"), {name = "Exhaust fan", unit = "rpm"})
    show("away", byte("away") ~= 0, {name = "Away", type = "binary_sensor"})
    show("mode", MODES[byte("mode")], {name = "Mode", type = "select", options = {"Demand", "Program", "Manual"}, on_set = function(m) for n, x in pairs(MODES) do if x == m then send(0x01061412, n, "Mode") end end end})
    show("step", byte("step"), {name = "Fan step", type = "number", min = 1, max = 10, step = 1, on_set = function(n) send(0x01061561, math.floor(n), "Fan step") end})
    show("boost", byte("boost") ~= 0, {name = "Boost", type = "switch", on_set = function(on) send(0x01061530, on and 1 or 0, "Boost") end})
    show("bypass", byte("bypass") ~= 0, {name = "Bypass", type = "switch", on_set = function(on) send(0x01061460, on and 1 or 0, "Bypass") end})
    show("auto_bypass", byte("auto_bypass") == 0, {name = "Bypass by itself", type = "switch", on_set = function(on) send(0x01061706, on and 0 or 1, "Bypass by itself") end})
  end)
end
kopplo.after(1, again)
kopplo.every(kopplo.setting("interval"), function() if rest > 0 then rest = rest - 1 else rest = line.rest() again() end end)
