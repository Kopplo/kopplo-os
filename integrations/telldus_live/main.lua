--@use web
local BASE = "https://pa-api.telldus.com/json/"
local function setting(k) return trim(kopplo.setting(k)) end
local function safe(s) return (tostring(s):gsub("[^%w%-._~]", function(c) return string.format("%%%02X", c:byte()) end)) end
-- Every question is signed, as OAuth 1.0a wants it.
local function signed(path, params)
  local all, names = {oauth_consumer_key = setting("public_key"), oauth_token = setting("token"), oauth_signature_method = "HMAC-SHA1", oauth_version = "1.0",
    oauth_timestamp = kopplo.now(), oauth_nonce = kopplo.base64(kopplo.random(12)):gsub("%W", "x")}, {}
  local query = {}
  for k, v in pairs(params) do all[k] = v query[#query + 1] = safe(k) .. "=" .. safe(v) end
  for k in pairs(all) do names[#names + 1] = k end
  table.sort(names)
  table.sort(query)
  local parts, head = {}, {}
  for _, k in ipairs(names) do parts[#parts + 1] = safe(k) .. "=" .. safe(all[k]) end
  local text = "GET&" .. safe(BASE .. path) .. "&" .. safe(table.concat(parts, "&"))
  all.oauth_signature = kopplo.base64(kopplo.hash("sha1", text, safe(setting("private_key")) .. "&" .. safe(setting("token_secret"))))
  for k, v in pairs(all) do if k:sub(1, 6) == "oauth_" then head[#head + 1] = k .. '="' .. safe(v) .. '"' end end
  return {url = BASE .. path .. "?" .. table.concat(query, "&"), headers = {Authorization = "OAuth " .. table.concat(head, ", ")}, max_body = 131072}
end
local again
local function tell(path, params, name)
  request(signed(path, params), function(d, res)
    if not d or d.error then kopplo.log("The device did not accept the change", name, d and d.error or res.error or "HTTP " .. res.status) end
    kopplo.after(3, again)
  end)
end
local function whole(x) return math.tointeger(tonumber(x)) end
-- 1 on, 2 off, 16 dim
again = poll{who = "Telldus Live", denied = "The login is wrong", request = function() return signed("devices/list", {supportedMethods = 19}) end, use = function(d)
  if type(d.device) ~= "table" then return d.error or "not understood" end
  for _, x in ipairs(d.device) do
    local id, can, state = whole(x.id), whole(x.methods) or 0, whole(x.state)
    if id and x.type ~= "group" and can & 3 == 3 then
      local key, device = "d" .. id, {id = "d" .. id, name = x.name}
      show(key, state == 1 or state == 16, {name = "On", type = "switch", device = device, on_set = function(v) tell(v and "device/turnOn" or "device/turnOff", {id = id}, x.name) end})
      if can & 16 > 0 then
        show(key .. "_level", state == 2 and 0 or state == 1 and 100 or math.floor((tonumber(x.statevalue) or 0) / 2.55 + 0.5), {name = "Brightness", unit = "%", type = "number", min = 0, max = 100, step = 1, device = device,
          on_set = function(v) tell("device/dim", {id = id, level = math.floor(v * 2.55 + 0.5)}, x.name) end})
      end
    end
  end
end}
local KINDS = {temp = {"temperature", "Temperature", "°C", "temperature"}, humidity = {"humidity", "Humidity", "%", "humidity"}, wgust = {"gust", "Gusts", "m/s", "wind_speed"}, wavg = {"wind", "Wind", "m/s", "wind_speed"}, rtot = {"rain", "Rain", "mm", "precipitation"},
  watt = {"power", "Power", "W", "power"}, lum = {"light", "Light", "lx", "illuminance"}, ["watt:2"] = {"power", "Power", "W", "power"}, ["watt:0"] = {"energy", "Energy", "kWh", "energy"}}
poll{who = "Telldus Live", first = 4, every = math.max(option("interval") or 120, 300), denied = "The login is wrong", keys = {}, request = function() return signed("sensors/list", {includeValues = 1, includeScale = 1}) end, use = function(d)
  if type(d.sensor) ~= "table" then return d.error or "not understood" end
  for _, x in ipairs(d.sensor) do
    local id = whole(x.id)
    if id and x.name and type(x.data) == "table" then
      local seen = {}
      for _, v in ipairs(x.data) do
        local k = KINDS[tostring(v.name) .. ":" .. tostring(v.scale)] or KINDS[v.name]
        if k and not seen[k[1]] then
          seen[k[1]] = true
          show("s" .. id .. "_" .. k[1], tonumber(v.value), {name = k[2], unit = k[3], class = k[4], device = {id = "s" .. id, name = x.name}})
        end
      end
    end
  end
end}
