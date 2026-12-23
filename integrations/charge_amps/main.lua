--@use session
local BASE = "https://eapi.charge.space/api/v5/"
local cloud = session{headers = {apiKey = trim(kopplo.setting("api_key"))},
  sign_in = function() return {url = BASE .. "auth/login", headers = {apiKey = trim(kopplo.setting("api_key"))}, json = {email = trim(kopplo.setting("user")), password = kopplo.setting("password")}} end,
  use = function(d) return d.token, 3600 end}
local points = {}
-- Each charger is asked by itself, so that one that is away does not hold up the other.
local function charger(id, name, model)
  local url, settings, again = BASE .. "chargepoints/" .. id, {}, nil
  local device = {id = key_of(id), name = name, model = model}
  local function change(n, key, value, what)
    local s = settings[n]
    if not s then return kopplo.log("The device did not accept the change", what, "its settings are not known yet") end
    local copy = {}
    for k, v in pairs(s) do copy[k] = v end
    copy[key] = value
    order({url = url .. "/connectors/" .. n .. "/settings", method = "PUT", json = copy}, what, function() settings[n] = nil again() end, cloud)
  end
  local function outlet(c, many)
    local n = c.connectorId
    local p, t = key_of(id) .. "_" .. n .. "_", many and " " .. n or ""
    show(p .. "status", c.status, {name = "Status" .. t, device = device})
    show(p .. "session", c.totalConsumptionKwh, {name = "Energy this time" .. t, unit = "kWh", class = "energy", device = device})
    local w
    for _, m in ipairs(type(c.measurements) == "table" and c.measurements or {}) do w = (w or 0) + (m.current or 0) * (m.voltage or 0) end
    show(p .. "power", c.status == "Charging" and w and math.floor(w + 0.5) or 0, {name = "Charging power" .. t, unit = "W", class = "power", device = device})
    if settings[n] and settings[n].round < 10 then settings[n].round = settings[n].round + 1 return end
    cloud({url = url .. "/connectors/" .. n .. "/settings"}, function(s)
      if not s then return end
      settings[n] = setmetatable(s, nil)
      show(p .. "mode", s.mode, {name = "Mode" .. t, type = "select", options = {"On", "Off", "Schedule"}, device = device, on_set = function(v) change(n, "mode", v, "Mode") end})
      show(p .. "limit", s.maxCurrent, {name = "Highest current" .. t, unit = "A", class = "current", type = "number", min = 6, max = 32, step = 1, device = device, on_set = function(v) change(n, "maxCurrent", v, "Highest current") end})
      show(p .. "lock", s.cableLock, {name = "Lock the cable" .. t, type = "switch", device = device, on_set = function(v) change(n, "cableLock", v, "Lock the cable") end})
      s.round = 0
    end)
  end
  again = poll{who = "Charge Amps", ask = cloud, url = url .. "/status", first = 0.2, use = function(d)
    local list = d.connectorStatuses
    if type(list) ~= "table" or #list == 0 then return "not understood" end
    for _, c in ipairs(list) do outlet(c, #list > 1) end
  end}
end
poll{who = "Charge Amps", ask = cloud, every = 3600, url = BASE .. "chargepoints/owned", keys = {}, denied = "Charge Amps refuses the login. Check the e-mail, the password and the API key", use = function(d)
  if #d == 0 then return "no charger on this account" end
  for _, c in ipairs(d) do if type(c.id) == "string" and not points[c.id] then points[c.id] = true charger(c.id, c.name or "Charger", c.type) end end
end}
