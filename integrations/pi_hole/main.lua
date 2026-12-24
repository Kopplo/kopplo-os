--@use session
local host = "http://" .. trim(kopplo.setting("address"))
local password = option("password") or ""
local ask = password ~= "" and session{header = "X-FTL-SID", before = "",
  sign_in = function() return {url = host .. "/api/auth", json = {password = password}} end,
  use = function(d) return pick(d, "session.valid") and pick(d, "session.sid"), pick(d, "session.validity") end} or nil
poll{who = "The Pi-hole", url = host .. "/api/stats/summary", ask = ask, use = function(d)
  if type(d.queries) ~= "table" then return "not understood" end
  show_all(d, {{"queries.total", "queries", "DNS questions"}, {"queries.blocked", "blocked", "Blocked"}, {"queries.percent_blocked", "share", "Share blocked", "%", nil, function(x) return tonumber(string.format("%.1f", x)) end},
    {"queries.unique_domains", "domains", "Different addresses"}, {"queries.forwarded", "forwarded", "Passed on"}, {"queries.cached", "cached", "Answered from memory"},
    {"clients.active", "clients", "Clients now"}, {"clients.total", "clients_ever", "Clients ever seen"}, {"gravity.domains_being_blocked", "list", "Addresses on the block lists"}})
end}
local again
again = poll{who = "The Pi-hole", url = host .. "/api/dns/blocking", ask = ask, first = 3, keys = {blocking = true}, use = function(d)
  if type(d.blocking) ~= "string" then return "not understood" end
  show("blocking", d.blocking == "enabled", {name = "Blocking", type = "switch", on_set = function(v) order({url = host .. "/api/dns/blocking", json = {blocking = v}}, "Blocking", again, ask) end})
end}
