--@use web
local ids, n = {}, 0
for l in kopplo.setting("lines"):lower():gmatch("[^,]+") do n = n + 1 ids[n] = trim(l):gsub("%s*line$", ""):gsub("&", "and"):gsub("%s+and%s+", "-"):gsub("[^%w]+", "-") end
poll{who = "TfL", url = "https://api.tfl.gov.uk/Line/" .. table.concat(ids, ",") .. "/Status", max_body = 131072, use = function(d)
  if not (d[1] and d[1].lineStatuses) then return "not understood" end
  local bad = 0
  for _, l in ipairs(d) do
    local worst, k = nil, key_of(l.id)
    for _, s in ipairs(type(l.lineStatuses) == "table" and l.lineStatuses or {}) do if not worst or (tonumber(s.statusSeverity) or 10) < (tonumber(worst.statusSeverity) or 10) then worst = s end end
    if worst then
      local trouble = tonumber(worst.statusSeverity) ~= 10
      if trouble then bad = bad + 1 end
      show(k, worst.statusSeverityDescription, {name = l.name, type = "sensor"})
      show(k .. "_why", type(worst.reason) == "string" and worst.reason or "", {name = l.name .. ", what is wrong", type = "sensor"})
    end
  end
  show("trouble", bad > 0, {name = "Trouble on a line", type = "binary_sensor", class = "problem"})
end}
