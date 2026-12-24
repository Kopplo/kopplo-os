--@use web
--@use media
local host = "http://" .. trim(kopplo.setting("address"))
local again
local function send(q, name) order({url = host .. "/api/v1/commands/?cmd=" .. q}, name, again) end
again = poll{who = "Volumio", url = host .. "/api/v1/getState", use = function(d)
  if not d.status then return "not understood" end
  player{state = ({play = "Playing", pause = "Paused"})[d.status] or "Idle", volume = tonumber(d.volume), mute = d.mute == true, title = d.title or "", artist = d.artist or "", album = d.album or "", source = d.service and d.service ~= "" and d.service or nil, can = {"play", "pause", "stop", "next", "previous"}, tell = function(what, v, name)
    if what == "volume" then send("volume&volume=" .. math.floor(v), name) elseif what == "mute" then send("volume&volume=" .. (v and "mute" or "unmute"), name) else send(what == "previous" and "prev" or what, name) end
  end}
end}
