--@use wire
--@use media
local d, w, names, ids = {}, nil, {}, {}
local function say(path, params) return '{"path":"' .. path .. '","params":' .. kopplo.json_encode(params) .. '}' end
local function tell(what, v, name)
  local function go(path, p) order_line(w, say(path, p), name) end
  if what == "on" then go("/system/power", {power = v and "ON" or "NETWORK"})
  elseif what == "volume" then go("/zone/state", {zone = "ZONE1", volume_percent = math.floor(v)})
  elseif what == "mute" then go("/zone/state", {zone = "ZONE1", mute = v})
  elseif what == "source" then go("/zone/state", {zone = "ZONE1", source = ids[v]})
  elseif what == "next" then go("/zone/play_control", {match = "none", zone = "ZONE1", skip_track = 1})
  elseif what == "previous" then go("/zone/play_control", {match = "none", zone = "ZONE1", skip_track = -1})
  else go("/zone/play_control", {match = "none", zone = "ZONE1", action = what}) end
end
local STATE = {play = "Playing", pause = "Paused", buffering = "Playing", connecting = "Playing"}
local function draw()
  local z, p = d["/zone/state"], d["/zone/play_state"] or {}
  if not z then return end
  local m, list, now = type(p.metadata) == "table" and p.metadata or {}, {}, nil
  for i, s in ipairs(names) do list[i] = s.name if s.id == z.source then now = s.name end end
  player({on = z.power, volume = z.volume_percent, mute = z.mute, state = z.power and (STATE[p.state] or "Idle") or "Off", source = now, sources = list,
    title = m.title or m.station or m.name or "", artist = m.artist or "", album = m.album or "", can = {"play", "pause", "stop", "next", "previous"}, tell = tell})
end
w = wire{who = "The player", host = trim(kopplo.setting("address")), port = 80, websocket = "/smoip", open = function()
  w.send(say("/system/sources", {}))
  for _, x in ipairs{"/zone/state", "/zone/play_state"} do w.send(say(x, {update = 1})) end                -- it tells every change after this
end, ask = function() w.send(say("/zone/state", {})) end, hear = function(s)
  local x = kopplo.json_decode(s)
  if type(x) ~= "table" or not x.path then return false end
  local data = type(x.params) == "table" and x.params.data
  if x.result and x.result ~= 200 or type(data) ~= "table" then return end
  if x.path == "/system/sources" then
    names, ids = {}, {}
    for _, i in ipairs(type(data.sources) == "table" and data.sources or {}) do
      if i.id and i.name and i.ui_selectable ~= false and not ids[i.name] then names[#names + 1], ids[i.name] = i, i.id end
    end
  else
    d[x.path] = d[x.path] or {}
    for k, v in pairs(data) do d[x.path][k] = v end
  end
  draw()
end}
