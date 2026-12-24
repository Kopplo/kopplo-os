--@use web
local host = "http://" .. trim(kopplo.setting("address"))
local headers = option("password") and {Authorization = "Basic " .. kopplo.base64("admin:" .. kopplo.setting("password"))} or {}
local want, power = "Rest", 3000
local again, schedule
again = poll{who = "The Homevolt", denied = "The Homevolt refuses the password", url = host .. "/ems.json", headers = headers, max_body = 65536, keys = nil, use = function(d)
  local a = type(d.aggregated) == "table" and d.aggregated or pick(d, "ems.1")
  if type(a) ~= "table" or type(a.ems_data) ~= "table" then return "not understood" end
  show_all(a, {{"ems_data.soc_avg", "battery", "Battery", "%", "battery"}, {"ems_data.power", "battery_power", "Battery power, plus is discharging", "W", "power"}, {"op_state_str", "status", "State", nil, nil, function(x) return tostring(x):sub(1, 1):upper() .. tostring(x):sub(2) end},
    {"ems_aggregate.imported_kwh", "charged", "Charged in total", "kWh", "energy"}, {"ems_aggregate.exported_kwh", "discharged", "Discharged in total", "kWh", "energy"}, {"ems_data.sys_temp", "temperature", "Temperature", "°C", "temperature", 0.1}, {"ems_data.frequency", "frequency", "Frequency", "Hz", "frequency", 0.001},
    {"ems_voltage.l1", "voltage_l1", "Voltage L1", "V", "voltage", 0.1}, {"ems_voltage.l2", "voltage_l2", "Voltage L2", "V", "voltage", 0.1}, {"ems_voltage.l3", "voltage_l3", "Voltage L3", "V", "voltage", 0.1},
    {"ems_prediction.avail_ch_pwr", "charge_possible", "Can charge with", "W", "power"}, {"ems_prediction.avail_di_pwr", "discharge_possible", "Can discharge with", "W", "power"}, {"ems_prediction.avail_di_energy", "energy_left", "Energy left in it", "kWh", "energy_storage", 0.001}, {"error_str", "error", "Error"}})
  for _, s in ipairs(type(d.sensors) == "table" and d.sensors or {}) do
    if s.available ~= false and s["function"] == "grid" then show_all(s, {{"total_power", "grid", "Grid, plus is buying", "W", "power"}, {"energy_imported", "bought", "Energy from the grid", "kWh", "energy"}, {"energy_exported", "sold", "Energy to the grid", "kWh", "energy"}})
    elseif s.available ~= false and s["function"] == "solar" then show_all(s, {{"total_power", "solar", "Solar power", "W", "power"}, {"energy_exported", "solar_energy", "Solar energy in total", "kWh", "energy"}}) end
  end
end}
-- Orders go as the lines of its console. They count only while local control is on, and stop when Tibber has it again.
local function command(cmd, name, after) order({url = host .. "/console.json", body = "cmd=" .. cmd:gsub(" ", "+"), headers = {Authorization = headers.Authorization, ["Content-Type"] = "application/x-www-form-urlencoded"}}, name, after) end
local DO = {Rest = 0, Charge = 3, Discharge = 4, ["Charge from the sun"] = 7}
local function go() command("sched_set " .. DO[want] .. (want ~= "Rest" and " -s " .. power // 1 or ""), "The battery shall", again) end
local ALL = {"Rest", "Charge", "Discharge", "Charge from the sun"}
schedule = poll{who = "The Homevolt", denied = "The Homevolt refuses the password", url = host .. "/schedule.json", headers = headers, first = 4, every = 60, keys = {local_control = true, order = true, power = true}, use = function(d)
  if type(d.local_mode) ~= "boolean" then return "not understood" end
  show("local_control", d.local_mode, {name = "Local control", type = "switch", on_set = function(v)
    order({url = host .. "/params.json", body = "k=settings_local&v=" .. tostring(v) .. "&store=1", headers = {Authorization = headers.Authorization, ["Content-Type"] = "application/x-www-form-urlencoded"}}, "Local control", schedule)
  end})
  local now = pick(d, "schedule.1.type")
  for name, n in pairs(DO) do if d.local_mode and #d.schedule == 1 and n == now then want = name end end
  show("order", want, {name = "The battery shall", type = "select", options = ALL, on_set = function(v)
    if not d.local_mode then return kopplo.log("The battery does not listen", "Turn on local control first") end
    want = v
    kopplo.update("order", v)
    go()
  end})
  show("power", power, {name = "With the power", unit = "W", class = "power", type = "number", min = 200, max = 12000, step = 100, on_set = function(v)
    power = v
    kopplo.update("power", v)
    if d.local_mode and want ~= "Rest" then go() end
  end})
end}
