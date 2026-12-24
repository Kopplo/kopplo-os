--@use web
local base, headers = "https://api.todoist.com/api/v1/", {Authorization = "Bearer " .. trim(kopplo.setting("token"))}
local again = poll{who = "Todoist", denied = "Todoist refuses the token", url = base .. "tasks/filter?limit=50&query=today%20%7C%20overdue", headers = headers, max_body = 131072, use = function(d)
  if type(d.results) ~= "table" then return "not understood" end
  local t, today, late, list = kopplo.time(), 0, 0, {}
  if not t then return end
  local day = string.format("%04d-%02d-%02d", t.year, t.month, t.day)
  for _, x in ipairs(d.results) do
    local due = tostring(pick(x, "due.date") or ""):sub(1, 10)
    if due < day then late = late + 1 else today = today + 1 end
    list[#list + 1] = x.content
  end
  show("today", today, {name = "For today", type = "sensor"})
  show("late", late, {name = "Too late", type = "sensor"})
  show("list", table.concat(list, ", "):sub(1, 250), {name = "The tasks", type = "sensor"})
end}
kopplo.entity{key = "add", name = "Add a task", type = "text", on_set = function(text)
  if text ~= "" then
    order({url = base .. "tasks/quick", json = {text = text}, headers = headers}, "Add a task", again)
    kopplo.update("add", text)
  end
end}
kopplo.update("add", "")
