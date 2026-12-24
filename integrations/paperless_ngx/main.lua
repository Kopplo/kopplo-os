--@use several
local url = trim(kopplo.setting("url")):gsub("/+$", "")
local head = {Authorization = "Token " .. trim(kopplo.setting("key")), Accept = "application/json"}
poll{who = "Paperless", denied = "Paperless refuses the token", ask = several(request), request = function() return {list = {{url = url .. "/api/statistics/", headers = head}, {url = url .. "/api/status/", headers = head}}} end, use = function(d)
  if not d[1].documents_total then return "not understood" end
  show_all(d[1], {{"documents_total", "documents", "Documents"}, {"documents_inbox", "inbox", "In the inbox"}, {"character_count", "characters", "Letters in all"}, {"tag_count", "tags", "Tags"}, {"correspondent_count", "correspondents", "Correspondents"}, {"document_type_count", "types", "Kinds of documents"}})
  show_all(d[2], {{"storage.total", "disk", "Disk", "GB", "data_size", 1e-9}, {"storage.available", "free", "Free space", "GB", "data_size", 1e-9}})
  local wrong = {}
  for _, x in ipairs{{"database.status", "database"}, {"tasks.redis_status", "Redis"}, {"tasks.celery_status", "Celery"}, {"tasks.index_status", "index"}, {"tasks.classifier_status", "classifier"}, {"tasks.sanity_check_status", "check of the files"}} do
    if pick(d[2], x[1]) == "ERROR" then wrong[#wrong + 1] = x[2] end
  end
  if d[2].tasks then
    show("fault", #wrong > 0, {name = "Fault", type = "binary_sensor", class = "problem"})
    show("faulty", table.concat(wrong, ", "), {name = "What is wrong"})
  end
end}
