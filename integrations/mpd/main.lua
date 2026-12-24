--@use wire
--@use media
local w, d, STATE = nil, {}, {play = "Playing", pause = "Paused", stop = "Idle"}
local function draw()
  player({volume = tonumber(d.volume) and tonumber(d.volume) >= 0 and tonumber(d.volume) or nil, state = STATE[d.state] or "Idle", title = d.Title or d.Name or d.file or "", artist = d.Artist or "", album = d.Album or "", can = {"play", "pause", "stop", "next", "previous"}, tell = function(what, v, name)
    order_line(w, (what == "volume" and "setvol " .. math.floor(v) or what == "pause" and "pause 1" or what) .. "\n", name)
  end})
  show("random", d.random == "1", {name = "In random order", type = "switch", on_set = function(v) order_line(w, "random " .. (v and 1 or 0) .. "\n", "In random order") end})
  show("repeat", d["repeat"] == "1", {name = "Repeat", type = "switch", on_set = function(v) order_line(w, "repeat " .. (v and 1 or 0) .. "\n", "Repeat") end})
  show("songs", tonumber(d.playlistlength), {name = "In the queue"})
end
local next_ = {}
w = wire{who = "The player", host = trim(kopplo.setting("address")), port = math.floor(kopplo.setting("port")), lines = true, open = function()
  next_ = {}
  local p = kopplo.setting("password") or ""
  if p ~= "" then w.send('password "' .. p:gsub('[%c"\\]', "") .. '"\n') end
end, ask = function() w.send("command_list_begin\nstatus\ncurrentsong\ncommand_list_end\n") end, hear = function(s)
  if s:find("^OK MPD") then return end
  if s:find("^ACK") then next_ = {} if s:find("password") then return "the password is wrong" end return false end
  if s == "OK" then
    if next_.state then d = next_ draw() end
    next_ = {}
    return
  end
  local k, v = s:match("^([%w_%-]+): (.*)$")
  if not k then return false end
  next_[k] = next_[k] or v
end}
