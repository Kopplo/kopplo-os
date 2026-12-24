--@use web
local base, headers = "https://api.teslemetry.com/api/1/", {Authorization = "Bearer " .. trim(kopplo.setting("token"))}
local KM = 1.609344
local VALUES = {
  {"charge_state.battery_level", "battery", "Battery", "%", "battery"}, {"charge_state.battery_range", "range", "Range", "km", "distance", function(x) return tonumber(string.format("%.0f", x * KM)) end}, {"charge_state.charging_state", "charging", "Charging"},
  {"charge_state.charger_power", "power", "Charging power", "kW", "power"}, {"charge_state.charge_energy_added", "added", "Energy this time", "kWh", "energy"}, {"charge_state.charger_actual_current", "current", "Charging current", "A", "current"}, {"charge_state.charger_voltage", "voltage", "Voltage", "V", "voltage"},
  {"charge_state.minutes_to_full_charge", "left", "Time until full", "min", "duration"}, {"climate_state.inside_temp", "inside", "Temperature inside", "°C", "temperature"}, {"climate_state.outside_temp", "outside", "Temperature outside", "°C", "temperature"},
  {"vehicle_state.odometer", "odometer", "Driven in total", "km", "distance", function(x) return tonumber(string.format("%.0f", x * KM)) end}, {"vehicle_state.locked", "locked", "Locked", type = "binary_sensor"}, {"vehicle_state.sentry_mode", "sentry", "Sentry mode", type = "binary_sensor"},
  {"vehicle_state.tpms_pressure_fl", "tyre_fl", "Tyre, front left", "bar", "pressure"}, {"vehicle_state.tpms_pressure_fr", "tyre_fr", "Tyre, front right", "bar", "pressure"}, {"vehicle_state.tpms_pressure_rl", "tyre_rl", "Tyre, rear left", "bar", "pressure"}, {"vehicle_state.tpms_pressure_rr", "tyre_rr", "Tyre, rear right", "bar", "pressure"},
}
local denied, cars = "Teslemetry refuses the token", {}
local function tell(vin, command, args, name) order({url = base .. "vehicles/" .. vin .. "/command/" .. command, method = "POST", json = args or {}, headers = headers, timeout = 40}, name, cars[vin]) end
local function car(vin, first)
  local k = key_of("t" .. vin:sub(-6)) .. "_"
  local keys = {}
  for _, v in ipairs(VALUES) do keys[k .. v[2]] = true end
  for _, x in ipairs{"charge", "limit", "amps", "climate"} do keys[k .. x] = true end
  cars[vin] = poll{who = "Teslemetry", denied = denied, first = first, url = base .. "vehicles/" .. vin .. "/vehicle_data", headers = headers, keys = keys, max_body = 131072, use = function(d)
    local x = d.response
    if type(x) ~= "table" then return "not understood" end
    local about = {id = k:sub(1, -2), name = x.display_name or pick(x, "vehicle_state.vehicle_name") or "Tesla", model = pick(x, "vehicle_config.car_type")}
    show_all(x, VALUES, k, about)
    local cs, cl = x.charge_state or {}, x.climate_state or {}
    if type(cs.charging_state) == "string" then show(k .. "charge", cs.charging_state == "Charging" or cs.charging_state == "Starting", {name = "Charge", type = "switch", device = about, on_set = function(v) tell(vin, v and "charge_start" or "charge_stop", nil, "Charge") end}) end
    show_all(x, {{"charge_state.charge_limit_soc", "limit", "Charge to", "%", type = "number", min = 50, max = 100, step = 1, on_set = function(v) tell(vin, "set_charge_limit", {percent = math.floor(v)}, "Charge to") end},
      {"charge_state.charge_current_request", "amps", "Highest current", "A", "current", type = "number", min = 5, max = math.max(5, math.floor(tonumber(cs.charge_current_request_max) or 32)), step = 1, on_set = function(v) tell(vin, "set_charging_amps", {charging_amps = math.floor(v)}, "Highest current") end},
      {"climate_state.is_climate_on", "climate", "Climate", type = "switch", on_set = function(v) tell(vin, v and "auto_conditioning_start" or "auto_conditioning_stop", nil, "Climate") end}}, k, about)
  end,
  -- 408: the car sleeps. What was known last is left as it is.
  ask = function(r, done) request(r, function(d, res) if res.status == 408 then return done({response = {}}, res) end done(d, res) end) end}
end
poll{who = "Teslemetry", denied = denied, url = base .. "products", headers = headers, every = 3600, keys = {}, max_body = 131072, use = function(d)
  if type(d.response) ~= "table" then return "not understood" end
  local n = 0
  for _, x in ipairs(d.response) do
    if x.vin and not cars[x.vin] then n = n + 1 car(x.vin, n) end
  end
end}
