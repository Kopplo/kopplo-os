--@use xml
--@use several
--@use media
local host = "http://" .. trim(kopplo.setting("address"))
host = host .. ":11000"
local again
local STATE = {play = "Playing", stream = "Playing", connecting = "Playing", pause = "Paused", stop = "Idle"}
local DO = {play = "/Play", pause = "/Pause", stop = "/Stop", next = "/Skip", previous = "/Back"}
again = poll{who = "The player", ask = several(plain), request = function() return {list = {{url = host .. "/Status"}, {url = host .. "/Presets"}}} end, use = function(d)
  local s = d[1].s
  local volume = tonumber(tag(s, "volume"))
  if not volume then return "not understood" end
  local function send(path, name) order({url = host .. path}, name, again, plain) end
  player{state = STATE[tag(s, "state") or ""] or "Idle", volume = volume >= 0 and volume or nil, mute = tag(s, "mute") == "1", title = tag(s, "title1") or tag(s, "name") or "", artist = tag(s, "artist") or tag(s, "title2") or "", album = tag(s, "album") or tag(s, "title3") or "", source = tag(s, "service"),
    can = {"play", "pause", "stop", "next", "previous"}, tell = function(what, v, name)
      if what == "volume" then send("/Volume?level=" .. math.floor(v), name) elseif what == "mute" then send("/Volume?mute=" .. (v and 1 or 0), name) else send(DO[what], name) end
    end}
  local names, ids = {}, {}
  for a in (d[2].s or ""):gmatch("<preset%s([^>]*)>") do
    local id, n = attr(a, "id"), attr(a, "name")
    if id and n then
      if ids[n] then n = n .. " " .. id end
      names[#names + 1], ids[n] = n, id
    end
  end
  if #names > 0 then
    table.insert(names, 1, "None")
    show("preset", "None", {name = "Play a preset", type = "select", options = names, on_set = function(v) if ids[v] then send("/Preset?id=" .. ids[v], "Preset") end end})
  end
end}
