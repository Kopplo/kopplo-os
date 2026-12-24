--@use several
--@use xml
--@use media
local url, items, again = "http://" .. trim(kopplo.setting("address")) .. "/YamahaRemoteControl/ctrl", nil, nil
local function ask(what, cmd) return {url = url, method = "POST", headers = {["Content-Type"] = "text/xml"}, body = '<YAMAHA_AV cmd="' .. (cmd or "GET") .. '">' .. what .. "</YAMAHA_AV>"} end
local function set(what, name) order(ask("<Main_Zone>" .. what .. "</Main_Zone>", "PUT"), name, again, plain) end
again = poll{who = "The receiver", ask = several(plain), request = function()
  return {list = {ask("<Main_Zone><Basic_Status>GetParam</Basic_Status></Main_Zone>"), not items and ask("<Main_Zone><Input><Input_Sel_Item>GetParam</Input_Sel_Item></Input></Main_Zone>") or nil}}
end, use = function(d)
  local s = d[1].s
  local power = tag(s, "Power")
  if not power then return "not understood" end
  if not items and d[2] and d[2].s then
    items = {}
    for name in d[2].s:gmatch("<Param>(.-)</Param>") do items[#items + 1] = unescape(name) end
  end
  local level = tag(s, "Lvl") or ""
  local v = tonumber(level:match("<Val>(%-?%d+)</Val>"))
  local on = power == "On"
  player({on = on, state = on and "Playing" or "Off", volume = v and math.max(0, math.min(100, 100 + v / 10)), mute = tag(s, "Mute") == "On", source = tag(s, "Input_Sel"), sources = items, tell = function(what, x, name)
    if what == "on" then set("<Power_Control><Power>" .. (x and "On" or "Standby") .. "</Power></Power_Control>", name)
    -- Tenths of a decibel in steps of half a decibel; never above 0 dB.
    elseif what == "volume" then set("<Volume><Lvl><Val>" .. string.format("%d", math.max(-805, math.floor(x - 100) * 10)) .. "</Val><Exp>1</Exp><Unit>dB</Unit></Lvl></Volume>", name)
    elseif what == "mute" then set("<Volume><Mute>" .. (x and "On" or "Off") .. "</Mute></Volume>", name)
    elseif what == "source" then set("<Input><Input_Sel>" .. escape(x) .. "</Input_Sel></Input>", name) end
  end})
end}
