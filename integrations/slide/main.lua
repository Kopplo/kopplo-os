--@use digest
--@use web
local base, again = "http://" .. trim(kopplo.setting("address")) .. "/rpc/Slide.", nil
local code = trim(option("password") or "")
local ask = code ~= "" and digest("user", code) or request
local function send(what, body, name) order({url = base .. what, method = "POST", json = body or {}}, name, again, ask) end
again = poll{who = "The Slide", denied = "The Slide wants its device code", ask = ask, request = function() return {url = base .. "GetInfo", method = "POST", json = {}} end, use = function(d)
  if type(d.pos) ~= "number" then return "not understood" end
  -- The motor counts from open to closed; here 100 % is open, as for other blinds.
  show("position", math.floor((1 - math.max(0, math.min(1, d.pos))) * 100 + 0.5), {name = "Open", unit = "%", class = "curtain", type = "number", min = 0, max = 100, step = 1, on_set = function(v) send("SetPos", {pos = 1 - v / 100}, "Open") end})
  for _, b in ipairs{{"open", "Open", 0}, {"close", "Close", 1}} do show(b[1], true, {name = b[2], type = "button", on_set = function() send("SetPos", {pos = b[3]}, b[2]) end}) end
  show("stop", true, {name = "Stop", type = "button", on_set = function() send("Stop", nil, "Stop") end})
  if d.touch_go ~= nil then show("touch", d.touch_go == true, {name = "Moves when pulled", type = "switch", on_set = function(v) send("Config", {touch_go = v}, "Moves when pulled") end}) end
end}
