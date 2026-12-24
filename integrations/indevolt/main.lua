--@use web
local host = "http://" .. trim(kopplo.setting("address"))
if not host:match(":%d+$") then host = host .. ":8080" end
local function call(what, config) return {url = host .. "/rpc/Indevolt." .. what .. "?config=" .. config:gsub("[^%w%-_.]", function(c) return string.format("%%%02X", c:byte()) end), method = "POST", body = "", headers = {Connection = "close"}} end
local again
local function write(t, list, name)
  for i, v in ipairs(list) do list[i] = math.floor(v) end
  order(call("SetData", '{"f":16,"t":' .. t .. ',"v":[' .. table.concat(list, ",") .. "]}"), name, again)
end
local MODES, BACK = {[1] = "Use your own power", [4] = "Steered by the hub", [5] = "By its schedule", [0] = "Portable"}, {["Use your own power"] = 1, ["Steered by the hub"] = 4, ["By its schedule"] = 5}
local STATE = {[1000] = "Resting", [1001] = "Charging", [1002] = "Discharging"}
local power, soc, mode, target = 500, 90, nil, nil
local function go(what) local min = target or 10 write(47015, {what, what == 0 and 0 or power // 1, what == 0 and 0 or what == 1 and soc // 1 or min // 1}, "The battery shall") end
again = poll{who = "The battery", request = function() return call("GetData", '{"t":[7101,142,6105,6107,2101,2108,6000,6001,6002,1501,1502,1505,2104,2105,6004,6005,6006,6007,11016,21028,2618,11011,11009,7171,680,2107,2600,2612,1664,1665,1666,1667]}') end, use = function(d)
  if d["6002"] == nil and d["7101"] == nil then return "not understood" end
  mode, target = d["7101"], tonumber(d["6105"])
  local state = STATE[d["6001"]]
  show("battery", d["6002"], {name = "Battery", unit = "%", class = "battery"})
  show("status", state or "Unknown", {name = "State", type = "sensor"})
  -- The device tells the size; the direction is in the state.
  show("battery_power", tonumber(d["6000"]) and math.abs(d["6000"]) * (d["6001"] == 1001 and -1 or 1), {name = "Battery power, plus is discharging", unit = "W", class = "power"})
  show_all(d, {{"1501", "solar", "Solar power", "W", "power"}, {"1502", "solar_today", "Solar energy today", "kWh", "energy"}, {"1505", "solar_energy", "Solar energy in total", "kWh", "energy", 0.001}, {"2101", "input", "Power taken from the socket", "W", "power"}, {"2108", "output", "Power given to the home", "W", "power"},
    {"11016", "grid", "Meter, plus is buying", "W", "power"}, {"21028", "grid", "Meter, plus is buying", "W", "power"}, {"142", "capacity", "Size of the battery", "kWh", "energy_storage"}, {"6004", "charged_today", "Charged today", "kWh", "energy"}, {"6005", "discharged_today", "Discharged today", "kWh", "energy"}, {"6006", "charged", "Charged in total", "kWh", "energy"}, {"6007", "discharged", "Discharged in total", "kWh", "energy"}, {"2600", "voltage", "Voltage", "V", "voltage", 0.1}})
  show("mode", MODES[mode] or "Unknown", {name = "Works by", type = "select", options = {"Use your own power", "By its schedule", "Steered by the hub"}, on_set = function(v) write(47005, {BACK[v]}, "Works by") end})
  show("order", d["6107"] == 1001 and "Charge" or d["6107"] == 1002 and "Discharge" or "Rest", {name = "The battery shall", type = "select", options = {"Rest", "Charge", "Discharge"}, on_set = function(v)
    if mode ~= 4 then return kopplo.log("The battery does not listen", "Choose 'Steered by the hub' first") end
    go(v == "Charge" and 1 or v == "Discharge" and 2 or 0)
  end})
  show("power", power, {name = "With the power", unit = "W", class = "power", type = "number", min = 50, max = 2400, step = 10, on_set = function(v)
    power = v
    kopplo.update("power", v)
    if mode == 4 and (d["6107"] == 1001 or d["6107"] == 1002) then go(d["6107"] - 1000) end
  end})
  show("charge_to", soc, {name = "Charge to", unit = "%", type = "number", min = 10, max = 100, step = 1, on_set = function(v)
    soc = v
    kopplo.update("charge_to", v)
    if mode == 4 and d["6107"] == 1001 then go(1) end
  end})
  if target then show("lowest", target, {name = "Lowest charge", unit = "%", type = "number", min = 0, max = 100, step = 1, on_set = function(v) write(1142, {v // 1}, "Lowest charge") end}) end
  if d["11011"] then show("output_limit", tonumber(d["11011"]), {name = "Highest output", unit = "W", class = "power", type = "number", min = 0, max = 10800, step = 100, on_set = function(v) write(1147, {v // 1}, "Highest output") end}) end
  if d["2618"] then show("grid_charging", d["2618"] == 1001, {name = "May charge from the grid", type = "switch", on_set = function(v) write(1143, {v and 1 or 0}, "May charge from the grid") end}) end
end}
