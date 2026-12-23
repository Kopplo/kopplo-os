--@use web
local host = "https://" .. trim(kopplo.setting("address"))
-- The gateway wants a token that Enphase's cloud gives to the owner. It is good for a year and kept, so the cloud is asked very seldom.
local token, ends, busy, not_before = kopplo.kept("token"), tonumber(kopplo.kept("ends") or 0) or 0, false, 0
local function encode(s) return (s:gsub("[^%w%-_.~]", function(c) return string.format("%%%02X", c:byte()) end)) end
local function sign_in(line, done)
  local now = kopplo.now()
  if busy or not now or now < not_before then return end
  busy, not_before = true, now + 900
  local user, serial = trim(kopplo.setting("user")), trim(kopplo.setting("serial"))
  request({url = "https://enlighten.enphaseenergy.com/login/login.json", headers = {["Content-Type"] = "application/x-www-form-urlencoded"},
    body = "user%5Bemail%5D=" .. encode(user) .. "&user%5Bpassword%5D=" .. encode(kopplo.setting("password"))}, function(d, res)
    if not d or not d.session_id then
      busy = false
      if res.status == 0 or res.status >= 500 then not_before = now + 60 return line.failed("Enphase does not answer: %s", res.error or "HTTP " .. res.status) end
      return line.now("Enphase refuses the login")
    end
    kopplo.http({url = "https://entrez.enphaseenergy.com/tokens", method = "POST", headers = {["Content-Type"] = "application/json"}, body = kopplo.json_encode({session_id = d.session_id, serial_num = serial, username = user})}, function(x)
      busy = false
      if x.status ~= 200 or not x.body:match("^[%w%-_=]+%.[%w%-_=]+%.[%w%-_=]+$") then return line.now("Enphase gives no token. Check the serial number") end
      token, ends = x.body, now + 180 * 86400
      kopplo.keep("token", token) kopplo.keep("ends", tostring(ends))
      done()
    end)
  end)
end
local line, again = contact(), nil
local function find(list, key, what)
  for _, x in ipairs(type(list) == "table" and list or {}) do if x[key] == what and (x.activeCount or 0) > 0 then return x end end
end
local function get(path)
  if not token or (kopplo.now() or 0) > ends then sign_in(line, function() again() end) return {skip = true} end
  return {url = host .. path, headers = {Authorization = "Bearer " .. token}, own_certificate = true}
end
again = poll{who = "The gateway", line = line, request = function() return get("/production.json?details=1") end, denied = "The gateway wants a new token", refused = function() token, not_before = nil, 0 end, use = function(d)
  if type(d.production) ~= "table" then return "not understood" end
  local made = find(d.production, "type", "eim") or find(d.production, "type", "inverters")
  if made then show_all(made, {{"wNow", "solar", "Solar power", "W", "power"}, {"whLifetime", "solar_total", "Solar energy in total", "kWh", "energy", 0.001}, {"whToday", "solar_today", "Solar energy today", "kWh", "energy", 0.001}}) end
  local used, net = find(d.consumption, "measurementType", "total-consumption"), find(d.consumption, "measurementType", "net-consumption")
  if used then show_all(used, {{"wNow", "house", "Power to the house", "W", "power"}, {"whLifetime", "used", "Energy used", "kWh", "energy", 0.001}, {"whToday", "used_today", "Energy used today", "kWh", "energy", 0.001}}) end
  if net then show_all(net, {{"wNow", "grid", "Power from the grid", "W", "power"}, {"rmsVoltage", "voltage", "Mains voltage", "V", "voltage"}}) end
end}
-- Only with batteries.
kopplo.every(60, function()
  local r = get("/ivp/ensemble/secctrl")
  if r.skip then return end
  request(r, function(d) if d and (tonumber(d.Enc_max_available_capacity) or 0) > 0 then show_all(d, {{"agg_soc", "battery", "Battery", "%", "battery"}, {"ENC_agg_avail_energy", "remaining", "Energy in the battery", "kWh", "energy_storage", 0.001}, {"configured_backup_soc", "reserve", "Reserve", "%", "battery"}}) end end)
end)
