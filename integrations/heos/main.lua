--@use wire
--@use media
local w, players = nil, {}
local function say(s) w.send("heos://" .. s .. "\r\n") end
local STATE = {play = "Playing", pause = "Paused", stop = "Idle"}
local function fields(s) local t = {} for k, v in tostring(s or ""):gmatch("([%w_]+)=([^&]*)") do t[k] = v:gsub("%%(%x%x)", function(h) return string.char(tonumber(h, 16)) end) end return t end
local function draw(pid)
  local p = players[pid]
  if not p then return end
  player({state = p.state, volume = p.volume, mute = p.mute, title = p.title, artist = p.artist, album = p.album, can = {"play", "pause", "stop", "next", "previous"}, tell = function(what, v)
    if what == "volume" then say("player/set_volume?pid=" .. pid .. "&level=" .. math.floor(v))
    elseif what == "mute" then say("player/set_mute?pid=" .. pid .. "&state=" .. (v and "on" or "off"))
    elseif what == "next" or what == "previous" then say("player/play_" .. what .. "?pid=" .. pid)
    else say("player/set_play_state?pid=" .. pid .. "&state=" .. what) end
  end}, p.key, {id = p.key:sub(1, -2), name = p.name, model = p.model})
end
w = wire{who = "HEOS", host = trim(kopplo.setting("address")), port = 1255, lines = true, open = function() say("system/register_for_change_events?enable=on") end, ask = function() say("player/get_players") end, hear = function(s)
  local d = kopplo.json_decode(s)
  local h = type(d) == "table" and d.heos
  if type(h) ~= "table" then return false end
  local what, m = tostring(h.command), fields(h.message)
  local p = m.pid and players[m.pid]
  if what == "player/get_players" and type(d.payload) == "table" then
    for _, x in ipairs(d.payload) do
      local pid = string.format("%d", math.floor(x.pid or 0))
      players[pid] = players[pid] or {key = "p" .. pid:gsub("%-", "") .. "_"}
      players[pid].name, players[pid].model = x.name, x.model
      for _, q in ipairs{"get_play_state", "get_volume", "get_mute", "get_now_playing_media"} do say("player/" .. q .. "?pid=" .. pid) end
    end
  elseif what == "event/players_changed" then say("player/get_players")
  elseif not p then return
  elseif what == "player/get_play_state" or what == "event/player_state_changed" then p.state = STATE[m.state]
  elseif what == "player/get_volume" then p.volume = tonumber(m.level)
  elseif what == "player/get_mute" then p.mute = m.state == "on"
  elseif what == "event/player_volume_changed" then p.volume, p.mute = tonumber(m.level), m.mute == "on"
  elseif what == "event/player_now_playing_changed" then return say("player/get_now_playing_media?pid=" .. m.pid)
  elseif what == "player/get_now_playing_media" and type(d.payload) == "table" then
    local x = d.payload
    p.title, p.artist, p.album = (x.song ~= "" and x.song) or x.station or "", x.artist or "", x.album or ""
  end
  if p then draw(m.pid) end
end}
