--@use web
--@use media
local url, user, again = "http://" .. trim(kopplo.setting("address")) .. ":" .. math.floor(option("port") or 8080) .. "/jsonrpc", trim(kopplo.setting("user") or ""), nil
local head = user ~= "" and {Authorization = "Basic " .. kopplo.base64(user .. ":" .. (kopplo.setting("password") or ""))} or nil
local function q(id, method, params) return {jsonrpc = "2.0", id = id, method = method, params = params} end
local WHAT = {"title", "artist", "album", "showtitle", "season", "episode", "file"}
local kind
-- All questions go in one packet. Player 0 plays music and player 1 plays films.
again = poll{who = "Kodi", denied = "Kodi refuses the login", request = function()
  return {url = url, headers = head, json = {q(1, "Application.GetProperties", {properties = {"volume", "muted"}}), q(2, "Player.GetActivePlayers"), q(3, "Player.GetItem", {playerid = 0, properties = WHAT}), q(4, "Player.GetItem", {playerid = 1, properties = WHAT}), q(5, "Player.GetProperties", {playerid = 0, properties = {"speed", "percentage"}}), q(6, "Player.GetProperties", {playerid = 1, properties = {"speed", "percentage"}})}}
end, use = function(d)
  local r = {}
  for _, x in ipairs(d) do if x.id and type(x.result) == "table" then r[math.floor(x.id)] = x.result end end
  if not r[1] or not r[1].volume then return "not understood" end
  kind = r[2] and r[2][1] and math.floor(r[2][1].playerid or 0)
  local x, p = kind and pick(r, (kind + 3) .. ".item") or {}, kind and r[kind + 5] or {}
  local title = x.title and x.title ~= "" and x.title or x.label or ""
  if x.showtitle and x.showtitle ~= "" then title = x.showtitle .. (x.season and x.season >= 0 and string.format(" %dx%02d", math.floor(x.season), math.floor(x.episode or 0)) or "") .. ": " .. title end
  player{volume = r[1].volume, mute = r[1].muted, state = not kind and "Idle" or p.speed == 0 and "Paused" or "Playing", title = title, artist = type(x.artist) == "table" and table.concat(x.artist, ", ") or "", album = x.album or "", can = {"play", "pause", "stop", "next", "previous"}, tell = function(what, v, name)
    local json
    if what == "volume" then json = q(1, "Application.SetVolume", {volume = math.floor(v)})
    elseif what == "mute" then json = q(1, "Application.SetMute", {mute = v})
    elseif what == "stop" then json = q(1, "Player.Stop", {playerid = kind or 1})
    elseif what == "next" or what == "previous" then json = q(1, "Player.GoTo", {playerid = kind or 1, to = what})
    else json = q(1, "Player.PlayPause", {playerid = kind or 1, play = what == "play"}) end
    order({url = url, headers = head, json = json}, name, again)
  end}
  show("progress", kind and p.percentage and math.floor(p.percentage + 0.5) or 0, {name = "Played so far", unit = "%"})
end}
