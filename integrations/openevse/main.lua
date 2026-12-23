--@use web
local host = "http://" .. trim(kopplo.setting("address"))

local user, headers = trim(option("user")), nil
if user ~= "" then headers = {Authorization = "Basic " .. kopplo.base64(user .. ":" .. (option("password") or ""))} end
local STATE = {[0] = "Starting", "No car", "Connected", "Charging", "Ventilation needed", "Fault: car", "Fault: leakage", "Fault: no earth", "Fault: contactor", "Fault: self test", "Fault: too hot", "Fault: too much current", [254] = "Waiting", [255] = "Off"}
local again, on
local function change(body, name) order({url = host .. "/override", headers = headers, json = body}, name, again) end
again = poll{who = "The charger", url = host .. "/status", headers = headers, use = function(d)
  if type(d.state) ~= "number" then return "not understood" end
  on = d.status ~= "disabled"
  show_all(d, {
    {"state", "status", "Status", nil, nil, STATE},
    {"vehicle", "connected", "Car connected", nil, "plug", function(x) return x == 1 or x == true end, type = "binary_sensor"},
    {"amp", "current", "Charging current", "A", "current", function(x) return x > 100 and x / 1000 or x end},
    {"voltage", "voltage", "Mains voltage", "V", "voltage"},
    {"session_energy", "session", "Energy this time", "kWh", "energy", 0.001},
    {"total_energy", "energy", "Energy in total", "kWh", "energy"},
    {"temp", "temperature", "Temperature", "°C", "temperature", function(x) return type(x) == "number" and x / 10 or nil end},
    {"pilot", "limit", "Highest current", "A", "current", type = "number", min = 6, max = 48, step = 1,
      on_set = function(x) change({state = on and "active" or "disabled", charge_current = math.floor(x)}, "Highest current") end},
  })
  local amp = type(d.amp) == "number" and (d.amp > 100 and d.amp / 1000 or d.amp)
  show("power", d.power or amp and d.voltage and math.floor(amp * d.voltage + 0.5), {name = "Charging power", unit = "W", class = "power"})
  show("charge", on, {name = "Charging allowed", type = "switch", on_set = function(x) change({state = x and "active" or "disabled"}, "Charging allowed") end})
end}
