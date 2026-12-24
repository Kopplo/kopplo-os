--@use web
local url = trim(kopplo.setting("url")):gsub("/+$", "")
poll{who = "Jellyfin", denied = "Jellyfin refuses the key", url = url .. "/Sessions?activeWithinSeconds=600", headers = {Authorization = 'MediaBrowser Token="' .. trim(kopplo.setting("key")) .. '"'}, max_body = 262144, use = function(d)
  if #d == 0 and next(d) then return "not understood" end
  local n, list, transcoding = 0, {}, 0
  for _, x in ipairs(d) do
    local i = x.NowPlayingItem
    if type(i) == "table" then
      n = n + 1
      if pick(x, "PlayState.PlayMethod") == "Transcode" then transcoding = transcoding + 1 end
      list[#list + 1] = tostring(x.UserName or "?") .. ": " .. (i.SeriesName and i.SeriesName .. ", " or "") .. tostring(i.Name)
    end
  end
  show("watching", n, {name = "Watching now"})
  show("transcoding", transcoding, {name = "Being converted"})
  show("what", table.concat(list, "; "):sub(1, 200), {name = "What is played"})
end}
