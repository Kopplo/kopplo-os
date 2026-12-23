--@use session
local BASE = "https://api-1.adax.no/client-api"
local cloud = session{sign_in = function()
  return {url = BASE .. "/auth/token", headers = {["Content-Type"] = "application/x-www-form-urlencoded"}, body = "grant_type=password&username=" .. trim(kopplo.setting("account")):gsub("[^%w]", "") .. "&password=" .. kopplo.setting("password"):gsub("[^%w%-._~]", function(c) return string.format("%%%02X", c:byte()) end)}
end, use = function(d) return d.access_token, tonumber(d.expires_in) end}
local again
local function set(room, body, name) body.id = room order({url = BASE .. "/rest/v1/control/", json = {rooms = {body}}}, name, again, cloud) end
again = poll{who = "Adax", ask = cloud, url = BASE .. "/rest/v1/content/?withEnergy=1", use = function(d)
  if type(d.rooms) ~= "table" then return "not understood" end
  for _, r in ipairs(d.rooms) do if type(r) == "table" and math.tointeger(r.id) then
    local id, number = "r" .. math.tointeger(r.id), math.tointeger(r.id)
    local device = {id = id, name = r.name or id}
    local wanted = tonumber(r.targetTemperature)
    show(id, tonumber(r.temperature) and r.temperature / 100, {name = "Temperature", unit = "°C", class = "temperature", device = device})
    show(id .. "_wanted", wanted and wanted / 100, {name = "Wanted temperature", unit = "°C", class = "temperature", type = "number", min = 5, max = 35, step = 1, device = device,
      on_set = function(v) set(number, {heatingEnabled = true, targetTemperature = tostring(math.floor(v * 100 + 0.5))}, "Wanted temperature") end})
    if type(r.heatingEnabled) == "boolean" then
      show(id .. "_on", r.heatingEnabled, {name = "Heating", type = "switch", device = device, on_set = function(on) set(number, {heatingEnabled = on, targetTemperature = on and tostring(math.floor(wanted or 2000)) or nil}, "Heating") end})
    end
    local sum
    for _, x in ipairs(type(d.devices) == "table" and d.devices or {}) do if x.roomId == r.id and tonumber(x.energyWh) then sum = (sum or 0) + x.energyWh end end
    show(id .. "_energy", sum and sum / 1000, {name = "Energy", unit = "kWh", class = "energy", device = device})
  end end
end}
