local url = "http://" .. kopplo.setting("address"):gsub("%s", "") .. "/api/v1/data"
-- name in the answer, key, name, unit, class
local VALUES = {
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

local function poll()
  if busy then return end
  busy = true
  kopplo.http({url = url, timeout = 5, max_body = 8192}, function(res)
    busy = false
    local d = res.status == 200 and kopplo.json_decode(res.body)
    if type(d) ~= "table" then
      fails = fails + 1
      if res.status == 403 then kopplo.status("Turn on Local API for the meter in the HomeWizard app")
      elseif fails >= 3 then kopplo.status("The meter does not answer") end
      if fails == 3 then for key in pairs(known) do kopplo.update(key, nil) end end
      return
    end
    fails = 0
    kopplo.status()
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
