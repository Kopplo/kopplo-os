--@use web
local host = "http://" .. trim(kopplo.setting("address"))
local headers
if trim(option("user")) ~= "" then headers = {Authorization = "Basic " .. kopplo.base64(trim(option("user")) .. ":" .. (option("password") or ""))} end
local again
again = poll{who = "AdGuard Home", url = host .. "/control/status", headers = headers, keys = {protection = true, running = true}, use = function(d)
  if type(d.protection_enabled) ~= "boolean" then return "not understood" end
  show("running", d.running, {name = "Running", type = "binary_sensor", class = "running"})
  show("protection", d.protection_enabled, {name = "Protection", type = "switch", on_set = function(v) order({url = host .. "/control/protection", json = {enabled = v}, headers = headers}, "Protection", again) end})
end}
poll{who = "AdGuard Home", url = host .. "/control/stats", headers = headers, first = 2, keys = {queries = true, blocked = true, share = true, parental = true, harmful = true, safe_searches = true, speed = true}, use = function(d)
  local all, no = tonumber(d.num_dns_queries), tonumber(d.num_blocked_filtering)
  if not all or not no then return "not understood" end
  show_all(d, {{"num_dns_queries", "queries", "DNS questions"}, {"num_blocked_filtering", "blocked", "Blocked"}, {"num_replaced_parental", "parental", "Blocked by parental control"},
    {"num_replaced_safebrowsing", "harmful", "Blocked as harmful"}, {"num_replaced_safesearch", "safe_searches", "Safe searches"}, {"avg_processing_time", "speed", "Average time for an answer", "ms", "duration", 1000}})
  show("share", all > 0 and tonumber(string.format("%.1f", no / all * 100)) or 0, {name = "Share blocked", unit = "%"})
end}
-- Rarely changed, so asked rarely.
for i, x in ipairs{{"safe_browsing", "Safe browsing", "/control/safebrowsing/"}, {"parental_control", "Parental control", "/control/parental/"}, {"filtering", "Filtering", "/control/filtering/"}, {"query_log", "Log of questions", "/control/querylog"}} do
  local key, name, path = table.unpack(x)
  local read
  read = poll{who = "AdGuard Home", url = host .. path .. (key == "query_log" and "/config" or "status"), headers = headers, max_body = 262144, every = 300, first = 2 + i, keys = {[key] = true}, use = function(d)
    if type(d.enabled) ~= "boolean" then return "not understood" end
    show(key, d.enabled, {name = name, type = "switch", on_set = function(v)
      local r = {url = host .. path .. (v and "enable" or "disable"), method = "POST", headers = headers}
      if key == "filtering" then r = {url = host .. path .. "config", json = {enabled = v, interval = d.interval or 24}, headers = headers}
      elseif key == "query_log" then d.enabled = v r = {url = host .. path .. "/config/update", method = "PUT", json = d, headers = headers} end
      order(r, name, read)
    end})
  end}
end
