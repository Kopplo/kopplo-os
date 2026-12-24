--@use web
local base = "https://api.nextdns.io/profiles/" .. trim(kopplo.setting("profile"))
local headers = {["X-Api-Key"] = trim(kopplo.setting("key"))}
local denied = "NextDNS refuses the key"
poll{who = "NextDNS", denied = denied, url = base .. "/analytics/status?from=-1d", headers = headers, keys = {queries = true, blocked = true, share = true, allowed = true}, use = function(d)
  if type(d.data) ~= "table" then return "not understood" end
  local n = {default = 0, blocked = 0, allowed = 0, relayed = 0}
  for _, x in ipairs(d.data) do n[x.status or ""] = tonumber(x.queries) or 0 end
  local all = n.default + n.blocked + n.allowed + n.relayed
  show("queries", all, {name = "DNS questions, a day"})
  show("blocked", n.blocked, {name = "Blocked, a day"})
  show("allowed", n.allowed, {name = "Let through by your list, a day"})
  show("share", all > 0 and tonumber(string.format("%.1f", n.blocked / all * 100)) or 0, {name = "Share blocked", unit = "%"})
end}
for i, part in ipairs{
  {"security", {{"threatIntelligenceFeeds", "threats", "Block known threats"}, {"aiThreatDetection", "ai_threats", "Find threats with AI"}, {"googleSafeBrowsing", "safe_browsing", "Google Safe Browsing"}, {"cryptojacking", "cryptojacking", "Block hidden mining"}, {"nrd", "new_domains", "Block new addresses"}}},
  {"parentalControl", {{"safeSearch", "safe_search", "Safe search"}, {"youtubeRestrictedMode", "youtube", "YouTube restricted mode"}, {"blockBypass", "bypass", "Block ways around it"}}},
} do
  local path, keys, again = "/" .. part[1], {}, nil
  for _, x in ipairs(part[2]) do keys[x[2]] = true end
  again = poll{who = "NextDNS", denied = denied, url = base .. path, headers = headers, every = 1800, first = 1 + 2 * i, keys = keys, use = function(d)
    if type(d.data) ~= "table" then return "not understood" end
    for _, x in ipairs(part[2]) do
      if type(d.data[x[1]]) == "boolean" then
        show(x[2], d.data[x[1]], {name = x[3], type = "switch", on_set = function(v) order({url = base .. path, method = "PATCH", json = {[x[1]] = v}, headers = headers}, x[3], again) end})
      end
    end
  end}
end
