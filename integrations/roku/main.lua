--@use xml
--@use several
--@use media
local host = "http://" .. trim(kopplo.setting("address"))
host = host .. ":8060"
local again
local function press(k, name) order({url = host .. "/keypress/" .. k, method = "POST", body = ""}, name, again, plain) end
again = poll{who = "The Roku", ask = several(plain), request = function() return {list = {{url = host .. "/query/device-info"}, {url = host .. "/query/active-app"}, {url = host .. "/query/apps", max_body = 131072}, {url = host .. "/query/media-player"}}} end, use = function(d)
  local info = d[1].s
  if not info:find("<device%-info>") then return "not understood" end
  local on, tv = tag(info, "power%-mode") or "PowerOn", tag(info, "is%-tv") == "true"
  on = on == "PowerOn"
  local names, ids, app = {}, {}, nil
  for n, a in each(d[2].s or "", "app") do app = unescape(n) end
  for n, a in each(d[3].s or "", "app") do
    n = unescape(n)
    if attr(a, "id") and n ~= "" and not ids[n] then names[#names + 1], ids[n] = n, attr(a, "id") end
  end
  if #names > 0 then table.insert(names, 1, "Roku") end
  if app and app ~= "Roku" and not ids[app] then names[#names + 1] = app end
  local playing = (d[4].s or ""):match('<player[^>]-state="(%w+)"')
  player{on = on, state = not on and "Off" or playing == "play" and "Playing" or playing == "pause" and "Paused" or "Idle", source = app or "Roku", sources = names, can = {"play", "next", "previous"}, tell = function(what, v, name)
    if what == "on" then press(v and "PowerOn" or "PowerOff", name)
    elseif what == "source" then
      if v == "Roku" then press("Home", name) elseif ids[v] then order({url = host .. "/launch/" .. ids[v], method = "POST", body = ""}, name, again, plain) end
    else press(({play = "Play", next = "Fwd", previous = "Rev"})[what], name) end
  end}
  for _, b in ipairs{{"home", "Home"}, {"back", "Back"}, {"select", "Select"}, {"up", "Up"}, {"down", "Down"}, {"left", "Left"}, {"right", "Right"}} do show(b[1], true, {name = b[2], type = "button", on_set = function() press(b[2], b[2]) end}) end
  if tv or tag(info, "supports%-audio%-volume%-control") == "true" then for _, b in ipairs{{"louder", "Louder", "VolumeUp"}, {"quieter", "Quieter", "VolumeDown"}, {"silent", "Sound on or off", "VolumeMute"}} do show(b[1], true, {name = b[2], type = "button", on_set = function() press(b[3], b[2]) end}) end end
end}
