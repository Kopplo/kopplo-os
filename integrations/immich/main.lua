--@use several
local url = trim(kopplo.setting("url")):gsub("/+$", "")
local head = {["x-api-key"] = trim(kopplo.setting("key"))}
poll{who = "Immich", denied = "Immich refuses the key", ask = several(request), request = function() return {list = {{url = url .. "/api/server/storage", headers = head}, {url = url .. "/api/server/statistics", headers = head}, {url = url .. "/api/server/version", headers = head}}} end, use = function(d)
  if not d[1].diskSizeRaw then return "not understood" end
  show_all(d[1], {{"diskSizeRaw", "disk", "Disk", "GB", "data_size", 1e-9}, {"diskAvailableRaw", "free", "Free space", "GB", "data_size", 1e-9}, {"diskUsagePercentage", "used", "Disk used", "%"}})
  show_all(d[2], {{"photos", "photos", "Photos"}, {"videos", "videos", "Films"}, {"usagePhotos", "photos_size", "Used by photos", "GB", "data_size", 1e-9}, {"usageVideos", "videos_size", "Used by films", "GB", "data_size", 1e-9}})
  local v = d[3]
  if v.major then show("version", string.format("%d.%d.%d", math.floor(v.major), math.floor(v.minor or 0), math.floor(v.patch or 0)), {name = "Version"}) end
end}
