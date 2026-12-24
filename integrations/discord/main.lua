--@use message
local url = trim(kopplo.setting("url"))
if not url:find("^https://discord%.com/api/webhooks/%d+/[%w%-_]+$") then kopplo.status("The link must begin with https://discord.com/api/webhooks/") else
messenger("Send to Discord", function(text) return {url = url, json = {content = text:sub(1, 2000), username = option("name")}} end) end
