--@use several
--@use media
local base, again, last = "http://" .. trim(kopplo.setting("address")) .. "/api/", nil, "wifi"
local function ask(path) return {url = base .. "getData?path=" .. path:gsub(":", "%%3A"):gsub("/", "%%2F") .. "&roles=value"} end
local function set(path, value, name, role) order({url = base .. "setData", json = {path = path, role = role or "value", value = value}}, name, again) end
local SOURCES = {wifi = "Wi-Fi", bluetooth = "Bluetooth", tv = "TV", optical = "Optical", coaxial = "Coaxial", analog = "Analog", usb = "USB"}
local LIST = {"Wi-Fi", "Bluetooth", "TV", "Optical", "Coaxial", "Analog", "USB"}
again = poll{who = "The speaker", ask = several(request), request = function()
  return {list = {ask("settings:/kef/play/physicalSource"), ask("player:volume"), ask("settings:/mediaPlayer/mute"), ask("player:player/data")}}
end, use = function(d)
  local source = pick(d[1], "1.kefPhysicalSource")
  if not source then return "not understood" end
  local on, p = source ~= "standby", type(d[4][1]) == "table" and d[4][1] or {}
  if on then last = source end
  local playing, m = p.state == "playing", pick(p, "trackRoles.mediaData.metaData") or {}
  player({on = on, volume = pick(d[2], "1.i32_"), mute = pick(d[3], "1.bool_"), state = not on and "Off" or playing and "Playing" or p.state == "paused" and "Paused" or "Idle", source = SOURCES[source], sources = LIST,
    title = pick(p, "trackRoles.title") or pick(p, "mediaRoles.title") or "", artist = m.artist or "", album = m.album or "", can = {"play", "pause", "next", "previous"}, tell = function(what, v, name)
      if what == "on" then set("settings:/kef/play/physicalSource", {type = "kefPhysicalSource", kefPhysicalSource = v and last or "standby"}, name)
      elseif what == "volume" then set("player:volume", {type = "i32_", i32_ = math.floor(v)}, name)
      elseif what == "mute" then set("settings:/mediaPlayer/mute", {type = "bool_", bool_ = v}, name)
      elseif what == "source" then for id, n in pairs(SOURCES) do if n == v then set("settings:/kef/play/physicalSource", {type = "kefPhysicalSource", kefPhysicalSource = id}, name) end end
      elseif what == "play" and playing or what == "pause" and not playing then return                     -- the speaker has one button for both
      else set("player:player/control", {control = what == "play" and "pause" or what}, name, "activate") end
    end})
end}
