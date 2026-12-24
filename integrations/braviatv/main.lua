--@use several
--@use media
local host = "http://" .. trim(kopplo.setting("address"))
local key, again = trim(kopplo.setting("key")), nil
local function call(place, method, params) return {url = host .. "/sony/" .. place, headers = {["X-Auth-PSK"] = key, ["Content-Type"] = "application/json"}, body = '{"method":"' .. method .. '","id":1,"version":"1.0","params":[' .. (params and kopplo.json_encode(params) or "") .. "]}"} end
again = poll{who = "The TV", denied = "The TV refuses the key", ask = several(request), request = function() return {list = {call("system", "getPowerStatus"), call("audio", "getVolumeInformation"), call("avContent", "getPlayingContentInfo"), call("avContent", "getCurrentExternalInputsStatus")}} end, use = function(d)
  local power = pick(d, "1.result.1.status")
  if not power then return "not understood" end
  local on, sound, now = power == "active", nil, pick(d, "3.result.1") or {}
  for _, x in ipairs(pick(d, "2.result.1") or {}) do if x.target == "speaker" or not sound then sound = x end end
  local names, uris, source = {}, {}, nil
  for _, x in ipairs(pick(d, "4.result.1") or {}) do
    local n = x.label and x.label ~= "" and x.label or x.title
    if n and x.uri and not uris[n] then
      names[#names + 1], uris[n] = n, x.uri
      if now.uri and now.uri:match("^[^?]+%?[^&]*") == x.uri:match("^[^?]+%?[^&]*") then source = n end
    end
  end
  local max = sound and sound.maxVolume and sound.maxVolume > 0 and sound.maxVolume or 100
  player{on = on, state = on and "On" or "Off", volume = sound and sound.volume / max * 100, mute = sound and sound.mute, title = on and (now.programTitle or now.title) or "", source = on and source or nil, sources = names, tell = function(what, v, name)
    if what == "on" then order(call("system", "setPowerStatus", {status = v}), name, again)
    elseif what == "volume" then order(call("audio", "setAudioVolume", {target = "speaker", volume = tostring(math.floor(v / 100 * max + 0.5))}), name, again)
    elseif what == "mute" then order(call("audio", "setAudioMute", {status = v}), name, again)
    elseif uris[v] then order(call("avContent", "setPlayContent", {uri = uris[v]}), name, again) end
  end}
end}
