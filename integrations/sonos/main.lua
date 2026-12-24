--@use xml
--@use several
--@use media
local address = trim(kopplo.setting("address"))
local here = "http://" .. address .. ":1400"
local leader, again = here, nil
local PLACE = {AVTransport = "/MediaRenderer/AVTransport/Control", RenderingControl = "/MediaRenderer/RenderingControl/Control", ZoneGroupTopology = "/ZoneGroupTopology/Control"}
local function call(base, service, action, inner)
  return {url = base .. PLACE[service], method = "POST", headers = {["Content-Type"] = 'text/xml; charset="utf-8"', SOAPACTION = '"urn:schemas-upnp-org:service:' .. service .. ":1#" .. action .. '"'}, max_body = 131072,
    body = '<?xml version="1.0"?><s:Envelope xmlns:s="http://schemas.xmlsoap.org/soap/envelope/" s:encodingStyle="http://schemas.xmlsoap.org/soap/encoding/"><s:Body><u:' .. action .. ' xmlns:u="urn:schemas-upnp-org:service:' .. service .. ':1">' .. (service ~= "ZoneGroupTopology" and "<InstanceID>0</InstanceID>" or "") .. (inner or "") .. "</u:" .. action .. "></s:Body></s:Envelope>"}
end
local function sound(action, inner, name) order(call(here, "RenderingControl", action, inner), name, again, plain) end
local STATE = {PLAYING = "Playing", PAUSED_PLAYBACK = "Paused", STOPPED = "Idle", TRANSITIONING = "Playing"}
local DO = {play = {"Play", "<Speed>1</Speed>"}, pause = {"Pause"}, stop = {"Stop"}, next = {"Next"}, previous = {"Previous"}}
again = poll{who = "The speaker", ask = function(_, done)
  -- In a group one speaker leads, and only that one knows what is playing. So the leader is looked for first.
  plain(call(here, "ZoneGroupTopology", "GetZoneGroupState"), function(d, res)
    if not d then return done(nil, res) end
    local groups, room, members = tag(d.s, "ZoneGroupState") or "", nil, 0
    leader = here
    for g, a in each(groups, "ZoneGroup") do
      local mine, chief, n = false, nil, 0
      for m in g:gmatch("<ZoneGroupMember%s[^>]*>") do
        local at = attr(m, "Location")
        local ip = at and at:match("//([^:/]+)")
        if attr(m, "Invisible") ~= "1" then n = n + 1 end
        if ip == address then mine, room = true, attr(m, "ZoneName") end
        if attr(m, "UUID") == attr(a, "Coordinator") and ip then chief = "http://" .. ip .. ":1400" end
      end
      if mine then leader, members = chief or here, n end
    end
    several(plain)({list = {call(here, "RenderingControl", "GetVolume", "<Channel>Master</Channel>"), call(here, "RenderingControl", "GetMute", "<Channel>Master</Channel>"), call(leader, "AVTransport", "GetTransportInfo"), call(leader, "AVTransport", "GetPositionInfo"),
      call(here, "RenderingControl", "GetBass"), call(here, "RenderingControl", "GetTreble")}}, function(x, r) if x then x.room, x.members = room, members end done(x, r) end)
  end)
end, request = function() return {} end, use = function(d)
  local volume = tonumber(tag(d[1].s or "", "CurrentVolume"))
  if not volume then return "not understood" end
  local info = unescape(tag(d[4].s or "", "TrackMetaData") or "")
  local uri = tag(d[4].s or "", "TrackURI") or ""
  local state = STATE[tag(d[3].s or "", "CurrentTransportState") or ""]
  player{volume = volume, mute = tag(d[2].s or "", "CurrentMute") == "1", state = state or "Idle",
    title = uri:find("^x%-sonos%-htastream") and "TV" or uri:find("^x%-rincon%-stream") and "Line in" or tag(info, "dc:title") or "", artist = tag(info, "dc:creator") or "", album = tag(info, "upnp:album") or "",
    can = {"play", "pause", "stop", "next", "previous"}, tell = function(what, v, name)
      if what == "volume" then sound("SetVolume", "<Channel>Master</Channel><DesiredVolume>" .. math.floor(v) .. "</DesiredVolume>", name)
      elseif what == "mute" then sound("SetMute", "<Channel>Master</Channel><DesiredMute>" .. (v and 1 or 0) .. "</DesiredMute>", name)
      else order(call(leader, "AVTransport", DO[what][1], DO[what][2]), name, again, plain) end
    end}
  for i, x in ipairs{{"bass", "Bass", "SetBass", "DesiredBass"}, {"treble", "Treble", "SetTreble", "DesiredTreble"}} do
    local now = tonumber(tag(d[4 + i].s or "", i == 1 and "CurrentBass" or "CurrentTreble"))
    if now then show(x[1], now, {name = x[2], type = "number", min = -10, max = 10, step = 1, on_set = function(v) sound(x[3], "<" .. x[4] .. ">" .. math.floor(v) .. "</" .. x[4] .. ">", x[2]) end}) end
  end
  show("room", d.room, {name = "Room"})
  if d.members > 0 then show("grouped", d.members > 1, {name = "In a group", type = "binary_sensor"}) end
end}
