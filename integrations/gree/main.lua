--@use contact
local host = trim(kopplo.setting("address"))
-- What it says is locked with a key; the first key is the same for all. Newer ones use another way to lock ("gcm").
local FIRST = {ecb = "a3K8Bx%2r8Y7#xDh", gcm = "{yxAHAY_Lm6pbC/<"}
local NONCE, ALSO = "T@xDIgZQl^c", "qualcomm-test"
local line, link, mac, key, way, missed, ask = contact(), nil, nil, nil, "ecb", 0, nil
local function lock(k, s)
  if way == "ecb" then return {pack = kopplo.base64(kopplo.aes({mode = "ecb", key = k, pad = true}, s))} end
  local x = kopplo.aes({mode = "gcm", key = k, iv = NONCE, also = ALSO}, s)
  return {pack = kopplo.base64(x:sub(1, -17)), tag = kopplo.base64(x:sub(-16))}
end
local function unlock(k, d)
  local s = kopplo.base64(d.pack, true)
  if not s then return end
  if d.tag then s = kopplo.aes({mode = "gcm", key = k, iv = NONCE, also = ALSO, open = true}, s .. (kopplo.base64(d.tag, true) or ""))
  else s = kopplo.aes({mode = "ecb", key = k, open = true}, s) end
  -- After the last bracket stand filling letters.
  s = s and s:match("^(.*})")
  local x = s and kopplo.json_decode(s)
  return type(x) == "table" and x or nil
end
local function send(k, i, inner)
  if not link then return end
  local x = lock(k, kopplo.json_encode(inner))
  kopplo.send(link, '{"cid":"app","i":' .. i .. ',"t":"pack","uid":0,"tcid":"' .. mac .. '","pack":"' .. x.pack .. '"' .. (x.tag and ',"tag":"' .. x.tag .. '"' or "") .. "}", 0)
end
local COLS = {"Pow", "Mod", "SetTem", "TemSen", "WdSpd", "Lig", "SwUpDn", "SwingLfRig", "Quiet", "Tur", "Air", "Blo", "Health", "SvSt", "SwhSlp"}
local MODES, FANS = {[0] = "Automatic", "Cool", "Dry", "Fan", "Heat"}, {[0] = "Automatic", "Low", "Medium low", "Medium", "Medium high", "High"}
local UP = {[0] = "Default", "Swing", "Upper", "Upper middle", "Middle", "Lower middle", "Lower"}
local SIDE = {[0] = "Default", "Swing", "Left", "Left middle", "Middle", "Right middle", "Right"}
local function list(t) local l = {} for i = 0, #t do l[#l + 1] = t[i] end return l end
local function change(set)
  local opt, p = {}, {}
  for k, v in pairs(set) do opt[#opt + 1], p[#p + 1] = k, v end
  send(key, 0, {t = "cmd", mac = mac, opt = opt, p = p})
  kopplo.after(1, ask)
end
local function choose(k, v, names, col, name) if v and names[v] then show(k, names[v], {name = name, type = "select", options = list(names), on_set = function(to) for i, n in pairs(names) do if n == to then change{[col] = i} end end end}) end end
local function use(v)
  show("on", v.Pow == 1, {name = "On", type = "switch", on_set = function(x) change{Pow = x and 1 or 0} end})
  choose("mode", v.Mod, MODES, "Mod", "Mode")
  -- Most tell the temperature with 40 added, so that it is never below nothing.
  local t = tonumber(v.TemSen)
  if t and t ~= 0 then show("temperature", t >= 40 and t - 40 or t, {name = "Room temperature", unit = "°C", class = "temperature"}) end
  show("set", tonumber(v.SetTem), {name = "Set temperature", unit = "°C", class = "temperature", type = "number", min = 16, max = 30, step = 1, on_set = function(x) change{SetTem = math.floor(x), TemUn = 0} end})
  choose("fan", v.WdSpd, FANS, "WdSpd", "Fan")
  choose("flap", v.SwUpDn, UP, "SwUpDn", "Flap, up and down")
  choose("flap_side", v.SwingLfRig, SIDE, "SwingLfRig", "Flap, sideways")
  for _, x in ipairs{{"Lig", "display", "Light on the panel"}, {"Quiet", "quiet", "Quiet"}, {"Tur", "turbo", "Turbo"}, {"Air", "fresh_air", "Fresh air"}, {"Blo", "dry_out", "Dries itself after"}, {"Health", "ionizer", "Air cleaning"}, {"SvSt", "saving", "Saving"}, {"SwhSlp", "sleep", "Sleep"}} do
    if tonumber(v[x[1]]) then show(x[2], v[x[1]] ~= 0, {name = x[3], type = "switch", on_set = function(to) change{[x[1]] = to and (x[1] == "Quiet" and 2 or 1) or 0} end}) end
  end
end
local function hear(data)
  local d = kopplo.json_decode(data)
  if type(d) ~= "table" or type(d.pack) ~= "string" then return end
  local x = key and unlock(key, d) or unlock(FIRST[d.tag and "gcm" or "ecb"], d)
  if not x then return end
  if x.t == "dev" then
    mac, way = tostring(x.mac or x.cid or d.cid), way
    send(FIRST[way], 1, {t = "bind", mac = mac, uid = 0})
  elseif x.t == "bindok" and type(x.key) == "string" then
    key = x.key
    kopplo.after(0.2, ask)
  elseif x.t == "dat" and type(x.cols) == "table" and type(x.dat) == "table" then
    local v = {}
    for i, c in ipairs(x.cols) do v[c] = x.dat[i] end
    if v.Pow == nil then return end
    missed = 0
    use(v)
    line.ok()
  end
end
local function open()
  local mine
  mine = kopplo.connect({host = host, port = 7000, udp = true}, function(event, data)
    if event == "data" then hear(data) elseif event == "closed" and link == mine then link = nil end
  end)
  link = mine
end
function ask()
  if key then send(key, 0, {t = "status", mac = mac, cols = COLS}) end
end
local function poll()
  if missed >= 2 then
    line.failed("The air conditioner does not answer: %s", "no answer")
    -- It may have been given another key; and it may lock in the other way.
    if mac and not key then way = way == "ecb" and "gcm" or "ecb" end
    key = nil
  end
  missed = missed + 1
  if not link then open() end
  kopplo.after(0.2, function() if key then ask() elseif link then kopplo.send(link, '{"t":"scan"}', 0) end end)
end
kopplo.after(1, poll)
kopplo.every(option("interval") or 30, poll)
