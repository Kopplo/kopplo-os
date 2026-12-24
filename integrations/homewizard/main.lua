local base = "http://" .. kopplo.setting("address"):gsub("%s", "") .. "/api"
local url = base .. "/v1/data"
-- name in the answer, key, name, unit, class
-- A meter that counts in tariffs has no sum of its own.
local function sum(d, way)
  if d["total_power_" .. way .. "_kwh"] ~= nil then return end
  local all
  for t = 1, 4 do
    local x = d["total_power_" .. way .. "_t" .. t .. "_kwh"]
    if type(x) == "number" then all = (all or 0) + x end
  end
  d["total_power_" .. way .. "_kwh"] = all and math.floor(all * 1000 + 0.5) / 1000
end
local VALUES = {
  {"state_of_charge_pct", "battery", "Battery", "%", "battery"},
  {"cycles", "cycles", "Times charged"},
  {"active_voltage_v", "voltage", "Voltage", "V", "voltage"},
  {"active_current_a", "current", "Current", "A", "current"},
  {"active_frequency_hz", "frequency", "Frequency", "Hz", "frequency"},
  {"active_power_factor", "power_factor", "Power factor", nil, "power_factor"},
  {"active_power_w", "power", "Power", "W", "power"},
  {"total_power_import_kwh", "imported", "Energy bought", "kWh", "energy"},
  {"total_power_export_kwh", "exported", "Energy sold", "kWh", "energy"},
  {"montly_power_peak_w", "month_peak", "Highest power this month", "W", "power"},
  {"active_power_average_w", "average_power", "Average power now", "W", "power"},
  {"active_liter_lpm", "water_flow", "Water now", "L/min", "volume_flow_rate"},
  {"total_liter_m3", "water", "Water in total", "m³", "water"},
  {"total_gas_m3", "gas", "Gas in total", "m³", "gas"},
}
for i = 1, 3 do
  VALUES[#VALUES + 1] = {"active_power_l" .. i .. "_w", "power_l" .. i, "Power, phase " .. i, "W", "power"}
  VALUES[#VALUES + 1] = {"active_current_l" .. i .. "_a", "current_l" .. i, "Current, phase " .. i, "A", "current"}
  VALUES[#VALUES + 1] = {"active_voltage_l" .. i .. "_v", "voltage_l" .. i, "Voltage, phase " .. i, "V", "voltage"}
end
local known, fails, busy = {}, 0, false

-- Only the energy socket can be switched.
local socket
local function state(change)
  kopplo.http({url = base .. "/v1/state", method = change and "PUT" or "GET", timeout = 5, max_body = 2048, body = change and kopplo.json_encode(change) or nil,
    headers = change and {["Content-Type"] = "application/json"} or nil}, function(res)
      local d = res.status == 200 and kopplo.json_decode(res.body)
      if type(d) ~= "table" then
        if change then kopplo.log("The socket did not accept the change. It may be locked.", res.error or res.status) end
        return
      end
      if change then return state() end
      if not known.on then
        known.on, known.lock, known.light = true, true, true
        kopplo.entity{key = "on", name = "Socket on", type = "switch", on_set = function(on) state({power_on = on}) end}
        kopplo.entity{key = "lock", name = "Locked on", type = "switch", on_set = function(on) state({switch_lock = on}) end}
        kopplo.entity{key = "light", name = "Status light", type = "number", unit = "%", min = 0, max = 100, step = 1, on_set = function(v) state({brightness = math.floor(v * 2.55 + 0.5)}) end}
      end
      kopplo.update("on", d.power_on)
      kopplo.update("lock", d.switch_lock)
      kopplo.update("light", d.brightness and math.floor(d.brightness / 2.55 + 0.5))
    end)
end

local function poll()
  if busy then return end
  busy = true
  kopplo.http({url = url, timeout = 5, max_body = 8192}, function(res)
    busy = false
    local d = res.status == 200 and kopplo.json_decode(res.body)
    if type(d) ~= "table" or not next(d) then
      fails = fails + 1
      if res.status == 403 then kopplo.status("Turn on Local API for the meter in the HomeWizard app")
      elseif fails >= 3 then kopplo.status("The meter does not answer") end
      if fails == 3 then for key in pairs(known) do kopplo.update(key, nil) end end
      return
    end
    fails = 0
    kopplo.status()
    if socket == nil then
      socket = false
      kopplo.http({url = base, timeout = 5, max_body = 2048}, function(x)
        local about = x.status == 200 and kopplo.json_decode(x.body)
        socket = type(about) == "table" and about.product_type == "HWE-SKT"
        if socket then state() end
      end)
    elseif socket then state() end
    sum(d, "import")
    sum(d, "export")
    for _, v in ipairs(VALUES) do
      local x = d[v[1]]
      if type(x) == "number" then
        if not known[v[2]] then                           -- every model has others
          known[v[2]] = true
          kopplo.entity{key = v[2], name = v[3], unit = v[4], class = v[5]}
        end
        kopplo.update(v[2], x)
      end
    end
  end)
end
kopplo.after(1, poll)
kopplo.every(kopplo.setting("interval"), poll)
