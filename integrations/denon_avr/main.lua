--@use wire
--@use media
local SOURCES = {["CD"] = "CD", ["TUNER"] = "Tuner", ["DVD"] = "DVD", ["BD"] = "Blu-ray", ["TV"] = "TV audio", ["SAT/CBL"] = "Cable or satellite", ["MPLAY"] = "Media player", ["GAME"] = "Game", ["PHONO"] = "Phono", ["AUX1"] = "Aux 1", ["AUX2"] = "Aux 2", ["NET"] = "Network", ["BT"] = "Bluetooth", ["USB/IPOD"] = "USB", ["8K"] = "8K"}
local names, back = {}, {}
for k, v in pairs(SOURCES) do names[#names + 1], back[v] = v, k end
table.sort(names)
local w, queue, busy = nil, {}, false
local main, zone, max = {}, {}, 98
-- The receiver loses what comes too fast, so there is a short rest after each command.
local function step()
  local x = table.remove(queue, 1)
  if not x then busy = false return end
  busy = true
  w.send(x .. "\r")
  kopplo.after(0.1, step)
end
local function say(...)
  for _, x in ipairs{...} do if #queue < 40 then queue[#queue + 1] = x end end
  if not busy then step() end
end
-- What the owner changes goes before the questions.
local function now(x) table.insert(queue, 1, x) if not busy then step() end end
-- "505" means 50.5, "50" means 50.
local function level(s) return (#s == 3 and tonumber(s) / 10 or tonumber(s)) / max * 100 end
local function number(v) return string.format("%02d", math.floor(v * max / 100 + 0.5)) end
local function draw(z, prefix, device)
  if z.on == nil then return end
  player({on = z.on, state = z.on and "On" or "Off", volume = z.volume, mute = z.mute, source = z.source and (SOURCES[z.source] or z.source), sources = names, tell = function(what, v)
    local second = prefix ~= nil
    if what == "on" then now(second and (v and "Z2ON" or "Z2OFF") or v and "PWON" or "PWSTANDBY")
    elseif what == "volume" then now((second and "Z2" or "MV") .. number(v))
    elseif what == "mute" then now((second and "Z2MU" or "MU") .. (v and "ON" or "OFF"))
    elseif back[v] then now((second and "Z2" or "SI") .. back[v]) end
  end}, prefix, device)
end
w = wire{who = "The receiver", host = trim(kopplo.setting("address")), port = 23, lines = "\r", ask = function()
  say("PW?", "MV?", "MU?", "SI?", "MS?")
  if option("zone2") then say("Z2?", "Z2MU?") end
end, hear = function(s)
  s = s:gsub("^%s+", "")
  local kind, rest = s:sub(1, 2), s:sub(3)
  if s:find("^MVMAX") then max = tonumber(s:match("(%d+)")) or max if max > 100 then max = max / 10 end return end
  if kind == "PW" then main.on = rest == "ON"
  elseif kind == "MV" and rest:find("^%d+$") then main.volume = level(rest)
  elseif kind == "MU" then main.mute = rest == "ON"
  elseif kind == "SI" then main.source = rest
  elseif kind == "MS" and rest ~= "" and not rest:find("^QUICK") and not rest:find("^SMART") then show("sound_mode", rest:sub(1, 1) .. rest:sub(2):lower(), {name = "Sound mode"})
  elseif kind == "Z2" and option("zone2") then
    if rest == "ON" or rest == "OFF" then zone.on = rest == "ON"
    elseif rest:find("^MU") then zone.mute = rest == "MUON"
    elseif rest:find("^%d+$") then zone.volume = level(rest)
    elseif SOURCES[rest] then zone.source = rest end
    return draw(zone, "z2_", {id = "z2", name = "Zone 2"})
  else return end
  draw(main)
end}
