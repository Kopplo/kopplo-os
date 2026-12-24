--@use web
--@use media
local host = "http://" .. trim(kopplo.setting("address"))
local user, again = trim(kopplo.setting("user") or ""), nil
local head = user ~= "" and {Authorization = "Basic " .. kopplo.base64(user .. ":" .. (kopplo.setting("password") or ""))} or nil
local function send(path, name) order({url = host .. "/api/" .. path, headers = head}, name, again) end
again = poll{who = "The receiver", denied = "The receiver refuses the login", url = host .. "/api/statusinfo", headers = head, use = function(d)
  if d.inStandby == nil then return "not understood" end
  local on = tostring(d.inStandby) ~= "true"
  player{on = on, state = on and "On" or "Off", volume = tonumber(d.volume), mute = d.muted == true, source = on and d.currservice_station or "", title = on and d.currservice_name ~= "N/A" and d.currservice_name or "", tell = function(what, v, name)
    if what == "on" then send("powerstate?newstate=" .. (v and 4 or 5), name) elseif what == "volume" then send("vol?set=set" .. math.floor(v), name) elseif v ~= d.muted then send("vol?set=mute", name) end
  end}
  show("ends", on and d.currservice_end or "", {name = "Program ends"})
  show("recording", tostring(d.isRecording) == "true", {name = "Recording", type = "binary_sensor", class = "running"})
  show("channel_up", true, {name = "Next channel", type = "button", on_set = function() send("remotecontrol?command=402", "Next channel") end})
  show("channel_down", true, {name = "Previous channel", type = "button", on_set = function() send("remotecontrol?command=403", "Previous channel") end})
end}
