--@use session
local site = "https://api-1.adax.no/client-api"
local function enc(s) return (s:gsub("[^%w%-_.~]", function(c) return string.format("%%%02X", c:byte()) end)) end
local cloud = session{sign_in = function()
  return {url = site .. "/auth/token", headers = {["Content-Type"] = "application/x-www-form-urlencoded", Accept = "application/json"}, body = "grant_type=password&username=" .. enc(trim(kopplo.setting("user"))) .. "&password=" .. enc(kopplo.setting("password"))}
end, use = function(d) return d.access_token, tonumber(d.expires_in) end}
local again
local function set(room, x, name) x.id = room order({url = site .. "/rest/v1/control/", json = {rooms = {x}}}, name, nil, cloud) kopplo.after(30, again) end
again = poll{who = "Adax", denied = "Adax refuses the login", ask = cloud, url = site .. "/rest/v1/content/?withEnergy=1", use = function(d)
  if type(d.rooms) ~= "table" then return "not understood" end
  local energy = {}
  for _, x in ipairs(type(d.devices) == "table" and d.devices or {}) do if x.roomId and tonumber(x.energyWh) then energy[x.roomId] = (energy[x.roomId] or 0) + x.energyWh end end
  for _, r in ipairs(d.rooms) do
    if r.id then
      local id = math.floor(r.id)
      local k, about, name = "r" .. id .. "_", {id = "r" .. id, name = r.name}, tostring(r.name)
      if r.temperature then show(k .. "temperature", r.temperature / 100, {name = "Temperature", unit = "°C", class = "temperature", device = about}) end
      if energy[r.id] then show(k .. "energy", math.floor(energy[r.id] + 0.5) / 1000, {name = "Energy", unit = "kWh", class = "energy", device = about}) end
      local on, now = r.heatingEnabled == true, r.targetTemperature and r.targetTemperature / 100
      show(k .. "on", on, {name = "Heating", type = "switch", device = about, on_set = function(v)
        set(id, v and {heatingEnabled = true, targetTemperature = tostring(math.floor((now or 20) * 100 + 0.5))} or {heatingEnabled = false}, name .. ", heating")
      end})
      if now then show(k .. "set", now, {name = "Set temperature", unit = "°C", class = "temperature", type = "number", min = 5, max = 35, step = 1, device = about, on_set = function(v) set(id, {heatingEnabled = true, targetTemperature = tostring(math.floor(v * 100 + 0.5))}, name .. ", set temperature") end}) end
    end
  end
end}
