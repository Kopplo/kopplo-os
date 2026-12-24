--@use web
local host = "http://" .. trim(kopplo.setting("address"))
local count, again = 0, nil
local function ask(method, namespace, payload)
  count = count + 1
  local now = (kopplo.now() or 0) // 1
  local id = kopplo.hash("md5", now .. "-" .. count, nil, "hex")
  return {url = host .. "/config", json = {header = {from = "/app/kopplo/subscribe", messageId = id, method = method, namespace = namespace, payloadVersion = 1, sign = kopplo.hash("md5", id .. now, nil, "hex"), timestamp = now, triggerSrc = "HA"}, payload = payload}}
end
local power, switches = true, true
local function about(n) return n > 0 and " " .. n or "" end
again = poll{who = "The Refoss device", request = function()
  if power then return ask("GET", "Appliance.Control.ElectricityX", {electricity = {channel = 65535}}) end
  return ask("GET", "Appliance.System.All", {all = {}})
end, use = function(d)
  if pick(d, "header.method") == "ERROR" and power then power = false kopplo.after(1, again) return end          -- a plug without a meter
  local list = pick(d, "payload.electricity")
  if type(list) ~= "table" and power then return "not understood" end
  for _, x in ipairs(power and list or {}) do
    local n = tonumber(x.channel) or 0
    local k, tail = "c" .. math.floor(n) .. "_", about(math.floor(n))
    show_all(x, {{"power", "power", "Power" .. tail, "W", "power", 0.001}, {"current", "current", "Current" .. tail, "A", "current", 0.001}, {"voltage", "voltage", "Voltage" .. tail, "V", "voltage", 0.001}, {"mConsume", "month", "Energy this month" .. tail, "kWh", "energy", function(v) return v >= 0 and v / 1000 or nil end}, {"mConsume", "month_out", "Energy given this month" .. tail, "kWh", "energy", function(v) return v < 0 and -v / 1000 or nil end}, {"factor", "factor", "Power factor" .. tail, nil, "power_factor"}}, k)
  end
end}
local states
states = poll{who = "The Refoss device", first = 4, keys = nil, request = function()
  local r = ask("GET", "Appliance.Control.ToggleX", {togglex = {channel = 65535}})
  r.skip = not switches
  return r
end, use = function(d)
  if pick(d, "header.method") == "ERROR" then switches = false return end           -- a monitor without switches
  local list = pick(d, "payload.togglex")
  if type(list) ~= "table" then return "not understood" end
  for _, x in ipairs(list.channel and {list} or list) do
    local n = math.floor(tonumber(x.channel) or 0)
    show("c" .. n .. "_on", x.onoff == 1, {name = "On" .. about(n), type = "switch", on_set = function(v) order(ask("SET", "Appliance.Control.ToggleX", {togglex = {onoff = v and 1 or 0, channel = n}}), "On", states) end})
  end
end}
