--@use contact
local host = trim(kopplo.setting("address"))
local line = contact()
-- The bytes are mixed with the ones before; in front comes their number.
local function mix(s)
  local k, out = 171, {}
  for i = 1, #s do k = k ~ s:byte(i) out[i] = string.char(k) end
  return string.pack(">I4", #s) .. table.concat(out)
end
local function unmix(s)
  local k, out = 171, {}
  for i = 1, #s do local c = s:byte(i) out[i] = string.char(k ~ c) k = c end
  return table.concat(out)
end
-- One question for each connection: these plugs close it themselves after a while.
local function ask(question, done)
  local link, got, over = nil, "", false
  local function finish(d, why)
    if over then return end
    over = true
    if link then kopplo.disconnect(link) end
    done(d, why)
  end
  link = kopplo.connect({host = host, port = 9999}, function(event, data)
    if over then return end
    if event == "open" then kopplo.send(link, mix(kopplo.json_encode(question)), 0)
    elseif event == "data" then
      got = got .. data
      if #got > 16384 then return finish(nil, "damaged answer") end
      if #got >= 4 and #got >= 4 + string.unpack(">I4", got) then
        local d = kopplo.json_decode(unmix(got:sub(5, 4 + string.unpack(">I4", got))))
        finish(type(d) == "table" and d or nil, "damaged answer")
      end
    else finish(nil, data or "closed") end
  end)
  kopplo.after(6, function() finish(nil, "no answer") end)
end
local read
local function switch(on, child)
  ask({context = child and {child_ids = {child}} or nil, system = {set_relay_state = {state = on and 1 or 0}}}, function(d, why)
    local code = d and d.system and d.system.set_relay_state and d.system.set_relay_state.err_code
    if code ~= 0 then kopplo.log("The device did not accept the change", "On", why) end
    kopplo.after(1, read)
  end)
end
local busy, wait = false, 0
local function part(a, fine, coarse) local x = tonumber(a[fine]) if x then return x / 1000 end return tonumber(a[coarse]) end
read = function()
  if busy then return end
  if wait > 0 then wait = wait - 1 return end
  busy, wait = true, line.rest()
  ask({system = {get_sysinfo = {}}, emeter = {get_realtime = {}}}, function(d, why)
    busy = false
    local s = d and type(d.system) == "table" and d.system.get_sysinfo
    if type(s) ~= "table" then return line.failed("The plug does not answer: %s", why or "not understood") end
    local e = type(d.emeter) == "table" and type(d.emeter.get_realtime) == "table" and d.emeter.get_realtime or {}
    if s.relay_state then show("on", s.relay_state == 1, {name = "On", type = "switch", on_set = function(on) switch(on) end}) end
    for i, c in ipairs(type(s.children) == "table" and s.children or {}) do
      if type(c) == "table" and c.id then
        local id = #tostring(c.id) > 10 and c.id or (s.deviceId or "") .. c.id
        show("on" .. i, c.state == 1, {name = c.alias or "Outlet " .. i, type = "switch", on_set = function(on) switch(on, id) end})
      end
    end
    show("power", part(e, "power_mw", "power"), {name = "Power", unit = "W", class = "power"})
    show("energy", part(e, "total_wh", "total"), {name = "Energy", unit = "kWh", class = "energy"})
    show("voltage", part(e, "voltage_mv", "voltage"), {name = "Voltage", unit = "V", class = "voltage"})
    show("current", part(e, "current_ma", "current"), {name = "Current", unit = "A", class = "current"})
    show("signal", tonumber(s.rssi), {name = "Wi-Fi signal", unit = "dBm", class = "signal_strength"})
    line.ok()
  end)
end
kopplo.after(1, read)
kopplo.every(option("interval") or 20, read)
