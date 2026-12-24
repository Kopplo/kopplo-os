--@use web
local url = trim(kopplo.setting("url")):gsub("/+$", "")
poll{who = "Nextcloud", denied = "Nextcloud refuses the login", url = url .. "/ocs/v2.php/apps/serverinfo/api/v1/info?format=json&skipApps=false&skipUpdate=true", headers = {["OCS-APIRequest"] = "true", Authorization = "Basic " .. kopplo.base64(trim(kopplo.setting("user")) .. ":" .. trim(kopplo.setting("password")))}, use = function(d)
  local x = pick(d, "ocs.data")
  if type(x) ~= "table" or not x.nextcloud then return "not understood" end
  show_all(x, {{"nextcloud.system.version", "version", "Version"}, {"nextcloud.system.freespace", "free", "Free space", "GB", "data_size", 1e-9}, {"nextcloud.storage.num_files", "files", "Files"}, {"nextcloud.storage.num_users", "users", "Users"}, {"activeUsers.last5minutes", "active_now", "Active in 5 minutes"}, {"activeUsers.last1hour", "active_hour", "Active in an hour"}, {"activeUsers.last24hours", "active_day", "Active in a day"},
    {"nextcloud.shares.num_shares", "shares", "Shares"}, {"nextcloud.system.cpuload.1", "load", "Load"}, {"nextcloud.system.apps.num_updates_available", "updates", "Updates of apps"}, {"server.database.size", "database", "Database", "MB", "data_size", 1e-6}})
  local total, free = tonumber(pick(x, "nextcloud.system.mem_total")), tonumber(pick(x, "nextcloud.system.mem_free"))
  if total and total > 0 and free then show("memory", math.floor(1000 - free / total * 1000 + 0.5) / 10, {name = "Memory used", unit = "%"}) end
end}
