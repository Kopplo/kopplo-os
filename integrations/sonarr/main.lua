--@use several
local url = trim(kopplo.setting("url")):gsub("/+$", "")
local head = {["X-Api-Key"] = trim(kopplo.setting("key"))}
local function ask(path, most) return {url = url .. "/api/v3/" .. path, headers = head, max_body = most} end
poll{who = "Sonarr", denied = "Sonarr refuses the key", ask = several(request), request = function() return {list = {ask("queue?page=1&pageSize=1"), ask("health"), ask("diskspace"), ask("wanted/missing?page=1&pageSize=1&includeSeries=false")}} end, use = function(d)
  if not d[1].totalRecords then return "not understood" end
  show("queue", d[1].totalRecords, {name = "Being fetched"})
  show("wanted", d[4].totalRecords, {name = "Missing episodes"})
  show("faults", #d[2], {name = "Faults"})
  show("fault", d[2][1] and tostring(d[2][1].message or ""):sub(1, 120) or "", {name = "Fault"})
  for i, x in ipairs(d[3]) do if i <= 6 and x.freeSpace then show("free_" .. i, math.floor(x.freeSpace / 1e8 + 0.5) / 10, {name = "Free on " .. tostring(x.label ~= "" and x.label or x.path), unit = "GB", class = "data_size"}) end end
end}
