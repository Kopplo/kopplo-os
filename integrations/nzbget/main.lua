--@use web
local url = trim(kopplo.setting("url")):gsub("/+$", "")
local head, again = {Authorization = "Basic " .. kopplo.base64(trim(kopplo.setting("user")) .. ":" .. kopplo.setting("password"))}, nil
again = poll{who = "NZBGet", url = url .. "/jsonrpc/status", headers = head, use = function(d)
  local r = d.result
  if type(r) ~= "table" or not r.DownloadRate then return "not understood" end
  show_all(r, {{"DownloadRate", "speed", "Speed", "MB/s", "data_rate", 1e-6}, {"RemainingSizeMB", "left", "Left to fetch", "GB", "data_size", 0.001}, {"DownloadedSizeMB", "done", "Fetched since the start", "GB", "data_size", 0.001}, {"FreeDiskSpaceMB", "free", "Free space", "GB", "data_size", 0.001}, {"PostJobCount", "post", "Being unpacked"}, {"ServerStandBy", "idle", "Nothing to do", type = "binary_sensor"}})
  show("paused", r.DownloadPaused == true, {name = "Paused", type = "switch", on_set = function(v) order({url = url .. "/jsonrpc", headers = head, json = {method = v and "pausedownload" or "resumedownload"}}, "Paused", again) end})
end}
