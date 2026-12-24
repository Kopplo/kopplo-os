--@use message
local function enc(s) return (tostring(s):gsub("[^%w%-_.~]", function(c) return string.format("%%%02X", c:byte()) end)) end
messenger("Send to IFTTT", function(text) return {url = "https://maker.ifttt.com/trigger/" .. enc(trim(kopplo.setting("event"))) .. "/with/key/" .. enc(trim(kopplo.setting("key"))), json = {value1 = text}} end)
