--@use message
local function enc(s) return (tostring(s):gsub("[^%w%-_.~]", function(c) return string.format("%%%02X", c:byte()) end)) end
messenger("Send SMS", function(text) return {url = "https://rest.clicksend.com/v3/sms/send", headers = {Authorization = "Basic " .. kopplo.base64(trim(kopplo.setting("user")) .. ":" .. trim(kopplo.setting("key")))}, json = {messages = {{source = "kopplo", to = trim(kopplo.setting("to")), body = text}}}} end)
