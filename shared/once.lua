-- One question over TCP or UDP, then the connection is closed.
--@use contact
-- once({host=, port=, udp=, send = "text" or function(buffer) return text end, want = function(buffer) return result end, timeout = 5}, function(result, why) end)
-- want: gives the result when all of it has come; until then nil. `next` with several steps: return nil, "text to send now".
local function once(r, done)
  local buffer, link, timer, over = "", nil, nil, false
  local function finish(result, why)
    if over then return end
    over = true
    if timer then kopplo.cancel(timer) end
    if link then kopplo.disconnect(link) end
    done(result, why)
  end
  link = kopplo.connect({host = r.host, port = r.port, udp = r.udp}, function(event, data)
    if over then return end
    if event == "open" then kopplo.send(link, r.send, 0)
    elseif event == "data" then
      buffer = r.udp and data or buffer .. data
      if #buffer > 65536 then return finish(nil, "the answer is too large") end
      local result, more = r.want(buffer)
      if result ~= nil then return finish(result) end
      if more then buffer = "" kopplo.send(link, more, 0) end
    elseif event == "closed" then
      local result = not r.udp and #buffer > 0 and r.want(buffer, true)
      finish(result or nil, data or "closed")
    end
  end)
  if not over then timer = kopplo.after(r.timeout or 5, function() finish(nil, "no answer") end) end
end
