--@use web
local url = trim(kopplo.setting("url")):gsub("/+$", "")
local again
local base = url .. "/api?output=json&apikey=" .. trim(kopplo.setting("key")):gsub("%W", "") .. "&mode="
again = poll{who = "SABnzbd", url = base .. "queue&limit=1", use = function(d)
  local q = d.queue
  if type(q) ~= "table" then return d.error and tostring(d.error) or "not understood" end
  show_all(q, {{"status", "state", "State"}, {"kbpersec", "speed", "Speed", "MB/s", "data_rate", 0.001}, {"mbleft", "left", "Left to fetch", "GB", "data_size", 0.001}, {"mb", "size", "Size of the queue", "GB", "data_size", 0.001}, {"noofslots_total", "count", "In the queue"}, {"diskspace1", "free", "Free space", "GB", "data_size"}, {"timeleft", "time_left", "Time left"}})
  show("paused", q.paused == true, {name = "Paused", type = "switch", on_set = function(v) order({url = base .. (v and "pause" or "resume")}, "Paused", again) end})
end}
