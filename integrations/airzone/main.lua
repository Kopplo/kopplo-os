--@use web
local host = "http://" .. trim(kopplo.setting("address"))
if not host:match(":%d+$") then host = host .. ":3000" end
local MODE, BACK = {"Off", "Cool", "Heat", "Fan", "Dry", "Extra heating", "Automatic"}, {}
for i, name in ipairs(MODE) do BACK[name] = i end
local again
local function send(x, json, name)
  json.systemID, json.zoneID = x.systemID, x.zoneID
  order({url = host .. "/api/v1/hvac", method = "PUT", json = json}, name, again)
end
again = poll{who = "The Airzone", max_body = 131072, request = function() return {url = host .. "/api/v1/hvac", json = {systemID = 0, zoneID = 0}, max_body = 131072} end, use = function(d)
  local systems = type(d.systems) == "table" and d.systems or d.data and {d}
  if not systems then return "not understood" end
  for _, s in ipairs(systems) do
    for _, x in ipairs(type(s.data) == "table" and s.data or {}) do
      if tonumber(x.zoneID) then
        x.systemID, x.zoneID = math.floor(x.systemID or 1), math.floor(x.zoneID)
        local k = "s" .. x.systemID .. "z" .. x.zoneID .. "_"
        local name = x.name and x.name ~= "" and x.name or "Zone " .. x.zoneID
        local about = {id = k:sub(1, -2), name = name}
        local f = x.units == 1
        local function c(t) t = tonumber(t) return t and f and tonumber(string.format("%.1f", (t - 32) / 1.8)) or t end
        show(k .. "temperature", c(x.roomTemp), {name = "Temperature", unit = "°C", class = "temperature", device = about})
        if x.humidity and x.humidity ~= 0 then show(k .. "humidity", tonumber(x.humidity), {name = "Humidity", unit = "%", class = "humidity", device = about}) end
        show(k .. "on", x.on == 1, {name = "On", type = "switch", device = about, on_set = function(v) send(x, {on = v and 1 or 0}, name .. ", on") end})
        if x.setpoint then show(k .. "set", c(x.setpoint), {name = "Set temperature", unit = "°C", class = "temperature", type = "number", min = c(x.minTemp) or 15, max = c(x.maxTemp) or 30, step = 0.5, device = about, on_set = function(v) send(x, {setpoint = f and v * 1.8 + 32 or v}, name .. ", set temperature") end}) end
        show(k .. "demand", x.air_demand == 1 or x.floor_demand == 1 or x.cold_demand == 1 or x.heat_demand == 1, {name = "Asks for air or heat", type = "binary_sensor", class = "running", device = about})
        show(k .. "problem", type(x.errors) == "table" and #x.errors > 0, {name = "Problem", type = "binary_sensor", class = "problem", device = about})
        if tonumber(x.battery) then show(k .. "battery", x.battery, {name = "Battery", unit = "%", class = "battery", device = about}) end
        -- Only the zone that leads can change between heating and cooling.
        if type(x.modes) == "table" and #x.modes > 1 then
          local options = {}
          for _, m in ipairs(x.modes) do if MODE[m] then options[#options + 1] = MODE[m] end end
          show(k .. "mode", MODE[x.mode], {name = "Mode of the system", type = "select", options = options, device = about, on_set = function(v) send(x, {mode = BACK[v]}, name .. ", mode") end})
        end
      end
    end
  end
end}
