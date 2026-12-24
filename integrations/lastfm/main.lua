--@use several
local function enc(s) return (tostring(s):gsub("[^%w%-_.~]", function(c) return string.format("%%%02X", c:byte()) end)) end
local base = "https://ws.audioscrobbler.com/2.0/?format=json&limit=1&api_key=" .. enc(trim(kopplo.setting("key"))) .. "&user=" .. enc(trim(kopplo.setting("user"))) .. "&method=user."
local function song(t)
  local by = t and (type(t.artist) == "table" and (t.artist["#text"] or t.artist.name) or t.artist)
  return t and t.name and ((by and by ~= "" and by .. " - " or "") .. t.name) or nil
end
poll{who = "Last.fm", denied = "Last.fm refuses the key", ask = several(request), request = function() return {list = {{url = base .. "getrecenttracks"}, {url = base .. "getinfo"}, {url = base .. "gettoptracks"}}} end, use = function(d)
  local list = pick(d[1], "recenttracks.track")
  if type(list) ~= "table" then return d[1].message or "not understood" end
  -- One song comes as itself and not as a list.
  if list.name then list = {list} end
  local now = pick(list[1], "@attr.nowplaying") == "true"
  show("playing", now, {name = "Listening", type = "binary_sensor"})
  show("now", now and song(list[1]) or "Nothing", {name = "Song now"})
  show("last", song(list[now and 2 or 1]) or song(list[1]) or "None", {name = "Last song"})
  show("count", tonumber(pick(d[2], "user.playcount")), {name = "Songs in all"})
  local top = pick(d[3], "toptracks.track")
  if type(top) == "table" then show("top", song(top.name and top or top[1]) or "None", {name = "Favourite song"}) end
end}
