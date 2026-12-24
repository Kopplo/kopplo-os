--@use message
local id = trim(kopplo.setting("id"))
messenger("Send an SMS", function(text) return {url = "https://api.46elks.com/a1/sms", method = "POST", headers = {["Content-Type"] = "application/x-www-form-urlencoded", Authorization = "Basic " .. kopplo.base64(id .. ":" .. trim(kopplo.setting("secret")))}, body = "from=" .. enc(trim(option("from") or "Kopplo")) .. "&to=" .. enc(trim(kopplo.setting("to"))) .. "&message=" .. enc(text)} end)
