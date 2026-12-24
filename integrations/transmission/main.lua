--@use several
local url = trim(kopplo.setting("url")):gsub("/+$", "")
local user, sign, again = trim(kopplo.setting("user") or ""), nil, nil
-- Transmission gives a sign with the first refusal, which must come with all that follows.
local function rpc(r, done, second)
  kopplo.http({url = url .. "/transmission/rpc", method = "POST", body = kopplo.json_encode{method = r.method, arguments = r.arguments}, keep = {"x-transmission-session-id"}, headers = {["X-Transmission-Session-Id"] = sign, ["Content-Type"] = "application/json", Authorization = user ~= "" and "Basic " .. kopplo.base64(user .. ":" .. (kopplo.setting("password") or "")) or nil}}, function(res)
    if res.status == 409 and not second then
      sign = (res.headers or {})["x-transmission-session-id"]
      if sign then return rpc(r, done, true) end
    end
    local d = res.status == 200 and kopplo.json_decode(res.body)
    done(type(d) == "table" and d.result == "success" and type(d.arguments) == "table" and d.arguments or nil, res)
  end)
end
again = poll{who = "Transmission", denied = "Transmission refuses the login", ask = several(rpc), request = function() return {list = {{method = "session-stats"}, {method = "session-get"}}} end, use = function(d)
  local s = d[1]
  if not s.torrentCount then return "not understood" end
  show_all(s, {{"downloadSpeed", "down", "Speed down", "MB/s", "data_rate", 1e-6}, {"uploadSpeed", "up", "Speed up", "MB/s", "data_rate", 1e-6}, {"activeTorrentCount", "active", "Active"}, {"pausedTorrentCount", "stopped", "Stopped"}, {"torrentCount", "count", "All"}, {"cumulative-stats.downloadedBytes", "total_down", "Fetched in all", "GB", "data_size", 1e-9}, {"cumulative-stats.uploadedBytes", "total_up", "Sent in all", "GB", "data_size", 1e-9}})
  if d[2]["alt-speed-enabled"] ~= nil then show("slow", d[2]["alt-speed-enabled"], {name = "Slow mode", type = "switch", on_set = function(v) order({method = "session-set", arguments = {["alt-speed-enabled"] = v}}, "Slow mode", again, rpc) end}) end
  show("on", s.activeTorrentCount > 0, {name = "Running", type = "switch", on_set = function(v) order({method = v and "torrent-start" or "torrent-stop"}, "Running", again, rpc) end})
end}
