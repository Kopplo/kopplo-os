-- A device with a connection of its own that stays open: TCP, UDP or a WebSocket.
--@use contact
-- local w = wire{who = "The speaker", host =, port =, udp =, websocket = "/path", protocol =, lines = true, every = 30,
--                open = function() end, hear = function(data, type) end, ask = function() end, keys =}
-- open: after connecting, such as to log in. hear: what comes; with lines = true one line at a time, or up to the text in `lines`. It returns a text when
-- the answer is wrong. ask: every so many seconds. When nothing is heard for three rounds, the connection is made again.
-- w.send(text, type) gives false when it is not open; w.again() asks at once; w.failed(text, ...) tells the owner; w.close() connects anew.
local function wire(p)
  local line, w = contact(p.keys), {}
  local link, rest, wait, silent = nil, "", 5, 0
  local open
  local function lost(why)
    local old = link
    link = nil
    if old then kopplo.disconnect(old) end
    if why then line.failed(p.who .. " does not answer: %s", why) end
    kopplo.after(wait, function() if not link then open() end end)
    wait = math.min(wait * 2, 300)
  end
  function open()
    rest, silent = "", 0
    local mine
    local function hear(data, type)
      if link ~= mine then return end
      local wrong = p.hear(data, type)
      if wrong then line.failed(p.who .. " does not answer: %s", wrong) elseif wrong == nil then silent, wait = 0, 5 line.ok() end
    end
    mine = kopplo.connect({host = p.host, port = p.port, udp = p.udp, websocket = p.websocket, protocol = p.protocol}, function(event, data, type)
      if link ~= mine then return end
      if event == "open" then
        if p.open then p.open() end
        if p.ask then p.ask() end
      elseif event == "data" then
        if not p.lines then return hear(data, type) end
        rest = rest .. data
        local stop = p.lines == true and "\n" or p.lines
        while true do
          local at, to = rest:find(stop, 1, true)
          if not at then break end
          local row = rest:sub(1, at - 1)
          rest = rest:sub(to + 1)
          if p.lines == true then row = row:gsub("\r$", "") end
          hear(row, type)
          if link ~= mine then return end
        end
        if #rest > 32768 then rest = "" end
      elseif event == "closed" then lost(data or "closed") end
    end)
    link = mine
  end
  function w.send(text, type) return link ~= nil and kopplo.send(link, text, type or p.websocket and 1 or 0) ~= false end
  function w.again() if link and p.ask then p.ask() end end
  function w.close() if link then lost() end end
  w.failed, w.now = line.failed, line.now
  kopplo.after(p.first or 1, open)
  kopplo.every(p.every or option("interval") or 30, function()
    if not link then return end
    silent = silent + 1
    if silent > 3 then return lost("no answer") end
    if p.ask then p.ask() end
  end)
  return w
end
-- order_line(w, text, name): sends a change, and says so in the log when nobody is there.
local function order_line(w, text, name, type)
  if not w.send(text, type) then return kopplo.log("The device did not accept the change", name, "no connection") end
  kopplo.after(1, w.again)
end
