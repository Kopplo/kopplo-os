--@use web
local url = trim(kopplo.setting("url")):gsub("/+$", "")
poll{who = "Gatus", url = url .. "/api/v1/endpoints/statuses", max_body = 131072, use = function(d)
  if d[1] == nil and next(d) then return "not understood" end
  local down, n = 0, 0
  for _, e in ipairs(d) do
    local last = type(e.results) == "table" and e.results[#e.results]
    if e.key and last then
      n = n + 1
      if not last.success then down = down + 1 end
      if n <= 40 then
        local k = "s_" .. e.key:lower():gsub("[^%w]+", "_"):sub(-24)
        local dev = {id = k, name = (e.group and e.group ~= "" and e.group .. ": " or "") .. (e.name or e.key)}
        show(k, last.success == true, {name = "Up", type = "binary_sensor", class = "connectivity", device = dev})
        show(k .. "_ms", last.duration and math.floor(last.duration / 1e6 + 0.5), {name = "Answers in", unit = "ms", class = "duration", device = dev})
      end
    end
  end
  show("down", down, {name = "Services down"})
  show("count", n, {name = "Services watched"})
end}
