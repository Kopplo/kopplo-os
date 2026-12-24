--@use several
--@use media
local url, user, again = "http://" .. trim(kopplo.setting("address")) .. ":" .. math.floor(option("port") or 9000) .. "/jsonrpc.js", trim(kopplo.setting("user") or ""), nil
local head = user ~= "" and {Authorization = "Basic " .. kopplo.base64(user .. ":" .. (kopplo.setting("password") or ""))} or nil
local function q(id, ...) return {url = url, headers = head, json = {id = 1, method = "slim.request", params = {id, {...}}}} end
local players = {}
local STATE = {play = "Playing", pause = "Paused", stop = "Idle"}
local DO = {play = {"play"}, pause = {"pause", "1"}, stop = {"stop"}, next = {"playlist", "index", "+1"}, previous = {"playlist", "index", "-1"}}
again = poll{who = "The server", denied = "The server refuses the login", ask = several(request), request = function()
  local list = {q("", "players", "0", "20")}
  for i = 1, math.min(#players, 12) do list[i + 1] = q(players[i].id, "status", "-", "1", "tags:al") end
  return {list = list}
end, use = function(d)
  local found = pick(d, "1.result")
  if type(found) ~= "table" then return "not understood" end
  local new = {}
  for _, x in ipairs(type(found.players_loop) == "table" and found.players_loop or {}) do if x.playerid then new[#new + 1] = {id = x.playerid, name = x.name, model = x.modelname} end end
  local before = players
  players = new
  if #new > 0 and #before == 0 then return kopplo.after(1, again) end
  for i, p in ipairs(before) do
    local s = pick(d, (i + 1) .. ".result")
    if type(s) == "table" and s.mode then
      local k = "p" .. p.id:gsub("%W", ""):sub(-6):lower() .. "_"
      local volume, t = tonumber(s["mixer volume"]), pick(s, "playlist_loop.1") or {}
      local on = tostring(s.power) == "1"
      -- A volume below nothing means that the sound is off.
      player({on = on, state = not on and "Off" or STATE[s.mode] or "Idle", volume = volume and math.abs(volume), mute = volume and volume < 0, title = t.title or s.current_title or "", artist = t.artist or "", album = t.album or "", can = {"play", "pause", "stop", "next", "previous"}, tell = function(what, v, name)
        local c = what == "on" and {"power", v and "1" or "0"} or what == "volume" and {"mixer", "volume", tostring(math.floor(v))} or what == "mute" and {"mixer", "muting", v and "1" or "0"} or DO[what]
        order(q(p.id, table.unpack(c)), p.name .. ", " .. name, again)
      end}, k, {id = k:sub(1, -2), name = p.name, model = p.model})
    end
  end
end}
