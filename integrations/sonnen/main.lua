--@use web
local host = "http://" .. trim(kopplo.setting("address"))
local headers = {["Auth-Token"] = trim(kopplo.setting("token"))}
local MODE = {["1"] = "Manual", ["2"] = "Self use", ["6"] = "Module extension", ["10"] = "Time of use", ["11"] = "Optimised"}
local again
local function set(key, name) return function(x) order({url = host .. "/api/v2/configurations", method = "PUT", headers = headers, json = {[key] = x}}, name, again) end end
local function mode(x) x = MODE[tostring(x)] return x end
again = poll{who = "The battery", url = host .. "/api/v2/status", headers = headers, denied = "The battery refuses the token", use = function(d)
  if type(d.USOC) ~= "number" then return "not understood" end
  show_all(d, {
    {"Production_W", "solar", "Solar power", "W", "power"}, {"Consumption_W", "house", "Power to the house", "W", "power"},
    {"GridFeedIn_W", "grid", "Power from the grid", "W", "power", -1}, {"Pac_total_W", "battery_power", "Power from the battery", "W", "power"},
    {"USOC", "battery", "Battery", "%", "battery"}, {"RemainingCapacity_Wh", "remaining", "Energy in the battery", "kWh", "energy_storage", 0.001}, {"SystemStatus", "status", "Status"},
    {"OperatingMode", "mode", "Mode", nil, nil, mode, type = "select", options = {"Manual", "Self use", "Time of use", "Optimised"}, on_set = function(x) for k, v in pairs(MODE) do if v == x then set("EM_OperatingMode", "Mode")(k) end end end},
    {"BackupBuffer", "reserve", "Reserve", "%", "battery", function(x) return tonumber(x) end, type = "number", min = 0, max = 100, step = 5, on_set = function(x) set("EM_USOC", "Reserve")(tostring(math.floor(x))) end},
  })
end}
