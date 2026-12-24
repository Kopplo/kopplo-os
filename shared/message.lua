-- A service that sends messages to people.
--@use web
-- messenger(name, make, good): a text to send, for automations. make(text) gives the request; good(d, res) says whether the service took it,
-- otherwise every answer from 200 to 299 is right.
local function messenger(name, make, good)
  kopplo.entity{key = "message", name = name, type = "text", on_set = function(text)
    if text == "" then return end
    request(make(text), function(d, res)
      local ok = res.status >= 200 and res.status < 300
      if ok and good then ok = good(d, res) end
      if ok then
        kopplo.status()
        kopplo.update("message", text)
      else
        local why = res.error or "HTTP " .. res.status
        kopplo.status("The message was not sent: %s", why)
        kopplo.log("The message was not sent", why)
      end
    end)
  end}
  kopplo.update("message", "")
end
-- Text for an address or a form.
local function enc(s) return (tostring(s):gsub("[^%w%-_.~]", function(c) return string.format("%%%02X", c:byte()) end)) end
