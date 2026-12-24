--@use message
local url, count = trim(kopplo.setting("url")):gsub("/+$", ""), 0
messenger("Send to Matrix", function(text)
  count = count + 1
  -- Each message has a number of its own, so that none comes twice.
  return {url = url .. "/_matrix/client/v3/rooms/" .. enc(trim(kopplo.setting("room"))) .. "/send/m.room.message/k" .. math.floor(kopplo.now() or 0) .. "-" .. count, method = "PUT", headers = {Authorization = "Bearer " .. trim(kopplo.setting("token"))}, json = {msgtype = "m.text", body = text}}
end)
