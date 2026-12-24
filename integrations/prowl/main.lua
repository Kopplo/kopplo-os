--@use message
local function enc(s) return (tostring(s):gsub("[^%w%-_.~]", function(c) return string.format("%%%02X", c:byte()) end)) end
messenger("Send with Prowl", function(text) return {url = "https://api.prowlapp.com/publicapi/add", headers = {["Content-Type"] = "application/x-www-form-urlencoded"}, body = "apikey=" .. enc(trim(kopplo.setting("key"))) .. "&application=" .. enc(option("title") or "Home") .. "&event=&description=" .. enc(text)} end)
