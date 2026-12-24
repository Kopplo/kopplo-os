--@use web
local host = "http://" .. trim(kopplo.setting("address"))
local headers = option("user") and {Authorization = "Basic " .. kopplo.base64(option("user") .. ":" .. (option("password") or ""))} or nil
if headers then host = host .. "/protect" end
local STATE = {[0] = "By OpenTherm", [15] = "External boiler", [24] = "Frost protection", [37] = "Heating", [51] = "Hot water", [85] = "Sensor test", [102] = "Heating", [103] = "Waits to heat", [104] = "Heating low", [126] = "Resting", [127] = "Off", [153] = "Pump runs on", [170] = "Service", [204] = "Hot water", [230] = "Starting", [231] = "Pump runs on", [240] = "Boiler", [255] = "Buffer"}
local again
again = poll{who = "The gateway", denied = "The gateway refuses the login", url = host .. "/data.json?heater=0", headers = headers, use = function(d)
  local function v(k) local hi, lo = tonumber(d[k .. "_msb"]), tonumber(d[k .. "_lsb"]) local x = hi and lo and (hi * 256 + lo) / 100 return x and x < 327 and x or nil end
  local io = math.tointeger(d.IO)
  if not io then return "not understood" end
  for _, x in ipairs{{"ch_temp", "flow", "Flow temperature", "°C", "temperature"}, {"tap_temp", "water", "Hot water", "°C", "temperature"}, {"ch_pressure", "pressure", "Water pressure", "bar", "pressure"}} do if v(x[1]) then show(x[2], v(x[1]), {name = x[3], unit = x[4], class = x[5]}) end end
  local failed = io & 1 ~= 0
  show("status", failed and "Fault " .. tostring(d.displ_code) or STATE[d.displ_code] or "Unknown", {name = "State", type = "sensor"})
  show("fault", failed, {name = "Fault", type = "binary_sensor", class = "problem"})
  show("burning", io & 8 ~= 0, {name = "Burns", type = "binary_sensor", class = "running"})
  show("pump", io & 2 ~= 0, {name = "Pump", type = "binary_sensor", class = "running"})
  show("tapping", io & 4 ~= 0, {name = "Hot water runs", type = "binary_sensor", class = "running"})
  for r = 1, 2 do
    local now = v("room_temp_" .. r)
    if now then
      local k, tail = "r" .. r .. "_", r == 2 and " 2" or ""
      show(k .. "temperature", now, {name = "Room temperature" .. tail, unit = "°C", class = "temperature"})
      -- What was asked for from outside counts; without that, what the thermostat says.
      local set = v("room_set_ovr_" .. r)
      if not set or set == 0 then set = v("room_temp_set_" .. r) end
      show(k .. "set", set, {name = "Set temperature" .. tail, unit = "°C", class = "temperature", type = "number", min = 5, max = 30, step = 0.5, on_set = function(to)
        order({url = host .. "/data.json?heater=0&thermostat=" .. r - 1 .. "&setpoint=" .. math.floor((to - 5) * 10 + 0.5), headers = headers}, "Set temperature" .. tail, again)
      end})
    end
  end
end}
