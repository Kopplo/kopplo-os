--@use several
local url = trim(kopplo.setting("url")):gsub("/+$", "")
local cookie, again
local function enc(s) return (s:gsub("[^%w%-_.~]", function(c) return string.format("%%%02X", c:byte()) end)) end
local function ask(r, done, second)
  local function go()
    r.headers = {Cookie = cookie, Referer = url}
    request(r, function(d, res)
      if res.status == 403 and not second then cookie = nil return ask(r, done, true) end
      done(d, res)
    end)
  end
  if cookie then return go() end
  kopplo.http({url = url .. "/api/v2/auth/login", method = "POST", headers = {["Content-Type"] = "application/x-www-form-urlencoded", Referer = url}, body = "username=" .. enc(trim(kopplo.setting("user"))) .. "&password=" .. enc(kopplo.setting("password")), keep = {"set-cookie"}}, function(res)
    cookie = res.status < 300 and tostring((res.headers or {})["set-cookie"] or ""):match("^[^;]+=[^;]+")
    if cookie then return go() end
    done(nil, res.status == 200 and {status = 401} or res)
  end)
end
again = poll{who = "qBittorrent", denied = "qBittorrent refuses the login", ask = several(ask), request = function() return {list = {{url = url .. "/api/v2/sync/maindata?rid=0", max_body = 262144}}} end, use = function(d)
  local s = d[1].server_state
  if type(s) ~= "table" then return "not understood" end
  show_all(s, {{"dl_info_speed", "down", "Speed down", "MB/s", "data_rate", 1e-6}, {"up_info_speed", "up", "Speed up", "MB/s", "data_rate", 1e-6}, {"alltime_dl", "total_down", "Fetched in all", "GB", "data_size", 1e-9}, {"alltime_ul", "total_up", "Sent in all", "GB", "data_size", 1e-9}, {"free_space_on_disk", "free", "Free space", "GB", "data_size", 1e-9}, {"connection_status", "state", "Connection"}})
  local all, active, done = 0, 0, 0
  for _, t in pairs(type(d[1].torrents) == "table" and d[1].torrents or {}) do
    all = all + 1
    if (t.dlspeed or 0) + (t.upspeed or 0) > 0 then active = active + 1 end
    if t.progress == 1 then done = done + 1 end
  end
  show("count", all, {name = "All"}) show("active", active, {name = "Active"}) show("finished", done, {name = "Finished"})
  if s.use_alt_speed_limits ~= nil then show("slow", s.use_alt_speed_limits, {name = "Slow mode", type = "switch", on_set = function(v) if v ~= s.use_alt_speed_limits then order({url = url .. "/api/v2/transfer/toggleSpeedLimitsMode", method = "POST", body = ""}, "Slow mode", again, ask) end end}) end
end}
