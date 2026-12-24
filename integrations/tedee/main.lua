--@use web
local host = "http://" .. trim(kopplo.setting("address"))
local token, again = trim(kopplo.setting("token")), nil
local function head()
  local t = string.format("%d", math.floor((kopplo.now() or 0) * 1000))
  return {api_token = kopplo.hash("sha256", token .. t, nil, "hex") .. t}
end
local STATE = {[0] = "Not calibrated", [1] = "Calibrating", [2] = "Unlocked", [3] = "Half open", [4] = "Unlocking", [5] = "Locking", [6] = "Locked", [7] = "Open", [8] = "Opening", [9] = "Unknown", [18] = "Updating"}
again = poll{who = "The tedee bridge", denied = "The tedee bridge refuses the token", request = function() return {url = host .. "/v1.0/lock", headers = head()} end, use = function(d)
  if #d == 0 and next(d) then return "not understood" end
  for _, x in ipairs(d) do
    if x.id then
      local id = math.floor(x.id)
      local k, about = "l" .. id .. "_", {id = "l" .. id, name = x.name}
      local function act(what, name, safe)
        if not safe and not option("allow_unlock") then kopplo.log("Unlocking is not allowed in the settings of this integration", x.name) return again() end
        order({url = host .. "/v1.0/lock/" .. id .. "/" .. what, method = "POST", headers = head(), body = "", timeout = 15}, x.name .. ", " .. name, again)
      end
      local there = x.is_connected ~= 0 and x.is_connected ~= false
      show(k .. "contact", there, {name = "In contact", type = "binary_sensor", class = "connectivity", device = about})
      show(k .. "state", STATE[x.state], {name = "State", device = about})
      show(k .. "locked", x.state == 6, {name = "Locked", type = "switch", device = about, on_set = function(v) act(v and "lock" or "unlock", "locked", v) end})
      if x.is_enabled_pullspring == 1 or x.is_enabled_pullspring == true then show(k .. "open_now", true, {name = "Unlock and open the door", type = "button", device = about, on_set = function() act("unlock?mode=4", "unlock and open") end}) end
      if x.door_state == 2 or x.door_state == 3 then show(k .. "door", x.door_state == 2, {name = "Door open", type = "binary_sensor", class = "door", device = about}) end
      show(k .. "battery", x.battery_level, {name = "Battery", unit = "%", class = "battery", device = about})
      show(k .. "charging", x.is_charging == 1 or x.is_charging == true, {name = "Charging", type = "binary_sensor", class = "battery_charging", device = about})
    end
  end
end}
