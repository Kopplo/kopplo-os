--@use web
local url = trim(kopplo.setting("url")):gsub("/+$", "")
poll{who = "Plex", denied = "Plex refuses the token", url = url .. "/status/sessions", headers = {["X-Plex-Token"] = trim(kopplo.setting("key")), Accept = "application/json"}, max_body = 262144, use = function(d)
  local m = d.MediaContainer
  if type(m) ~= "table" then return "not understood" end
  local list, transcoding, band = {}, 0, 0
  for _, x in ipairs(type(m.Metadata) == "table" and m.Metadata or {}) do
    if x.TranscodeSession then transcoding = transcoding + 1 end
    band = band + (tonumber(pick(x, "Session.bandwidth")) or 0)
    list[#list + 1] = tostring(pick(x, "User.title") or "?") .. ": " .. (x.grandparentTitle and x.grandparentTitle .. ", " or "") .. tostring(x.title)
  end
  show("watching", #list, {name = "Watching now"})
  show("transcoding", transcoding, {name = "Being converted"})
  show("bandwidth", band / 1000, {name = "Bandwidth", unit = "Mbit/s", class = "data_rate"})
  show("what", table.concat(list, "; "):sub(1, 200), {name = "What is played"})
end}
