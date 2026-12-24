--@use web
local url = trim(kopplo.setting("url")):gsub("/+$", "")
poll{who = "Tautulli", denied = "Tautulli refuses the key", url = url .. "/api/v2?apikey=" .. trim(kopplo.setting("key")):gsub("%W", "") .. "&cmd=get_activity", max_body = 262144, use = function(d)
  local r = type(d.response) == "table" and d.response or {}
  if r.result == "error" then return tostring(r.message) end
  local a = r.data
  if type(a) ~= "table" or not a.stream_count then return "not understood" end
  for k, v in pairs(a) do a[k] = tonumber(v) or v end
  show_all(a, {{"stream_count", "streams", "Watching now"}, {"stream_count_direct_play", "direct", "Played as they are"}, {"stream_count_direct_stream", "remux", "Repacked"}, {"stream_count_transcode", "transcode", "Converted"}, {"total_bandwidth", "bandwidth", "Bandwidth", "Mbit/s", "data_rate", 0.001}, {"lan_bandwidth", "lan", "Bandwidth at home", "Mbit/s", "data_rate", 0.001}, {"wan_bandwidth", "wan", "Bandwidth to the internet", "Mbit/s", "data_rate", 0.001}})
  local list = {}
  for i, s in ipairs(type(a.sessions) == "table" and a.sessions or {}) do
    local title = s.full_title or s.title
    if i < 5 and title then list[#list + 1] = title .. " (" .. (s.friendly_name or s.user or "?") .. ")" end
  end
  show("playing", #list > 0 and table.concat(list, ", "):sub(1, 200) or "Nothing", {name = "Playing"})
end}
