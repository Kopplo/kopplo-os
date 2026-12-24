--@use message
messenger("Send with Pushbullet", function(text) return {url = "https://api.pushbullet.com/v2/pushes", headers = {["Access-Token"] = trim(kopplo.setting("token"))}, json = {type = "note", title = option("title"), body = text}} end)
