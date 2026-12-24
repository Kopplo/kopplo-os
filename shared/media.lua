-- A speaker, receiver or TV, shown the same way whatever maker it is from.
--@use contact
-- player({on=, volume=, mute=, state=, title=, artist=, album=, source=, sources = {...}, step=, can = {...}, tell = function(what, value, name) end}, prefix, device)
-- state: "Playing", "Paused", "Idle" or "Off". What is nil is left out. can: which of play, pause, stop, next and previous there are buttons for.
-- tell gets "on" true or false, "volume" 0 to 100, "mute" true or false, "source" one of sources, or the name of a button.
local BUTTONS = {{"play", "Play"}, {"pause", "Pause"}, {"stop", "Stop"}, {"next", "Next"}, {"previous", "Previous"}}
local function player(p, prefix, device)
  local k = prefix or ""
  local function put(key, value, more, name)
    more.name, more.device = name, device
    if more.type and more.type ~= "sensor" then more.on_set = function(v) p.tell(key, v, name) end end
    show(k .. key, value, more)
  end
  if p.on ~= nil then put("on", p.on, {type = "switch"}, "On") end
  if p.state then put("state", p.state, {}, "State") end
  if p.volume then put("volume", math.floor(p.volume + 0.5), {type = "number", unit = "%", min = 0, max = 100, step = p.step or 1}, "Volume") end
  if p.mute ~= nil then put("mute", p.mute, {type = "switch"}, "Muted") end
  if p.sources and #p.sources > 0 then put("source", p.source, {type = "select", options = p.sources}, "Source")
  elseif p.source then put("source", p.source, {}, "Source") end
  -- With nothing playing the old title would be wrong, so it is emptied.
  for _, x in ipairs{{"title", "Title"}, {"artist", "Artist"}, {"album", "Album"}} do if p[x[1]] ~= nil then put(x[1], tostring(p[x[1]]):sub(1, 120), {}, x[2]) end end
  local has = {}
  for _, c in ipairs(p.can or {}) do has[c] = true end
  for _, b in ipairs(BUTTONS) do if has[b[1]] then put(b[1], true, {type = "button"}, b[2]) end end
end
