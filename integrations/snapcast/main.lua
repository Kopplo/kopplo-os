--@use wire
local w, n, was = nil, 1, {}
local function say(method, params) n = n + 1 return '{"id":' .. n .. ',"jsonrpc":"2.0","method":"' .. method .. '"' .. (params and ',"params":' .. kopplo.json_encode(params) or "") .. "}\r\n" end
w = wire{who = "Snapcast", host = trim(kopplo.setting("address")), port = math.floor(kopplo.setting("port")), lines = true, ask = function() w.send(say("Server.GetStatus")) end, hear = function(s)
  local x = kopplo.json_decode(s)
  if type(x) ~= "table" then return false end
  if x.method then return kopplo.after(1, w.again) end                    -- something changed: ask for all of it
  local server = type(x.result) == "table" and x.result.server
  if type(server) ~= "table" then return end
  local streams = {}
  for _, st in ipairs(type(server.streams) == "table" and server.streams or {}) do streams[#streams + 1] = tostring(st.id) end
  for _, g in ipairs(type(server.groups) == "table" and server.groups or {}) do
    for _, c in ipairs(type(g.clients) == "table" and g.clients or {}) do
      local f = type(c.config) == "table" and c.config or {}
      local v, k = f.volume or {}, "c" .. tostring(c.id):lower():gsub("%W", ""):sub(-16)
      local name = f.name and f.name ~= "" and f.name or c.host and c.host.name or c.id
      local d, there = {id = k, name = name}, c.connected == true
      show(k .. "_there", there, {name = "Connected", type = "binary_sensor", class = "connectivity", device = d})
      if there then
        was[k] = true
        show(k .. "_volume", v.percent, {name = "Volume", unit = "%", type = "number", min = 0, max = 100, step = 1, device = d, on_set = function(p) order_line(w, say("Client.SetVolume", {id = c.id, volume = {percent = math.floor(p), muted = v.muted == true}}), "Volume") end})
        show(k .. "_mute", v.muted == true, {name = "Muted", type = "switch", device = d, on_set = function(m) order_line(w, say("Client.SetVolume", {id = c.id, volume = {percent = v.percent, muted = m}}), "Muted") end})
        show(k .. "_stream", g.stream_id, {name = "Stream", type = "select", options = streams, device = d, on_set = function(st) order_line(w, say("Group.SetStream", {id = g.id, stream_id = st}), "Stream") end})
      elseif was[k] then kopplo.update(k .. "_volume", nil) end
    end
  end
end}
