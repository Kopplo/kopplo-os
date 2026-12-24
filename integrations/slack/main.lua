--@use message
local url = trim(kopplo.setting("url"))
if not url:find("^https://hooks%.slack%.com/services/[%w/]+$") then kopplo.status("The link must begin with https://hooks.slack.com/services/") else
messenger("Send to Slack", function(text) return {url = url, json = {text = text}} end) end
