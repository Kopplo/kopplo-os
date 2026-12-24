--@use web
local host = "http://" .. trim(kopplo.setting("address"))
local base, head = host .. "/v2/devices", {["BOND-Token"] = trim(kopplo.setting("token"))}
local list, again, denied
local function put(x, name, action, argument) order({url = base .. "/" .. x.id .. "/actions/" .. action, method = "PUT", headers = head, json = argument ~= nil and {argument = argument} or nil, body = argument == nil and "{}" or nil}, x.name .. ", " .. name, again) end
local function get(path, done) request({url = base .. path, headers = head}, done) end
-- Asks for the things one after another: which there are at first, then how each of them is.
local function ask(_, done)
  local out = {}
  local function state(i)
    local x = list[i]
    if not x then return done(out, {status = 200}) end
    get("/" .. x.id .. "/state", function(d, res) if not d then return done(nil, res) end out[i] = d state(i + 1) end)
  end
  if list then return state(1) end
  get("", function(d, res)
    if not d then return done(nil, res) end
    local ids, found = {}, {}
    for id, v in pairs(d) do if type(v) == "table" and id:sub(1, 1) ~= "_" then ids[#ids + 1] = id end end
    table.sort(ids)
    local function about(i)
      local id = ids[i]
      if not id then list = found return state(1) end
      get("/" .. id, function(x, r)
        if not x or type(x.actions) ~= "table" then return done(nil, x and {status = 502} or r) end
        local can = {}
        for _, a in ipairs(x.actions) do can[a] = true end
        found[i] = {id = id, name = x.name or "Bond", room = x.location, type = x.type, can = can}
        get("/" .. id .. "/properties", function(p) found[i].speeds = p and tonumber(p.max_speed) or 3 about(i + 1) end)
      end)
    end
    about(1)
  end)
end
again = poll{who = "The Bond", denied = "The Bond refuses the token", ask = ask, request = function() return {} end, use = function(d)
  for i, x in ipairs(list) do
    local s, can, k = d[i], x.can, "d" .. x.id:sub(-8):lower():gsub("%W", "_") .. "_"
    local about = {id = k:sub(1, -2), name = x.name, room = x.room}
    local function shown(key, value, more) if value ~= nil then more.device = about show(k .. key, value, more) end end
    local function button(key, name, action) if can[action] then shown(key, true, {name = name, type = "button", on_set = function() put(x, name, action) end}) end end
    if can.TurnOn and s.power then shown("on", s.power == 1, {name = "On", type = "switch", on_set = function(v) put(x, "On", v and "TurnOn" or "TurnOff") end}) end
    if can.SetSpeed and s.speed then shown("speed", s.speed, {name = "Speed", type = "number", min = 1, max = x.speeds, step = 1, on_set = function(v) put(x, "Speed", "SetSpeed", math.floor(v)) end}) end
    if can.SetDirection and s.direction then shown("direction", s.direction == 1 and "Forward" or "Reverse", {name = "Direction", type = "select", options = {"Forward", "Reverse"}, on_set = function(v) put(x, "Direction", "SetDirection", v == "Forward" and 1 or -1) end}) end
    if can.TurnLightOn and s.light then shown("light", s.light == 1, {name = "Lamp", type = "switch", on_set = function(v) put(x, "Lamp", v and "TurnLightOn" or "TurnLightOff") end}) end
    if can.SetBrightness and s.brightness then shown("brightness", s.brightness, {name = "Brightness", unit = "%", type = "number", min = 1, max = 100, step = 1, on_set = function(v) put(x, "Brightness", "SetBrightness", math.floor(v)) end}) end
    if can.SetFlame and s.flame then shown("flame", s.flame, {name = "Flame", unit = "%", type = "number", min = 1, max = 100, step = 1, on_set = function(v) put(x, "Flame", "SetFlame", math.floor(v)) end}) end
    -- Bond counts how far it is closed; here 100 is open, as in Home Assistant.
    if can.SetPosition and s.position then shown("position", 100 - s.position, {name = "Open", unit = "%", type = "number", min = 0, max = 100, step = 1, on_set = function(v) put(x, "Open", "SetPosition", math.floor(100 - v)) end})
    elseif s.open then shown("open", s.open == 1, {name = "Is open", type = "binary_sensor"}) end
    button("up", "Open", "Open") button("down", "Close", "Close") button("stop", "Stop", can.Hold and "Hold" or "Stop") button("preset", "Preset", "Preset")
  end
end}
