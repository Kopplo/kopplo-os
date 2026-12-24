--@use web
local host = "http://" .. trim(kopplo.setting("address"))
-- Tapo locks all it says with keys that both sides make from the account and from two random numbers (KLAP).
local sha = function(s) return kopplo.hash("sha256", s) end
local auth = sha(kopplo.hash("sha1", trim(kopplo.setting("user"))) .. kopplo.hash("sha1", kopplo.setting("password")))
local link, again
local function raw(path, body, done, cookie)
  kopplo.http({url = host .. "/app/" .. path, method = "POST", body = body, headers = {["Content-Type"] = "application/octet-stream", Cookie = cookie}, timeout = 8, max_body = 65536, keep = {"set-cookie"}}, done)
end
local function shake(done)
  local mine = kopplo.random(16)
  raw("handshake1", mine, function(res)
    if res.status ~= 200 or #res.body ~= 48 then return done(res.status == 200 and {status = 502} or res) end
    local theirs = res.body:sub(1, 16)
    if res.body:sub(17) ~= sha(mine .. theirs .. auth) then return done{status = 401} end
    local cookie = tostring((res.headers or {})["set-cookie"] or ""):match("TP_SESSIONID=[^;]+")
    raw("handshake2", sha(theirs .. mine .. auth), function(r)
      if r.status ~= 200 then return done(r) end
      local seeds = mine .. theirs .. auth
      local iv = sha("iv" .. seeds)
      link = {key = sha("lsk" .. seeds):sub(1, 16), iv = iv:sub(1, 12), number = string.unpack(">i4", iv, 29), sign = sha("ldk" .. seeds):sub(1, 28), cookie = cookie}
      done(nil)
    end, cookie)
  end)
end
-- Only one question at a time: each is numbered.
local line, busy = {}, false
local function go()
  local q = table.remove(line, 1)
  if not q then busy = false return end
  busy = true
  local function finish(d, res) q.done(d, res) go() end
  local function ask(second)
    local l = link
    l.number = l.number + 1
    if l.number > 0x7FFFFFFF then l.number = -0x80000000 end
    local n = string.pack(">i4", l.number)
    local x = kopplo.aes({mode = "cbc", key = l.key, iv = l.iv .. n, pad = true}, kopplo.json_encode(q.json))
    raw("request?seq=" .. math.floor(l.number), sha(l.sign .. n .. x) .. x, function(res)
      if res.status ~= 200 then
        link = nil
        if not second and res.status ~= 0 then return shake(function(bad) if bad then finish(nil, bad) else ask(true) end end) end
        return finish(nil, res.status == 403 and {status = 502} or res)
      end
      local s = #res.body > 32 and (#res.body - 32) % 16 == 0 and kopplo.aes({mode = "cbc", key = l.key, iv = l.iv .. n, pad = true, open = true}, res.body:sub(33))
      local d = s and kopplo.json_decode(s)
      if type(d) ~= "table" then link = nil d = nil end
      if d and d.error_code ~= 0 then res, d = {status = 502, error = "error " .. tostring(d.error_code)}, nil end
      finish(d, res)
    end, l.cookie)
  end
  if link then return ask() end
  shake(function(bad) if bad then finish(nil, bad) else ask() end end)
end
local function ask(r, done) line[#line + 1] = {json = r.json, done = done} if not busy then go() end end
local function set(child, params, name)
  local q = {method = "set_device_info", params = params}
  if child then q = {method = "control_child", params = {device_id = child, requestData = q}} end
  order({json = q}, name, again, ask)
end
local function name_of(x) local s = type(x.nickname) == "string" and kopplo.base64(x.nickname, true) return s and s ~= "" and s or x.model or "Tapo" end
local numbers = {}
local function thing(x, child, count)
  local k, about = "", nil
  if child then
    -- The numbers of the parts are long, so each gets a short one of its own.
    local id = child:sub(-6):lower():gsub("%W", "_")
    k, about = "c" .. id .. "_", {id = id, name = name_of(x), model = x.model}
  end
  local function put(key, value, more) more.device = about show(k .. key, value, more) end
  local function switch(key, field, name) if type(x[field]) == "boolean" then put(key, x[field], {name = name, type = "switch", on_set = function(v) set(child, {[field] = v}, name) end}) end end
  switch("on", "device_on", "On")
  if x.brightness then put("brightness", x.brightness, {name = "Brightness", unit = "%", type = "number", min = 1, max = 100, step = 1, on_set = function(v) set(child, {brightness = math.floor(v)}, "Brightness") end}) end
  if type(x.color_temp_range) == "table" and x.color_temp_range[2] and x.color_temp then
    local lo, hi = x.color_temp_range[1], x.color_temp_range[2]
    if hi > lo then put("temperature_of_light", x.color_temp > 0 and x.color_temp or lo, {name = "Colour temperature", unit = "K", type = "number", min = lo, max = hi, step = 100, on_set = function(v) set(child, {color_temp = math.floor(v)}, "Colour temperature") end}) end
  end
  if x.hue then
    put("colour", x.hue, {name = "Colour", unit = "°", type = "number", min = 0, max = 359, step = 1, on_set = function(v) set(child, {hue = math.floor(v), saturation = (x.saturation or 0) > 0 and x.saturation or 100, color_temp = 0}, "Colour") end})
    put("saturation", x.saturation, {name = "Strength of the colour", unit = "%", type = "number", min = 0, max = 100, step = 1, on_set = function(v) set(child, {saturation = math.floor(v), hue = x.hue, color_temp = 0}, "Strength of the colour") end})
  end
  if x.current_temp and x.current_temp > -100 then put("temperature", x.temp_unit == "fahrenheit" and math.floor((x.current_temp - 32) / 0.18 + 0.5) / 10 or x.current_temp, {name = "Temperature", unit = "°C", class = "temperature"}) end
  if x.current_humidity and x.current_humidity >= 0 then put("humidity", x.current_humidity, {name = "Humidity", unit = "%", class = "humidity"}) end
  if x.target_temp then put("set", x.target_temp, {name = "Set temperature", unit = "°C", class = "temperature", type = "number", min = x.min_control_temp or 5, max = x.max_control_temp or 30, step = 0.5, on_set = function(v) set(child, {target_temp = v}, "Set temperature") end}) end
  if type(x.open) == "boolean" then put("open", x.open, {name = "Open", type = "binary_sensor", class = "opening"}) end
  if type(x.detected) == "boolean" then put("motion", x.detected, {name = "Motion", type = "binary_sensor", class = "motion"}) end
  if x.water_leak_status then put("leak", x.water_leak_status ~= "normal", {name = "Leak", type = "binary_sensor", class = "moisture"}) end
  if x.battery_percentage then put("battery", x.battery_percentage, {name = "Battery", unit = "%", class = "battery"}) end
  if type(x.at_low_battery) == "boolean" then put("battery_low", x.at_low_battery, {name = "Battery low", type = "binary_sensor", class = "battery"}) end
  if x.overheated ~= nil or x.overheat_status then put("overheated", x.overheated == true or (x.overheat_status or "normal") ~= "normal", {name = "Too hot", type = "binary_sensor", class = "problem"}) end
  if x.rssi then put("signal", x.rssi, {name = "Signal", unit = "dBm", class = "signal_strength"}) end
end
again = poll{who = "The device", denied = "The device refuses the login. Look at the e-mail, with large and small letters, and the password", ask = ask, request = function()
  return {json = {method = "multipleRequest", params = {requests = {{method = "get_device_info"}, {method = "get_energy_usage"}, {method = "get_child_device_list", params = {start_index = 0}}}}}}
end, use = function(d)
  local got = {}
  for _, r in ipairs(pick(d, "result.responses") or {}) do if r.error_code == 0 and type(r.result) == "table" then got[r.method or ""] = r.result end end
  if not got.get_device_info then return "not understood" end
  thing(got.get_device_info)
  local e = got.get_energy_usage
  if e then
    if e.current_power then show("power", e.current_power / 1000, {name = "Power", unit = "W", class = "power"}) end
    if e.today_energy then show("energy_today", e.today_energy / 1000, {name = "Energy today", unit = "kWh", class = "energy"}) end
    if e.month_energy then show("energy_month", e.month_energy / 1000, {name = "Energy this month", unit = "kWh", class = "energy"}) end
  end
  for _, x in ipairs(pick(got, "get_child_device_list.child_device_list") or {}) do if type(x.device_id) == "string" then thing(x, x.device_id) end end
end}
