--@use web
local country, region, works, list, year = kopplo.setting("country"), trim(option("region") or ""), {}, {}, nil
for d in kopplo.setting("days"):gmatch("%d") do works[tonumber(d)] = true end

local function free_of_own(day) return ("," .. (kopplo.setting("free") or ""):gsub("%s", "") .. ","):find("," .. day:sub(6) .. ",", 1, true) ~= nil end
local function look()
  local t = kopplo.time()
  if not t or not year then return end
  local function day(n)                                                   -- noon, so that summer time does not matter
    local x = kopplo.time(t.midnight + 43200 + n * 86400)
    return string.format("%04d-%02d-%02d", x.year, x.month, x.day), x
  end
  local function work(n) local d, x = day(n) return works[x.wday] == true and not list[d] and not free_of_own(d) end
  show("today", work(0), {name = "Workday today", type = "binary_sensor"})
  show("tomorrow", work(1), {name = "Workday tomorrow", type = "binary_sensor"})
  show("holiday", list[(day(0))] or "", {name = "Holiday today", type = "text"})
  for n = 1, 366 do
    local d, x = day(n)
    if list[d] then
      show("next", list[d], {name = "Next holiday", type = "text"})
      show("next_day", x.midnight, {name = "Next holiday is on", class = "timestamp"})
      show("days", n, {name = "Days until then", unit = "d", class = "duration"})
      break
    end
  end
end
local again
again = poll{who = "The list of holidays", every = 43200, request = function()
  local t = kopplo.time()
  if not t then return {skip = true} end
  return {url = "https://date.nager.at/api/v3/PublicHolidays/" .. (year == t.year and t.year + 1 or t.year) .. "/" .. country}
end, use = function(d)
  if #d == 0 then return "not understood" end
  local t = kopplo.time()
  for _, x in ipairs(d) do
    local here = x.global ~= false
    for _, c in ipairs(type(x.counties) == "table" and x.counties or {}) do here = here or c == region end
    local public = type(x.types) ~= "table"
    for _, k in ipairs(public and {} or x.types) do public = public or k == "Public" end
    if here and public then list[tostring(x.date)] = tostring(x.localName or x.name) end
  end
  local first = not year
  year = t.year
  if first then kopplo.after(5, again) end                    -- next year too, for the days around New Year
  look()
end}
kopplo.every(300, look)
