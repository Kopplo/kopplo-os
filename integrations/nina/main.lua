--@use web
--@use time
local ars = trim(kopplo.setting("region")):gsub("%D", "")
-- Warnings are sent for the whole district; the last seven digits are the town.
ars = ars:sub(1, 5) .. "0000000"
local ignore = trim(option("ignore") or ""):lower()
local RANK = {Minor = 1, Moderate = 2, Severe = 3, Extreme = 4}
local SAY = {[0] = "None", "Minor", "Moderate", "Severe", "Extreme"}
poll{who = "NINA", url = "https://warnung.bund.de/api31/dashboard/" .. ars .. ".json", max_body = 131072, use = function(d)
  if d[1] == nil and next(d) then return "not understood" end
  local n, worst, title, sender = 0, 0, nil, nil
  for _, x in ipairs(d) do
    local w = pick(x, "payload.data") or {}
    local text = pick(x, "i18nTitle.de") or w.headline or ""
    local ends = x.expiresDate and epoch(x.expiresDate)
    if w.valid ~= false and w.msgType ~= "Cancel" and not (ends and ends < kopplo.now()) and (ignore == "" or not text:lower():find(ignore, 1, true)) then
      n = n + 1
      local r = RANK[w.severity] or 1
      if r > worst then worst, title, sender = r, text, w.provider end
    end
  end
  show("warning", n > 0, {name = "Warning", type = "binary_sensor", class = "safety"})
  show("count", n, {name = "Warnings"})
  show("severity", SAY[worst], {name = "Severity"})
  show("headline", title and title:sub(1, 200) or "None", {name = "Most serious warning"})
  show("sender", sender or "None", {name = "Sent by"})
end}
