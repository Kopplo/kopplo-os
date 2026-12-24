--@use message
local function enc(s) return (tostring(s):gsub("[^%w%-_.~]", function(c) return string.format("%%%02X", c:byte()) end)) end
messenger("Send SMS", function(text) return {url = "https://smsapi.free-mobile.fr/sendmsg?user=" .. enc(trim(kopplo.setting("user"))) .. "&pass=" .. enc(trim(kopplo.setting("key"))) .. "&msg=" .. enc(text)} end)
