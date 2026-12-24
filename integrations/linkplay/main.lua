--@use several
--@use media
local safe = kopplo.setting("safe") ~= "Plain (older ones)"
local base, again = (safe and "https://" or "http://") .. trim(kopplo.setting("address")) .. "/httpapi.asp?command=", nil
local INPUTS = {["Network"] = "wifi", ["Line in"] = "line-in", ["Bluetooth"] = "bluetooth", ["Optical"] = "optical", ["HDMI"] = "HDMI", ["Coaxial"] = "co-axial", ["USB"] = "udisk", ["Phono"] = "phono"}
local NOW = {["40"] = "Line in", ["41"] = "Bluetooth", ["43"] = "Optical", ["45"] = "Coaxial", ["49"] = "HDMI", ["54"] = "Phono", ["11"] = "USB", ["21"] = "USB"}
local STATE = {play = "Playing", load = "Playing", pause = "Paused", stop = "Idle", none = "Idle"}
local DO = {play = "resume", pause = "pause", stop = "stop", next = "next", previous = "prev"}
-- Titles come as the bytes of the text in hex.
local function text(h) return (tostring(h or ""):gsub("%x%x", function(x) return string.char(tonumber(x, 16)) end)) end
local function ask(command) return {url = base .. command, own_certificate = safe} end
again = poll{who = "The player", ask = several(request), request = function() return {list = {ask("getPlayerStatusEx"), ask("getMetaInfo")}} end, use = function(d)
  local s = d[1]
  if not s.vol then return "not understood" end
  local function send(command, name) order(ask("setPlayerCmd:" .. command), name, again) end
  local m = type(d[2].metaData) == "table" and d[2].metaData or {}
  local function known(new, old) return new and new ~= "unknow" and new ~= "" and new or text(old) end
  local list = {}
  for n in pairs(INPUTS) do list[#list + 1] = n end
  table.sort(list)
  player{volume = tonumber(s.vol), mute = tostring(s.mute) == "1", state = STATE[s.status] or "Idle", title = known(m.title, s.Title), artist = known(m.artist, s.Artist), album = known(m.album, s.Album),
    source = NOW[tostring(s.mode)] or "Network", sources = list, can = {"play", "pause", "stop", "next", "previous"}, tell = function(what, v, name)
      if what == "volume" then send("vol:" .. math.floor(v), name) elseif what == "mute" then send("mute:" .. (v and 1 or 0), name)
      elseif what == "source" then send("switchmode:" .. INPUTS[v], name) else send(DO[what], name) end
    end}
  if tostring(s.type) == "1" then show("follows", true, {name = "Follows another speaker", type = "binary_sensor"}) end
  show("preset", "None", {name = "Play a preset", type = "select", options = {"None", "1", "2", "3", "4", "5", "6"}, on_set = function(v) if v ~= "None" then order(ask("MCUKeyShortClick:" .. v), "Preset", again) end end})
end}
