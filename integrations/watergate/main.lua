--@use web
local host = "http://" .. trim(kopplo.setting("address"))
local base = host .. "/api/sonic"
local function kind(name) return {Accept = "application/vnd.wtg.local." .. name .. "+json"} end
local again
again = poll{who = "The Sonic", url = base .. "/", headers = kind("device-state.v2"), keys = {valve = true, state = true, water = true, flowing = true}, use = function(d)
  local state = d.valveState
  if type(state) ~= "string" then return "not understood" end
  show("valve", state:find("^open") ~= nil, {name = "Water on", type = "switch", on_set = function(v)
    order({url = base .. "/valve", method = "PUT", headers = {["Content-Type"] = "application/vnd.wtg.local.valve-change.v1+json"}, body = kopplo.json_encode{state = v and "open" or "closed"}}, "Water on", again)
  end})
  show("state", (state:gsub("^%l", string.upper)), {name = "Valve", type = "sensor"})
  show_all(d, {{"waterMeter.positive.volume", "water", "Water in total", "m³", "water", 0.001}, {"waterFlowing", "flowing", "Water runs", nil, "running", type = "binary_sensor"}})
end}
poll{who = "The Sonic", url = base .. "/telemetry", headers = kind("telemetry.v1"), first = 3, keys = {flow = true, pressure = true, temperature = true}, use = function(d)
  if d.flow == nil and d.pressure == nil and d.temperature == nil then return "not understood" end
  show_all(d, {{"flow", "flow", "Flow", "L/min", "volume_flow_rate", 0.001}, {"pressure", "pressure", "Pressure", "bar", "pressure", 0.001}, {"temperature", "temperature", "Water temperature", "°C", "temperature"}})
end}
