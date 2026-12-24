--@use several
--@use media
--@use words
local base, again = "http://" .. trim(kopplo.setting("address")) .. "/ipcontrol/v1/", nil
local now = "groups/current/sources/current"
local function send(path, name, what) order({url = base .. path, method = "POST", json = what or {}}, name, again) end
again = poll{who = "The speaker", ask = several(request), request = function()
  return {list = {{url = base .. "systems/current/sources/current/soundControl/volume"}, {url = base .. now}, {url = base .. "groups/current/sources"}, {url = base .. "systems/current/settings/audio/nightMode"}}}
end, use = function(d)
  if type(d[1].volume) ~= "number" then return "not understood" end
  local s, list, ids, name = d[2], {}, {}, nil
  for _, x in ipairs(type(d[3].sources) == "table" and d[3].sources or {}) do
    local n = said(x.type)
    if x.sourceId and not ids[n] then list[#list + 1], ids[n] = n, x.sourceId if x.sourceId == pick(s, "source.sourceId") then name = n end end
  end
  local m = type(s.metadata) == "table" and s.metadata or {}
  player({volume = d[1].volume, mute = s.muteState and s.muteState == "muted", state = s.playingState == "playing" and "Playing" or s.playingState == "paused" and "Paused" or "Idle", source = name, sources = list, title = m.title or "", artist = m.artist or "", album = m.album or "",
    can = {"play", "pause", "next", "previous"}, tell = function(what, v, label)
      if what == "volume" then send("systems/current/sources/current/soundControl/volume", label, {volume = math.floor(v)})
      elseif what == "mute" then send(now .. "/playback/" .. (v and "mute" or "unmute"), label)
      elseif what == "source" then send("groups/current/sources/" .. ids[v] .. "/playback/play", label)
      else send(now .. "/playback/" .. what, label) end
    end})
  if d[4].nightMode then show("night", d[4].nightMode == "on", {name = "Night mode", type = "switch", on_set = function(v) send("systems/current/settings/audio/nightMode", "Night mode", {nightMode = v and "on" or "off"}) end}) end
end}
