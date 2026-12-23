--@use web
local host = "http://" .. trim(kopplo.setting("address"))

local MODE = {[0] = "Heat", "Cool", "Automatic", "Hot water", "Heat and hot water", "Cool and hot water", "Automatic and hot water"}
local QUIET = {[0] = "Off", "Quiet", "Quieter", "Quietest"}
local again
local function set(command, name, from) return function(v)
  if from then for n, text in pairs(from) do if text == v then v = n break end end end
  if type(v) == "boolean" then v = v and 1 or 0 end
  order({url = host .. "/command?" .. command .. "=" .. math.floor(v)}, name, again)
end end
local function options(t) local o = {t[0]} for _, x in ipairs(t) do o[#o + 1] = x end return o end
local function yes(x) return x == 1 end
local function degrees(from, key, name) return {from, key, name, "°C", "temperature", function(x) return type(x) == "number" and x > -78 and x or nil end} end
local LIST = {
  {"Heatpump_State", "on", "On", nil, nil, yes, type = "switch", on_set = set("SetHeatpump", "On")},
  {"Operating_Mode_State", "mode", "Mode", nil, nil, MODE, type = "select", options = options(MODE), on_set = set("SetOperationMode", "Mode", MODE)},
  {"Quiet_Mode_Level", "quiet", "Quiet mode", nil, nil, QUIET, type = "select", options = options(QUIET), on_set = set("SetQuietMode", "Quiet mode", QUIET)},
  degrees("Outside_Temp", "outdoor", "Outdoor"), degrees("Main_Inlet_Temp", "return", "Return"), degrees("Main_Outlet_Temp", "supply", "Supply line"), degrees("Main_Target_Temp", "supply_wanted", "Supply line, wanted"),
  degrees("DHW_Temp", "hot_water", "Hot water"), degrees("Z1_Temp", "zone", "Zone 1"), degrees("Buffer_Temp", "buffer", "Buffer tank"),
  {"DHW_Target_Temp", "water_wanted", "Hot water, wanted", "°C", "temperature", type = "number", min = 40, max = 65, step = 1, on_set = set("SetDHWTemp", "Hot water, wanted")},
  {"Force_DHW_State", "water_now", "Make hot water now", nil, nil, yes, type = "switch", on_set = set("SetForceDHW", "Make hot water now")},
  {"Compressor_Freq", "compressor", "Compressor", "Hz", "frequency"}, {"Pump_Flow", "flow", "Water flow", "L/min"},
  {"Operations_Hours", "hours", "Running time", "h", "duration"}, {"Operations_Counter", "starts", "Starts"},
  {"Defrosting_State", "defrost", "Defrosting", nil, nil, yes, type = "binary_sensor"}, {"Error", "error", "Fault"},
}
again = poll{who = "The HeishaMon", url = host .. "/json", use = function(d)
  if type(d.heatpump) ~= "table" then return "not understood" end
  local v = {}
  for _, x in ipairs(d.heatpump) do if type(x) == "table" and x.Name then v[x.Name] = tonumber(x.Value) or x.Value end end
  show_all(v, LIST)
  -- -5 to 5 is a shift of the heating curve, above that it is a temperature.
  local direct = v.Heating_Mode == 1
  show("heat_wanted", v.Z1_Heat_Request_Temp, {name = direct and "Supply line, zone 1" or "Heating curve, shift", unit = direct and "°C" or "K", class = direct and "temperature" or nil, type = "number",
    min = direct and 20 or -5, max = direct and 55 or 5, step = 1, on_set = set("SetZ1HeatRequestTemperature", "Heating")})
  -- Newer heat pumps leave these at 0 and tell the finer values in other places.
  local function sum(list) local s for _, k in ipairs(list) do if type(v[k]) == "number" then s = (s or 0) + v[k] end end return s end
  show("power", sum{"Heat_Power_Consumption", "DHW_Power_Consumption", "Cool_Power_Consumption"}, {name = "Power", unit = "W", class = "power"})
  show("heat_power", sum{"Heat_Power_Production", "DHW_Power_Production", "Cool_Power_Production"}, {name = "Heat power", unit = "W", class = "power"})
end}
