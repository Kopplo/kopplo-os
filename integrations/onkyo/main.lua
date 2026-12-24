--@use wire
--@use media
local SOURCES = {["00"] = "Video 1", ["01"] = "Cable or satellite", ["02"] = "Game", ["03"] = "Aux", ["05"] = "PC", ["10"] = "Blu-ray", ["11"] = "Streaming box", ["12"] = "TV", ["22"] = "Phono", ["23"] = "CD", ["24"] = "FM", ["25"] = "AM", ["29"] = "USB", ["2B"] = "Network", ["2E"] = "Bluetooth"}
local names, back = {}, {}
for k, v in pairs(SOURCES) do names[#names + 1], back[v] = v, k end
table.sort(names)
local max, w, rest = option("max") or 80, nil, ""
local main, zone = {}, {}
local function say(c)
  c = "!1" .. c .. "\r\n"
  w.send("ISCP" .. string.pack(">I4I4", 16, #c) .. "\1\0\0\0" .. c)
end
-- The same commands have other names for zone 2.
local MAIN, SECOND = {power = "PWR", volume = "MVL", mute = "AMT", source = "SLI"}, {power = "ZPW", volume = "ZVL", mute = "ZMT", source = "SLZ"}
local function draw(z, words, prefix, device)
  if z.on == nil then return end
  local first = words == MAIN
  player({on = z.on, state = not z.on and "Off" or first and z.playing or "On", volume = z.volume, mute = z.mute, source = SOURCES[z.source or ""], sources = names, title = first and (z.title or "") or nil, artist = first and (z.artist or "") or nil, album = first and (z.album or "") or nil, can = first and {"play", "pause", "stop", "next", "previous"} or nil, tell = function(what, v)
    if what == "on" then say(words.power .. (v and "01" or "00"))
    elseif what == "volume" then say(words.volume .. string.format("%02X", math.floor(v * max / 100 + 0.5)))
    elseif what == "mute" then say(words.mute .. (v and "01" or "00"))
    elseif what == "source" then say(words.source .. back[v])
    else say("NTC" .. ({play = "PLAY", pause = "PAUSE", stop = "STOP", next = "TRUP", previous = "TRDN"})[what]) end
  end}, prefix, device)
end
local function row(s)
  local c, v = s:sub(1, 3), s:sub(4)
  for i, words in ipairs{MAIN, SECOND} do
    local z = i == 1 and main or zone
    if c == words.power then z.on = v == "01"
    elseif c == words.volume then z.volume = tonumber(v, 16) and tonumber(v, 16) / max * 100
    elseif c == words.mute then z.mute = v == "01"
    elseif c == words.source then z.source = v:upper() end
  end
  if c == "NTI" then main.title = v elseif c == "NAT" then main.artist = v elseif c == "NAL" then main.album = v
  elseif c == "NST" then main.playing = ({P = "Playing", p = "Paused", S = "Idle"})[v:sub(1, 1)] end
  draw(main, MAIN)
  if option("zone2") then draw(zone, SECOND, "z2_", {id = "z2", name = "Zone 2"}) end
end
w = wire{who = "The receiver", host = trim(kopplo.setting("address")), port = 60128, open = function() rest = "" end, ask = function()
  for _, c in ipairs{"PWR", "MVL", "AMT", "SLI", "NTI", "NAT", "NAL", "NST"} do say(c .. "QSTN") end
  if option("zone2") then for _, c in ipairs{"ZPW", "ZVL", "ZMT", "SLZ"} do say(c .. "QSTN") end end
end, hear = function(s)
  rest = rest .. s
  while #rest >= 16 do
    if rest:sub(1, 4) ~= "ISCP" then rest = "" return "not understood" end
    local head, size = string.unpack(">I4I4", rest, 5)
    if head > 64 or size > 16384 then rest = "" return "not understood" end
    if #rest < head + size then return end
    local text = rest:sub(head + 1, head + size):match("^!1([^\26\r\n]*)")
    rest = rest:sub(head + size + 1)
    if text and not text:find("N/A$") then row(text) end
  end
end}
