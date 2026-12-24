--@use web
--@use time
local function enc(s) return (tostring(s):gsub("[^%w%-_.~]", function(c) return string.format("%%%02X", c:byte()) end)) end
local county = kopplo.setting("county")
local url = "https://brottsplatskartan.se/api/"
if county:sub(1, 4) == "Near" then url = url .. ("eventsNearby?app=kopplo-os&lat=%s&lng=%s"):format(kopplo.setting("latitude"), kopplo.setting("longitude"))
else url = url .. "events?app=kopplo-os&areas%5B0%5D=" .. enc(county) end
poll{who = "Brottsplatskartan", denied = "Brottsplatskartan was asked too often", url = url, max_body = 262144, use = function(d)
  if type(d.data) ~= "table" then return "not understood" end
  local n, thefts, now, first = 0, 0, kopplo.now(), nil
  for _, x in ipairs(d.data) do
    local t = epoch(x.pubdate_iso8601 or "")
    if t and now - t < 86400 then
      n = n + 1
      local kind = (x.title_type or ""):lower()
      if kind:find("inbrott", 1, true) or kind:find("stöld", 1, true) then thefts = thefts + 1 end
    end
    if t and (not first or t > first.t) then first = {t = t, x = x} end
  end
  local x = first and first.x or {}
  show("day", n, {name = "Events in 24 hours"})
  show("thefts", thefts, {name = "Thefts and burglaries in 24 hours"})
  show("newest", x.title_type or "None", {name = "Newest event"})
  show("where", x.title_location or "None", {name = "Newest event was in"})
  show("time", first and first.t, {name = "Newest event was reported", class = "timestamp"})
end}
