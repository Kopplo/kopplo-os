--@use several
--@use media
local base, again = "http://" .. trim(kopplo.setting("address")) .. ":1925/" .. kopplo.setting("api") .. "/", nil
local max, min = 60, 0
local KEYS = {play = "Play", pause = "Pause", stop = "Stop", next = "Next", previous = "Previous", standby = "Standby", home = "Home", back = "Back", ok = "Confirm", tv = "WatchTV"}
local function send(path, what, name) order({url = base .. path, json = what}, name, again) end
local function key(k, name) send("input/key", {key = KEYS[k]}, name) end
again = poll{who = "The TV", denied = "The TV wants to be paired, which this does not do", ask = several(request), request = function()
  return {list = {{url = base .. "audio/volume", timeout = 5}, {url = base .. "powerstate"}, {url = base .. "activities/current"}}}
end, use = function(d)
  local v = d[1]
  if type(v.current) ~= "number" then return "not understood" end
  max, min = v.max and v.max > 0 and v.max or 60, v.min or 0
  local power = d[2].powerstate
  local on = power == nil or power == "On"
  local app = pick(d[3], "component.packageName") or ""
  player({on = on, volume = (v.current - min) / (max - min) * 100, mute = v.muted == true, state = on and "Playing" or "Off", source = app ~= "" and app ~= "NA" and app:match("[^.]+$") or "", can = {"play", "pause", "stop", "next", "previous"}, tell = function(what, x, name)
    if what == "on" then
      if power then send("powerstate", {powerstate = x and "On" or "Standby"}, name) else key("standby", name) end
    elseif what == "volume" then send("audio/volume", {current = math.floor(min + x / 100 * (max - min) + 0.5), muted = v.muted == true}, name)
    elseif what == "mute" then send("audio/volume", {current = v.current, muted = x}, name)
    else key(what, name) end
  end})
  for _, b in ipairs{{"home", "Home"}, {"back", "Back"}, {"ok", "OK"}, {"tv", "Watch TV"}} do show(b[1], true, {name = b[2], type = "button", on_set = function() key(b[1], b[2]) end}) end
end}
