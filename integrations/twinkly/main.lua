--@use session
local host = "http://" .. trim(kopplo.setting("address"))
local base = host .. "/xled/v1/"
-- The lights give a token, which counts first when it has been shown to them once.
local token, info, movies, again = nil, nil, nil, nil
local function login(done)
  request({url = base .. "login", json = {challenge = "Uswkc0TgJDmwl5jrsyaYSwY8fqeLJ1ihBLAwYcuADEo="}}, function(d, res)
    local t = d and d.authentication_token
    if not t then return done(nil, res) end
    request({url = base .. "verify", method = "POST", headers = {["X-Auth-Token"] = t}, json = {["challenge-response"] = d["challenge-response"]}}, function(_, r) token = r.status == 200 and t or nil done(token, r) end)
  end)
end
local function ask(r, done, second)
  local function go()
    r.headers = {["X-Auth-Token"] = token}
    request(r, function(d, res)
      if res.status == 401 and not second then token = nil return ask(r, done, true) end
      done(d, res)
    end)
  end
  if token then return go() end
  login(function(t, res) if t then go() else done(nil, res.status == 200 and {status = 502} or res) end end)
end
local function send(list, name)
  local r = table.remove(list, 1)
  if not r then return kopplo.after(1, again) end
  ask({url = base .. r[1], json = r[2]}, function(_, res)
    if res.status ~= 200 then kopplo.log("The device did not accept the change", name, res.error or "HTTP " .. res.status) return again() end
    send(list, name)
  end)
end
local mode, bright, colour, last
local steps = {"led/mode", "led/out/brightness", "led/color", "movies/current"}
again = poll{who = "The lights", ask = function(r, done)
  -- Four short questions one after another.
  local d = {}
  local function next_one(i)
    local s = steps[i]
    if not s then return done(d, {status = 200}) end
    ask({url = base .. s}, function(x, res)
      if not x and i == 1 then return done(nil, res) end
      d[i] = x or {}
      next_one(i + 1)
    end)
  end
  if info then return next_one(1) end
  ask({url = base .. "gestalt"}, function(x, res)
    if not x or not x.led_profile then return done(nil, res) end
    info = x
    ask({url = base .. "movies"}, function(m) movies = m and type(m.movies) == "table" and m.movies or {} next_one(1) end)
  end)
end, request = function() return {} end, use = function(d)
  mode = d[1].mode
  if type(mode) ~= "string" then return "not understood" end
  if mode ~= "off" then last = mode end
  show("on", mode ~= "off", {name = "On", type = "switch", on_set = function(v) send({{"led/mode", {mode = v and (last or "movie") or "off"}}}, "On") end})
  bright = d[2].mode == "disabled" and 100 or tonumber(d[2].value)
  show("brightness", bright, {name = "Brightness", unit = "%", type = "number", min = 1, max = 100, step = 1, on_set = function(v) send({{"led/out/brightness", {mode = "enabled", type = "A", value = math.floor(v)}}}, "Brightness") end})
  if d[3].hue and info.led_profile ~= "AWW" then
    colour = d[3]
    show("colour", colour.hue, {name = "Colour", unit = "°", type = "number", min = 0, max = 359, step = 1, on_set = function(v) send({{"led/color", {hue = math.floor(v), saturation = 255, value = 255}}, {"led/mode", {mode = "color"}}}, "Colour") end})
  end
  if #movies > 0 then
    local names, now = {"None"}, "None"
    for i, m in ipairs(movies) do names[i + 1] = tostring(m.name) if mode == "movie" and m.id == d[4].id then now = names[i + 1] end end
    show("effect", now, {name = "Effect", type = "select", options = names, on_set = function(v)
      if v == "None" then return send({{"led/mode", {mode = "color"}}}, "Effect") end
      for _, m in ipairs(movies) do if m.name == v then return send({{"movies/current", {id = m.id}}, {"led/mode", {mode = "movie"}}}, "Effect") end end
    end})
  end
end}
