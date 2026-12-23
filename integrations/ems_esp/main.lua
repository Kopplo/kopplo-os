--@use web
local host = "http://" .. trim(kopplo.setting("address"))

local token = option("token")
local again, thermo
local function set(path, name, thermostat) return function(v)
  order({url = host .. "/api/" .. path, headers = token and {Authorization = "Bearer " .. trim(token)} or nil, json = {value = v}}, name, thermostat and thermo or again)
end end
local function yes(x) if type(x) == "boolean" then return x end if x == nil then return nil end return x == "on" or x == 1 end
local function first(d, ...) for _, p in ipairs{...} do local x = pick(d, p) if x ~= nil and type(x) ~= "table" then return x end end end
local function degrees(key, name, x) show(key, tonumber(x), {name = name, unit = "°C", class = "temperature"}) end
again = poll{who = "The EMS-ESP", url = host .. "/api/boiler", denied = "The EMS-ESP asks for a login", use = function(d)
  if not next(d) then return "not understood" end
  degrees("outdoor", "Outdoor", d.outdoortemp) degrees("supply", "Supply line", d.curflowtemp) degrees("return", "Return", d.rettemp)
  degrees("supply_wanted", "Supply line, wanted", d.selflowtemp) degrees("hot_water", "Hot water", first(d, "dhw.curtemp", "wwcurtemp", "dhw.storagetemp1"))
  show("water_wanted", tonumber(first(d, "dhw.seltemp", "wwseltemp") or ""), {name = "Hot water, wanted", unit = "°C", class = "temperature", type = "number", min = 30, max = 65, step = 1, on_set = set("boiler/dhw/seltemp", "Hot water, wanted")})
  show("burner", tonumber(d.curburnpow), {name = "Burner", unit = "%"})
  show("activity", d.hpactivity, {name = "The heat pump does"})
  show("power", tonumber(d.hpcurrpower), {name = "Power", unit = "W", class = "power"})
  show("energy", tonumber(d.metertotal or d.nrgconstotal), {name = "Electricity in total", unit = "kWh", class = "energy"})
  show("heat", tonumber(d.nrgtotal), {name = "Heat in total", unit = "kWh", class = "energy"})
  show("pressure", tonumber(d.syspress), {name = "Water pressure", unit = "bar", class = "pressure"})
  show("heating", yes(d.heatingactive), {name = "Heating", type = "binary_sensor"})
  show("tapping", yes(first(d, "dhw.tapactive", "wwtapactivated", "tapwateractive")), {name = "Making hot water", type = "binary_sensor"})
  show("service", first(d, "servicecode"), {name = "Service code"})
end}
-- Not everybody has a thermostat on the same wires.
local MODES = {"off", "manual", "auto"}
thermo = poll{who = "The EMS-ESP", first = 3, keys = {}, url = host .. "/api/thermostat", use = function(d)
  for n = 1, 4 do
    local c = d["hc" .. n]
    if type(c) == "table" then
      local p, device = "hc" .. n .. "_", {id = "hc" .. n, name = "Heating circuit " .. n}
      local where = "thermostat/hc" .. n .. "/"
      show(p .. "room", tonumber(c.currtemp), {name = "Room", unit = "°C", class = "temperature", device = device})
      show(p .. "wanted", tonumber(c.seltemp), {name = "Room, wanted", unit = "°C", class = "temperature", type = "number", min = 5, max = 30, step = 0.5, device = device, on_set = set(where .. "seltemp", "Room, wanted", true)})
      local fits
      for _, m in ipairs(MODES) do fits = fits or m == c.mode end
      show(p .. "mode", c.mode, {name = "Mode", type = fits and "select" or "sensor", options = fits and MODES or nil, device = device, on_set = fits and set(where .. "mode", "Mode", true) or nil})
    end
  end
end}
