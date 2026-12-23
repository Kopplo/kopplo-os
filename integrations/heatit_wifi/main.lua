--@use web
local host = "http://" .. trim(kopplo.setting("address"))

local MODE = {[0] = "Off", "Heat", "Cool", "Eco"}
local again
local function set(what, name) return function(v) order({url = host .. "/api/parameters", json = {[what] = v}}, name, again) end end
local function degrees(from, key, name) return {from, key, name, "°C", "temperature", function(x) return type(x) == "number" and x > -40 and x < 100 and x or nil end} end
again = poll{who = "The thermostat", url = host .. "/api/status", use = function(d)
  if type(d.parameters) ~= "table" then return "not understood" end
  show_all(d, {
    degrees("internalTemperature", "room", "Room"), degrees("floorTemperature", "floor", "Floor"), degrees("externalTemperature", "external", "External sensor"),
    {"parameters.operatingMode", "mode", "Mode", nil, nil, MODE, type = "select", options = {"Off", "Heat", "Cool", "Eco"},
      on_set = function(v) for n, text in pairs(MODE) do if text == v then set("operatingMode", "Mode")(n) end end end},
    {"parameters.heatingSetpoint", "wanted", "Wanted temperature", "°C", "temperature", type = "number", min = 5, max = 35, step = 0.5, on_set = set("heatingSetpoint", "Wanted temperature")},
    {"parameters.ecoSetpoint", "eco", "Eco temperature", "°C", "temperature", type = "number", min = 5, max = 35, step = 0.5, on_set = set("ecoSetpoint", "Eco temperature")},
    {"currentPower", "power", "Power", "W", "power"}, {"totalConsumption", "energy", "Energy", "kWh", "energy"},
  })
end}
