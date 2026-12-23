--@use web
local host = "http://" .. trim(kopplo.setting("address"))

local again, sn
local function set(key, name, factor) return function(x)
  if not sn then return end
  local p = {[key] = math.floor(x * (factor or 1) + 0.5)}
  
  order({url = host .. "/properties/write", json = {sn = sn, properties = p}}, name, again)
end end
again = poll{who = "The SolarFlow", url = host .. "/properties/report", use = function(d)
  local p = d.properties
  if type(p) ~= "table" then return "not understood" end
  sn = d.sn or sn
  show_all(p, {
    {"solarInputPower", "solar", "Solar power", "W", "power"}, {"electricLevel", "battery", "Battery", "%", "battery"},
    {"outputHomePower", "output", "Power to the house", "W", "power"}, {"gridInputPower", "input", "Power from the grid to the battery", "W", "power"},
    {"solarPower1", "solar_1", "Solar power, input 1", "W", "power"}, {"solarPower2", "solar_2", "Solar power, input 2", "W", "power"}, {"solarPower3", "solar_3", "Solar power, input 3", "W", "power"}, {"solarPower4", "solar_4", "Solar power, input 4", "W", "power"},
    {"packState", "status", "Status", nil, nil, {[0] = "Resting", "Charging", "Discharging"}}, {"remainOutTime", "time_left", "Time left", "min", "duration"},
    {"acMode", "mode", "Mode", nil, nil, {"Charge from the grid", "Give to the house"}, type = "select", options = {"Charge from the grid", "Give to the house"}, on_set = function(x) set("acMode", "Mode")(x == "Charge from the grid" and 1 or 2) end},
    {"outputLimit", "output_limit", "Highest power to the house", "W", "power", type = "number", min = 0, max = 2400, step = 10, on_set = set("outputLimit", "Highest power to the house")},
    {"inputLimit", "input_limit", "Highest power from the grid", "W", "power", type = "number", min = 0, max = 2400, step = 10, on_set = set("inputLimit", "Highest power from the grid")},
    {"socSet", "charge_to", "Charge to", "%", "battery", 0.1, type = "number", min = 70, max = 100, step = 1, on_set = set("socSet", "Charge to", 10)},
    {"minSoc", "keep", "Keep at least", "%", "battery", 0.1, type = "number", min = 0, max = 50, step = 1, on_set = set("minSoc", "Keep at least", 10)},
  })
  if p.packInputPower or p.outputPackPower then show("battery_power", (p.packInputPower or 0) - (p.outputPackPower or 0), {name = "Power from the battery", unit = "W", class = "power"}) end
end}
