--@use web
local base = "https://api.telegram.org/bot" .. trim(kopplo.setting("token")):gsub("[^%w:_%-]", "") .. "/"
local chat = option("chat") or kopplo.kept("chat")
local looking
kopplo.entity{key = "message", name = "Send a message", type = "text", on_set = function(text)
  if text == "" then return end
  if not chat then return kopplo.log("The message was not sent", "write to your bot in Telegram first") end
  request({url = base .. "sendMessage", json = {chat_id = chat, text = text}}, function(d, res)
    if d and d.ok then
      kopplo.status()
      kopplo.update("message", text)
    else
      kopplo.status("The message was not sent: %s", res.error or "HTTP " .. res.status)
      kopplo.log("The message was not sent", res.error or "HTTP " .. res.status)
    end
  end)
end}
kopplo.update("message", "")
-- The first who writes to the bot is the one who gets the messages. After an hour it looks less often.
local tries = 0
local function look()
  tries = tries + 1
  if chat or (tries > 360 and tries % 30 ~= 0) then return end
  request({url = base .. "getUpdates?limit=1&allowed_updates=%5B%22message%22%5D"}, function(d, res)
    if res.status == 401 or res.status == 404 then return kopplo.status("The login is wrong") end
    if not d or not d.ok then return kopplo.status("%s does not answer: %s", "Telegram", res.error or "HTTP " .. res.status) end
    local id = math.tointeger(tonumber(pick(d, "result.1.message.chat.id")))
    if not id then return kopplo.status("Write something to your bot in Telegram now") end
    chat = tostring(id)
    kopplo.keep("chat", chat)
    kopplo.cancel(looking)
    kopplo.status()
  end)
end
if not chat then
  kopplo.after(1, look)
  looking = kopplo.every(10, look)
end
