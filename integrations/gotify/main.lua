--@use message
local url = trim(kopplo.setting("url")):gsub("/+$", "")
messenger("Send with Gotify", function(text) return {url = url .. "/message", headers = {["X-Gotify-Key"] = trim(kopplo.setting("token"))}, json = {title = option("title"), message = text, priority = math.floor(option("priority") or 5)}} end)
