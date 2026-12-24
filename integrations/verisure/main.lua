--@use web
local bases = {"https://automation01.verisure.com", "https://automation02.verisure.com"}
local jar, giid, state = kopplo.json_decode(kopplo.kept("cookies") or "") or {}, nil, "new"
local signed, wait_until, again = 0, 0, nil
local function remember(res)
  for line in ((res.headers or {})["set-cookie"] or ""):gmatch("[^\n]+") do
    local k, v = line:match("^%s*([^=;]+)=([^;]*)")
    if k then jar[k] = v ~= "" and v or nil end
  end
  local text = kopplo.json_encode(jar)
  if #text < 3900 and text ~= kopplo.kept("cookies") then kopplo.keep("cookies", text) end
end
local function call(r, done, only, second)
  local h, c = {APPLICATION_ID = "PS_PYTHON", Accept = "application/json"}, {}
  for k, v in pairs(jar) do if not only or only(k) then c[#c + 1] = k .. "=" .. v end end
  table.sort(c)
  if c[1] then h.Cookie = table.concat(c, "; ") end
  for k, v in pairs(r.headers or {}) do h[k] = v end
  request({url = bases[1] .. r.path, method = r.method or "POST", headers = h, json = r.json, keep = {"set-cookie"}, max_body = 131072}, function(d, res)
    -- Verisure has two servers, and one of them can be away.
    if not second and (res.status >= 500 or (res.body or ""):find("SYS_00004", 1, true)) then
      bases[1], bases[2] = bases[2], bases[1]
      return call(r, done, only, true)
    end
    if res.status >= 200 and res.status < 300 then remember(res) end
    done(d, res)
  end)
end
local function rest(done, res)
  wait_until = (kopplo.now() or 0) + 900
  done(nil, res)
end
local login = {Authorization = "Basic " .. kopplo.base64(trim(kopplo.setting("user")) .. ":" .. kopplo.setting("password"))}
local function sign_in(done)
  call({path = "/auth/login", headers = login}, function(d, res)
    if res.status == 0 or res.status >= 500 then return done(nil, res) end
    if res.status < 200 or res.status > 299 then return rest(done, res) end
    if (res.body or ""):find("stepUpToken", 1, true) then
      state = "code"
      kopplo.entity{key = "sms", name = "Code from Verisure", type = "text", on_set = function(text)
        text = text:gsub("%s", "")
        if text == "" or state ~= "code" then return end
        call({path = "/auth/mfa/validate", json = {token = text}}, function(_, x)
          if x.status ~= 200 then return kopplo.status("Verisure did not accept the code. Write it again") end
          call({path = "/auth/trust"}, function()
            state, signed = "in", kopplo.now() or 0
            kopplo.update("sms", "")
            kopplo.status()
            kopplo.after(1, again)
          end)
        end)
      end}
      kopplo.update("sms", "")
      call({path = "/auth/mfa?type=phone"}, function() kopplo.status("Verisure has sent a code to your phone. Write it in Code from Verisure") end)
      return done(nil, {status = 0, error = "waits for the code"})
    end
    state, signed = "in", kopplo.now() or 0
    done(true)
  end, function(k) return k:find("vs-trust", 1, true) end)
end
local function ready(done)
  local now = kopplo.now() or 0
  if now < wait_until then return done(nil, {status = 0, error = "waits before the next login"}) end
  if state == "in" and now - signed < 600 then return done(true) end
  if state == "new" and not next(jar) then return sign_in(done) end
  call({path = "/auth/token", method = "GET"}, function(_, res)
    if res.status == 200 then state, signed = "in", now return done(true) end
    if res.status == 0 or res.status >= 500 then return done(nil, res) end
    if res.status == 429 then return rest(done, res) end
    sign_in(done)
  end, function(k) return k == "vid" or k == "vs-refresh" end)
end
local function ask(r, done)
  if state == "code" then return end
  ready(function(ok, res)
    if not ok then return done(nil, res) end
    call({path = "/graphql", json = r}, function(d, x)
      if x.status == 401 then state = "old" end
      done(d, x)
    end)
  end)
end
local function op(name, args, fields, vars)
  vars = vars or {}
  vars.giid = giid
  return {operationName = name, variables = vars, query = args .. fields}
end
local function look(name, fields) return op(name, "query " .. name .. "($giid: String!) ", "{ installation(giid: $giid) { " .. fields .. " } }") end
local LOOKS = {
  {"ArmState", "armState { statusType date name changedVia }"}, {"Broadband", "broadband { isBroadbandConnected }"},
  {"Climate", "climates { device { deviceLabel area gui { label } } humidityEnabled humidityValue temperatureValue }"}, {"DoorWindow", "doorWindows { device { deviceLabel } area state }"},
  {"SmartLock", "smartLocks { lockStatus doorState device { deviceLabel area } }"}, {"SmartPlug", "smartplugs { device { deviceLabel area } currentState }"}}
local function change(name, args, fields, vars, what)
  ask({op(name, args, fields, vars)}, function(d, res)
    if not d or pick(d, "1.errors") then kopplo.log("Verisure did not accept the change", what, res.error or "HTTP " .. res.status) end
    kopplo.after(5, again)
  end)
end
local function code(what)
  local c = trim(option("code") or "")
  if c == "" then kopplo.log("Write your code in the settings of this integration to change this", what) return nil end
  return c
end
local MODE = {DISARMED = "Off", ARMED_HOME = "Home", ARMED_AWAY = "Away", PENDING = "Changing"}
local function arm(v)
  if v == "Off" and not option("allow_disarm") then return kopplo.log("Switching off the alarm is not allowed in the settings of this integration") end
  local c = code("Alarm")
  if not c then return end
  if v == "Off" then change("disarm", "mutation disarm($giid: String!, $code: String!) ", "{ armStateDisarm(giid: $giid, code: $code) }", {code = c}, "Alarm")
  else
    local n = v == "Home" and "Home" or "Away"
    change("arm" .. n, "mutation arm" .. n .. "($giid: String!, $code: String!, $forceArm: Boolean) ", "{ armStateArm" .. n .. "(giid: $giid, code: $code, forceArm: $forceArm) }", {code = c, forceArm = false}, "Alarm")
  end
end
local function id(label) return tostring(label or ""):lower():gsub("[^%w]", "_"):sub(-20) end
again = poll{who = "Verisure", denied = "Verisure refuses the login", ask = ask, request = function()
  if not giid then return {{operationName = "fetchAllInstallations", variables = {email = trim(kopplo.setting("user"))}, query = "query fetchAllInstallations($email: String!) { account(email: $email) { installations { giid alias } } }"}} end
  local list = {}
  for i, q in ipairs(LOOKS) do list[i] = look(q[1], q[2]) end
  return list
end, use = function(d)
  if not giid then
    giid = pick(d, "1.data.account.installations.1.giid") or pick(d, "data.account.installations.1.giid")
    if not giid then return "no home in this account" end
    kopplo.after(1, again)
    return
  end
  local all = {}
  for _, x in ipairs(d) do for k, v in pairs(pick(x, "data.installation") or {}) do all[k] = v end end
  if type(all.armState) ~= "table" then return pick(d, "1.errors.1.message") or "not understood" end
  show("alarm", MODE[all.armState.statusType], {name = "Alarm", type = "select", options = {"Off", "Home", "Away", "Changing"}, on_set = arm})
  show("changed_by", all.armState.name or all.armState.changedVia, {name = "Changed by"})
  show("online", pick(all, "broadband.isBroadbandConnected"), {name = "Connected", type = "binary_sensor", class = "connectivity"})
  local function list(x) return type(x) == "table" and x or {} end
  for i, x in ipairs(list(all.climates)) do
    if i > 30 then break end
    local k, dev = "c_" .. id(pick(x, "device.deviceLabel")), nil
    dev = {id = k, name = pick(x, "device.area") or "Climate", model = pick(x, "device.gui.label")}
    show(k .. "_t", x.temperatureValue, {name = "Temperature", unit = "°C", class = "temperature", device = dev})
    if x.humidityEnabled then show(k .. "_h", x.humidityValue, {name = "Humidity", unit = "%", class = "humidity", device = dev}) end
  end
  for i, x in ipairs(list(all.doorWindows)) do
    if i > 40 then break end
    show("d_" .. id(pick(x, "device.deviceLabel")), x.state == "OPEN", {name = x.area or "Door", type = "binary_sensor", class = "opening"})
  end
  for i, x in ipairs(list(all.smartLocks)) do
    if i > 10 then break end
    local label = pick(x, "device.deviceLabel")
    local k, area = "l_" .. id(label), pick(x, "device.area") or "Lock"
    show(k, x.lockStatus == "LOCKED", {name = area .. " locked", type = "switch", class = "lock", on_set = function(on)
      if not on and not option("allow_unlock") then return kopplo.log("Unlocking is not allowed in the settings of this integration") end
      local c, n = code(area), on and "DoorLock" or "DoorUnlock"
      if c then change(n, "mutation " .. n .. "($giid: String!, $deviceLabel: String!, $input: LockDoorInput!) ", "{ " .. n .. "(giid: $giid, deviceLabel: $deviceLabel, input: $input) }", {deviceLabel = label, input = {code = c}}, area) end
    end})
  end
  for i, x in ipairs(list(all.smartplugs)) do
    if i > 30 then break end
    local label, area = pick(x, "device.deviceLabel"), pick(x, "device.area") or "Plug"
    show("p_" .. id(label), x.currentState == "ON", {name = area, type = "switch", class = "outlet", on_set = function(on)
      change("UpdateState", "mutation UpdateState($giid: String!, $deviceLabel: String!, $state: Boolean!) ", "{ SmartPlugSetState(giid: $giid, input: [{deviceLabel: $deviceLabel, state: $state}]) }", {deviceLabel = label, state = on}, area)
    end})
  end
end}
