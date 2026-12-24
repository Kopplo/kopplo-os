--@use xml
--@use several
--@use media
local host = "http://" .. trim(kopplo.setting("address"))
host = host .. ":8090"
local again
local STATE = {PLAY_STATE = "Playing", BUFFERING_STATE = "Playing", PAUSE_STATE = "Paused", STOP_STATE = "Idle"}
local DO = {play = "PLAY", pause = "PAUSE", stop = "STOP", next = "NEXT_TRACK", previous = "PREV_TRACK"}
local function post(path, body, name, more) order({url = host .. path, headers = {["Content-Type"] = "application/xml"}, body = body}, name, more or again, plain) end
-- A button is pressed and let go, as with a finger.
local function press(k, name)
  post("/key", '<key state="press" sender="Gabbo">' .. k .. "</key>", name, function() post("/key", '<key state="release" sender="Gabbo">' .. k .. "</key>", name) end)
end
again = poll{who = "The speaker", ask = several(plain), request = function() return {list = {{url = host .. "/now_playing"}, {url = host .. "/volume"}, {url = host .. "/presets"}}} end, use = function(d)
  local s = d[1].s
  local source = s:match('<nowPlaying[^>]-%ssource="([^"]*)"')
  if not source then return "not understood" end
  local on = source ~= "STANDBY"
  local function text(n) local x = tag(s, n) return x and x ~= "" and x or nil end
  player{on = on, state = not on and "Off" or STATE[text("playStatus") or ""] or "Idle", volume = tonumber(tag(d[2].s or "", "actualvolume")), mute = tag(d[2].s or "", "muteenabled") == "true", title = text("track") or text("stationName") or "", artist = text("artist") or "", album = text("album") or "", source = source,
    can = {"play", "pause", "stop", "next", "previous"}, tell = function(what, v, name)
      if what == "volume" then post("/volume", "<volume>" .. math.floor(v) .. "</volume>", name)
      elseif what == "on" then if v ~= on then press("POWER", name) end
      elseif what == "mute" then press("MUTE", name)
      else press(DO[what], name) end
    end}
  for p, a in each(d[3].s or "", "preset") do
    local id = attr(a, "id")
    if id then show("preset_" .. id, true, {name = "Preset " .. id .. ": " .. (tag(p, "itemName") or "own music"), type = "button", on_set = function() press("PRESET_" .. id, "Preset " .. id) end}) end
  end
end}
