--@use message
local url, list = trim(kopplo.setting("url")):gsub("/+$", ""), {}
for x in kopplo.setting("to"):gmatch("[^,]+") do list[#list + 1] = trim(x) end
messenger("Send with Signal", function(text) return {url = url .. "/v2/send", timeout = 30, json = {message = text, number = trim(kopplo.setting("from")), recipients = list}} end)
