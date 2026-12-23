--@use web
local topic, token = trim(kopplo.setting("topic")), option("token")
if topic:find("[^%w_%-]") or #topic > 64 then
  kopplo.status("The topic can have only letters, digits, - and _")
else
  local last = nil
  kopplo.entity{key = "message", name = "Send to the phone", type = "text", on_set = function(text)
    if text == "" then return end
    request({url = "https://ntfy.sh/", headers = token and {Authorization = "Bearer " .. trim(token)} or nil, json = {topic = topic, title = option("title"), message = text}}, function(_, res)
      if res.status == 200 then
        kopplo.status()
        kopplo.update("message", text)
      else
        kopplo.status("The message was not sent: %s", res.error or "HTTP " .. res.status)
        kopplo.log("The message was not sent", res.error or "HTTP " .. res.status)
      end
    end)
  end}
  kopplo.update("message", "")
end
