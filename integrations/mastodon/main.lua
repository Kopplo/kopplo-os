--@use web
local url = trim(kopplo.setting("url")):gsub("/+$", "")
local head = {Authorization = "Bearer " .. trim(kopplo.setting("token"))}
local SEE = {["Only you"] = "direct", Followers = "private", Everyone = "public"}
kopplo.entity{key = "post", name = "Write a post", type = "text", on_set = function(text)
  if trim(text) == "" then return end
  order({url = url .. "/api/v1/statuses", headers = head, json = {status = text, visibility = SEE[kopplo.setting("who")]}}, "Post")
end}
kopplo.update("post", "")
poll{who = "Mastodon", denied = "Mastodon refuses the token", url = url .. "/api/v1/accounts/verify_credentials", headers = head, use = function(d)
  if d.followers_count == nil then return "not understood" end
  show_all(d, {{"followers_count", "followers", "Followers"}, {"following_count", "following", "Following"}, {"statuses_count", "posts", "Posts"}})
end}
