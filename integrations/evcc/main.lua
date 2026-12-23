--@use web
local host = "http://" .. trim(kopplo.setting("address"))
if not host:match(":%d+$") then host = host .. ":7070" end
local MODE = {off = "Off", pv = "Solar only", minpv = "Least and solar", now = "Fast"}
local again
local function post(path, name) order({url = host .. "/api/" .. path, method = "POST"}, name, again) end
local function point(n, l)
  local at = "loadpoints/" .. n .. "/"
  local function num(path) return function(x) post(at .. path .. "/" .. math.floor(x), path) end end
  show_all(l, {
    {"mode", "mode", "Mode", nil, nil, MODE, type = "select", options = {"Off", "Solar only", "Least and solar", "Fast"}, on_set = function(x) for k, v in pairs(MODE) do if v == x then post(at .. "mode/" .. k, "Mode") end end end},
    {"connected", "connected", "Car connected", nil, "plug", type = "binary_sensor"},
    {"charging", "charging", "Charging", nil, "battery_charging", type = "binary_sensor"},
    {"chargePower", "power", "Charging power", "W", "power"},
    {"chargedEnergy", "session", "Energy this time", "kWh", "energy", 0.001},
    {"vehicleTitle", "car", "Car"},
    {"vehicleSoc", "soc", "Battery of the car", "%", "battery", function(x) return x > 0 and x or nil end},
    {"vehicleRange", "range", "Range", "km", "distance", function(x) return x > 0 and x or nil end},
    {"limitSoc", "limit_soc", "Charge to", "%", "battery", type = "number", min = 0, max = 100, step = 5, on_set = num("limitsoc")},
    {"minCurrent", "current_min", "Lowest current", "A", "current", type = "number", min = 6, max = 32, step = 1, on_set = num("mincurrent")},
    {"maxCurrent", "current_max", "Highest current", "A", "current", type = "number", min = 6, max = 32, step = 1, on_set = num("maxcurrent")},
  }, "point" .. n .. "_", {id = "point" .. n, name = l.title and l.title ~= "" and l.title or "Charging point " .. n})
end
again = poll{who = "evcc", url = host .. "/api/state", max_body = 262144, use = function(d)
  d = d.result or d
  if type(d.loadpoints) ~= "table" then return "not understood" end
  local W, E = {"W", "power"}, nil
  local function first(...) for _, p in ipairs{...} do local x = pick(d, p) if type(x) == "number" then return x end end end
  show("solar", first("pvPower"), {name = "Solar power", unit = "W", class = "power"})
  show("grid", first("grid.power", "gridPower"), {name = "Power from the grid", unit = "W", class = "power"})
  show("house", first("homePower"), {name = "Power to the house", unit = "W", class = "power"})
  if first("battery.soc", "batterySoc") then
    show("battery_power", first("battery.power", "batteryPower"), {name = "Power from the battery", unit = "W", class = "power"})
    show("battery", first("battery.soc", "batterySoc"), {name = "Battery", unit = "%", class = "battery"})
  end
  show("price", first("tariffGrid"), {name = "Electricity price", unit = (type(d.currency) == "string" and d.currency or "EUR") .. "/kWh", class = "monetary"})
  for n, l in ipairs(d.loadpoints) do point(n, l) end
end}
