--@use web
local base, key = "https://api.hydrawise.com/api/v1/", "api_key=" .. trim(kopplo.setting("key"))
local again
again = poll{who = "Hydrawise", denied = "Hydrawise refuses the key", url = base .. "statusschedule.php?" .. key, use = function(d)
  if type(d.relays) ~= "table" then return tostring(d.error_msg or "not understood") end
  for _, r in ipairs(d.relays) do
    if r.relay_id then
      local k, on = "zone_" .. math.floor(tonumber(r.relay) or 0), tonumber(r.time) == 1
      show(k, on, {name = r.name or "Zone " .. tostring(r.relay), type = "switch", on_set = function(v)
        order({url = base .. "setzone.php?" .. key .. "&action=" .. (v and "run&period_id=999&custom=" .. math.floor(kopplo.setting("minutes")) * 60 or "stop") .. "&relay_id=" .. math.floor(r.relay_id)}, r.name, again)
      end})
      -- 1576800000 stands for "not planned".
      local left = tonumber(r.time) or 0
      show(k .. "_next", (on or left <= 1 or left > 31536000) and 0 or left // 360 / 10, {name = (r.name or k) .. ", waters again in", unit = "h", class = "duration"})
    end
  end
  show("stop", true, {name = "Stop all watering", type = "button", on_set = function() order({url = base .. "setzone.php?" .. key .. "&action=stopall"}, "Stop all watering", again) end})
end}
