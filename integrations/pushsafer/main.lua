--@use message
local function enc(s) return (tostring(s):gsub("[^%w%-_.~]", function(c) return string.format("%%%02X", c:byte()) end)) end
messenger("Send with Pushsafer", function(text) return {url = "https://www.pushsafer.com/api", headers = {["Content-Type"] = "application/x-www-form-urlencoded"}, body = "k=" .. enc(trim(kopplo.setting("key"))) .. "&d=" .. enc(trim(option("device") or "")) .. "&t=" .. enc(option("title") or "Home") .. "&m=" .. enc(text)} end)
