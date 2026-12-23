--@use web
kopplo.entity{key = "message", name = "Send to the phone", type = "text", on_set = function(text)
  if text == "" then return end
  request({url = "https://api.pushover.net/1/messages.json", json = {token = trim(kopplo.setting("token")), user = trim(kopplo.setting("user")), title = option("title"), message = text}}, function(d, res)
    if d and d.status == 1 then
      kopplo.status()
      kopplo.update("message", text)
    else
      kopplo.status("The message was not sent: %s", res.error or "HTTP " .. res.status)
      kopplo.log("The message was not sent", res.error or "HTTP " .. res.status)
    end
  end)
end}
kopplo.update("message", "")
