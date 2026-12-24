--@use web
local host = "http://" .. trim(kopplo.setting("address"))
local MODES, FANS, again = {"Off", "Heat", "Cool", "Auto"}, {"Auto", "Circulate", "On"}, nil
local function c(f) return type(f) == "number" and f >= 0 and math.floor((f - 32) / 1.8 * 10 + 0.5) / 10 or nil end
local function send(body, name) order({url = host .. "/tstat", json = body}, name, again) end
local function at(list, v) for i, x in ipairs(list) do if x == v then return i - 1 end end end
again = poll{who = "The thermostat", url = host .. "/tstat", use = function(d)
  if d.tmode == nil then return "not understood" end
  show("temperature", c(d.temp), {name = "Temperature", unit = "°C", class = "temperature"})
  show("mode", MODES[d.tmode + 1], {name = "Mode", type = "select", options = MODES, on_set = function(v) send({tmode = at(MODES, v)}, "Mode") end})
  show("action", ({"Resting", "Heating", "Cooling"})[(d.tstate or 0) + 1], {name = "Doing"})
  show("fan", FANS[(d.fmode or 0) + 1], {name = "Fan", type = "select", options = FANS, on_set = function(v) send({fmode = at(FANS, v)}, "Fan") end})
  show("fan_runs", d.fstate == 1, {name = "Fan runs", type = "binary_sensor", class = "running"})
  show("hold", d.hold == 1, {name = "Hold the temperature", type = "switch", on_set = function(on) send({hold = on and 1 or 0}, "Hold the temperature") end})
  local cool = d.tmode == 2 or d.tmode == 3 and d.t_cool ~= nil
  show("target", c(cool and d.t_cool or d.t_heat), {name = "Wanted temperature", unit = "°C", class = "temperature", type = "number", min = 5, max = 32, step = 0.5, on_set = function(v)
    -- The thermostat counts in half degrees Fahrenheit.
    local f = math.floor((v * 1.8 + 32) * 2 + 0.5) / 2
    if d.tmode == 0 then return kopplo.log("The temperature can be changed when the thermostat heats or cools") end
    send({[cool and "t_cool" or "t_heat"] = f}, "Wanted temperature")
  end})
end}
