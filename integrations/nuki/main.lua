--@use web
--@use time
local host = "http://" .. trim(kopplo.setting("address")) .. ":" .. math.floor(option("port") or 8080)
local token, again, round = trim(kopplo.setting("token")), nil, 0
-- The token itself never goes over the network: only a print of it with the time and a random number.
local function address(path)
  round = round % 65535 + 1
  local t = stamp(kopplo.now() or 0)
  return host .. path .. "ts=" .. t .. "&rnr=" .. round .. "&hash=" .. kopplo.hash("sha256", t .. "," .. round .. "," .. token, nil, "hex")
end
local LOCK = {[0] = "Not calibrated", [1] = "Locked", [2] = "Unlocking", [3] = "Unlocked", [4] = "Locking", [5] = "Open", [6] = "Unlocked", [7] = "Opening", [254] = "Motor stuck", [255] = "Unknown"}
local OPENER = {[0] = "Not taught", [1] = "Ready", [3] = "Ring to open", [5] = "Open", [7] = "Opening", [253] = "Starting", [255] = "Unknown"}
again = poll{who = "The Nuki Bridge", denied = "The Nuki Bridge refuses the token", request = function() return {url = address("/list?")} end, use = function(d)
  if #d == 0 and next(d) then return "not understood" end
  for _, x in ipairs(d) do
    local s = x.lastKnownState
    if x.nukiId and type(s) == "table" then
      local id, kind = math.floor(x.nukiId), math.floor(x.deviceType or 0)
      local k, about = "n" .. string.format("%x", id) .. "_", {id = "n" .. string.format("%x", id), name = x.name}
      local function put(key, value, more) if value ~= nil then more.device = about show(k .. key, value, more) end end
      local function act(action, name, safe)
        if not safe and not option("allow_unlock") then kopplo.log("Unlocking is not allowed in the settings of this integration", x.name) return again() end
        -- A lock takes some seconds, and the bridge answers first when it is done.
        order({url = address("/lockAction?nukiId=" .. id .. "&deviceType=" .. kind .. "&action=" .. action .. "&"), timeout = 30}, x.name .. ", " .. name, again)
      end
      if kind == 2 then
        put("state", OPENER[s.state], {name = "State"})
        put("ring", s.state == 3, {name = "Ring to open", type = "switch", on_set = function(v) act(v and 1 or 2, "ring to open", not v) end})
        put("open_now", true, {name = "Open the door", type = "button", on_set = function() act(3, "open the door") end})
      else
        put("state", LOCK[s.state], {name = "State"})
        put("locked", s.state == 1, {name = "Locked", type = "switch", on_set = function(v) act(v and 2 or 1, "locked", v) end})
        put("unlatch", true, {name = "Unlock and open the door", type = "button", on_set = function() act(3, "unlock and open") end})
        if s.doorsensorState and s.doorsensorState ~= 1 then put("door", s.doorsensorState == 3, {name = "Door open", type = "binary_sensor", class = "door"}) end
        put("stuck", s.state == 254, {name = "Motor stuck", type = "binary_sensor", class = "problem"})
      end
      put("battery", s.batteryChargeState, {name = "Battery", unit = "%", class = "battery"})
      put("battery_low", s.batteryCritical, {name = "Battery low", type = "binary_sensor", class = "battery"})
    end
  end
end}
