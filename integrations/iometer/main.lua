--@use web
local host = "http://" .. trim(kopplo.setting("address"))
local W = {unit = "W", class = "power"}
local MAP = {["01.08.00"] = {"import", "Energy bought", true}, ["01.08.01"] = {"import_1", "Energy bought, tariff 1", true}, ["01.08.02"] = {"import_2", "Energy bought, tariff 2", true}, ["02.08.00"] = {"export", "Energy sold", true},
  ["10.07.00"] = {"grid", "Power"}, ["24.07.00"] = {"power_1", "Power, phase 1"}, ["38.07.00"] = {"power_2", "Power, phase 2"}, ["4c.07.00"] = {"power_3", "Power, phase 3"}}
local keys = {}
for _, m in pairs(MAP) do keys[#keys + 1] = m[1] end
poll{who = "The IOmeter", url = host .. "/v1/reading", keys = keys, use = function(d)
  local list = pick(d, "meter.reading.registers")
  if type(list) ~= "table" then return "no reading from the meter" end
  for _, r in ipairs(list) do
    local m = MAP[tostring(r.obis):match(":(%x+%.%x+%.%x+)") or ""]
    if m and type(r.value) == "number" then
      if m[3] then show(m[1], math.floor(r.value + 0.5) / 1000, {name = m[2], unit = "kWh", class = "energy"}) else show(m[1], r.value, {name = m[2], unit = "W", class = "power"}) end
    end
  end
end}
poll{who = "The IOmeter", url = host .. "/v1/status", every = 300, keys = {"battery", "head", "attached", "pin"}, use = function(d)
  local c = pick(d, "device.core")
  if type(c) ~= "table" then return "not understood" end
  if c.powerStatus ~= "wired" then show("battery", c.batteryLevel, {name = "Battery of the reading head", unit = "%", class = "battery"}) end
  show("head", c.connectionStatus == "connected", {name = "Reading head in contact", type = "binary_sensor", class = "connectivity"})
  show("attached", c.attachmentStatus == "attached", {name = "Reading head sits on the meter", type = "binary_sensor"})
  show("pin", c.pinStatus == "entered", {name = "PIN of the meter entered", type = "binary_sensor"})
end}
