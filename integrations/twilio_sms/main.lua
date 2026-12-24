--@use message
local id = trim(kopplo.setting("id"))
messenger("Send an SMS", function(text) return {url = "https://api.twilio.com/2010-04-01/Accounts/" .. enc(id) .. "/Messages.json", method = "POST", headers = {["Content-Type"] = "application/x-www-form-urlencoded", Authorization = "Basic " .. kopplo.base64(id .. ":" .. trim(kopplo.setting("secret")))}, body = "From=" .. enc(trim(kopplo.setting("from"))) .. "&To=" .. enc(trim(kopplo.setting("to"))) .. "&Body=" .. enc(text)} end)
