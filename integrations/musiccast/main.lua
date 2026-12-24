--@use several
--@use media
--@use words
local host = "http://" .. trim(kopplo.setting("address"))
local base, zones, again = host .. "/YamahaExtendedControl/v1/", nil, nil
local ZONE = {main = "", zone2 = "z2_", zone3 = "z3_", zone4 = "z4_"}
local function good(q, done) request(q, function(d, res) if d and d.response_code and d.response_code ~= 0 then return done(nil, {status = 502, error = "error " .. math.floor(d.response_code)}) end done(d, res) end) end
again = poll{who = "The MusicCast device", ask = several(good), request = function()
  if not zones then return {list = {{url = base .. "system/getFeatures"}}} end
  local list = {}
  for i, z in ipairs(zones) do list[i] = {url = base .. z.id .. "/getStatus"} end
  list[#list + 1] = {url = base .. "netusb/getPlayInfo"}
  return {list = list}
end, use = function(d)
  if not zones then
    if type(d[1].zone) ~= "table" then return "not understood" end
    zones = {}
    for _, z in ipairs(d[1].zone) do if ZONE[z.id] then
      local z2 = {id = z.id, max = 100, sources = {}, back = {}, programs = {}, program = {}}
      for _, r in ipairs(type(z.range_step) == "table" and z.range_step or {}) do if r.id == "volume" then z2.max = r.max end end
      for _, x in ipairs(type(z.input_list) == "table" and z.input_list or {}) do local n = said(x) z2.sources[#z2.sources + 1], z2.back[n] = n, x end
      for _, x in ipairs(type(z.sound_program_list) == "table" and z.sound_program_list or {}) do local n = said(x) z2.programs[#z2.programs + 1], z2.program[n] = n, x end
      zones[#zones + 1] = z2
    end end
    if #zones == 0 then zones = nil return "not understood" end
    return kopplo.after(1, again)
  end
  local play = d[#zones + 1] or {}
  for i, z in ipairs(zones) do
    local s, k = d[i], ZONE[z.id]
    local about = k ~= "" and {id = z.id, name = "Zone " .. z.id:sub(5)} or nil
    if s.power then
      local max = s.max_volume or z.max
      local function send(path, name) order({url = base .. path}, name, again, good) end
      local main = k == ""
      player({on = s.power == "on", volume = s.volume and s.volume / max * 100, mute = s.mute, source = s.input and said(s.input), sources = z.sources,
        state = main and (s.power ~= "on" and "Off" or play.input == s.input and ({play = "Playing", pause = "Paused"})[play.playback] or "Idle") or nil,
        title = main and (play.track or "") or nil, artist = main and (play.artist or "") or nil, album = main and (play.album or "") or nil, can = main and {"play", "pause", "stop", "next", "previous"} or nil,
        tell = function(what, v, name)
          if what == "on" then send(z.id .. "/setPower?power=" .. (v and "on" or "standby"), name)
          elseif what == "volume" then send(z.id .. "/setVolume?volume=" .. math.floor(v / 100 * max + 0.5), name)
          elseif what == "mute" then send(z.id .. "/setMute?enable=" .. tostring(v), name)
          elseif what == "source" then send(z.id .. "/setInput?input=" .. z.back[v], name)
          else send("netusb/setPlayback?playback=" .. what, name) end
        end}, k, about)
      if s.sound_program and #z.programs > 0 then show(k .. "program", said(s.sound_program), {name = "Sound program", type = "select", options = z.programs, device = about, on_set = function(v) send(z.id .. "/setSoundProgram?program=" .. z.program[v], "Sound program") end}) end
    end
  end
end}
