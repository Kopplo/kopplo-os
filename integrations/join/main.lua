--@use message
local function enc(s) return (tostring(s):gsub("[^%w%-_.~]", function(c) return string.format("%%%02X", c:byte()) end)) end
messenger("Send with Join", function(text) return {url = "https://joinjoaomgcd.appspot.com/_ah/api/messaging/v1/sendPush?apikey=" .. enc(trim(kopplo.setting("key"))) .. "&deviceId=" .. enc(trim(kopplo.setting("device"))) .. "&title=" .. enc(option("title") or "Home") .. "&text=" .. enc(text)} end)
