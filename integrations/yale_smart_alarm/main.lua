--@use session
--@use several
local function enc(s) return (tostring(s):gsub("[^%w%-_.~]", function(c) return string.format("%%%02X", c:byte()) end)) end
local base, FORM = "https://mob.yalehomesystem.co.uk/yapi", "application/x-www-form-urlencoded"
-- The app's own key, which is the same for everyone.
local APP = "VnVWWDZYVjlXSUNzVHJhcUVpdVNCUHBwZ3ZPakxUeXNsRU1LUHBjdTpkd3RPbE15WEtENUJ5ZW1GWHV0am55eGhrc0U3V0ZFY2p0dFcyOXRaSWNuWHlSWHFsWVBEZ1BSZE1xczF4R3VwVTlxa1o4UE5ubGlQanY5Z2hBZFFtMHpsM0h4V3dlS0ZBcGZzakpMcW1GMm1HR1lXRlpad01MRkw3MGR0bmNndQ=="
local cloud = session{sign_in = function() return {url = base .. "/o/token/", headers = {Authorization = "Basic " .. APP, ["Content-Type"] = FORM}, body = "grant_type=password&username=" .. enc(trim(kopplo.setting("user"))) .. "&password=" .. enc(kopplo.setting("password"))} end,
  use = function(d) return d.access_token, tonumber(d.expires_in) end}
local area, again = math.floor(kopplo.setting("area")), nil
local function change(path, body, name) order({url = base .. path, headers = {["Content-Type"] = FORM}, body = body}, name, again, cloud) end
local MODE = {disarm = "Off", home = "Home", arm = "Away"}
again = poll{who = "Yale", denied = "Yale refuses the login", ask = several(cloud), request = function() return {list = {{url = base .. "/yapi/api/panel/cycle/", max_body = 262144}, {url = base .. "/yapi/api/panel/status/"}}} end, use = function(d)
  local c = d[1].data
  if type(c) ~= "table" or type(c.model) ~= "table" then return "not understood" end
  local mode
  for _, m in ipairs(c.model) do if tostring(m.area) == tostring(area) or #c.model == 1 then mode = m.mode end end
  show("alarm", MODE[mode], {name = "Alarm", type = "select", options = {"Off", "Home", "Away"}, on_set = function(v)
    if v == "Off" and not option("allow_disarm") then return kopplo.log("Switching off the alarm is not allowed in the settings of this integration") end
    change("/api/panel/mode/", "area=" .. area .. "&mode=" .. (v == "Off" and "disarm" or v == "Home" and "home" or "arm"), "Alarm")
  end})
  for i, x in ipairs(type(c.device_status) == "table" and c.device_status or {}) do
    if i > 60 then break end
    local k, s, name = "d_" .. tostring(x.address or i):lower():gsub("[^%w]", "_"):sub(-20), x.status1 or "", tostring(x.name or "Device " .. i):sub(1, 40)
    if x.type == "device_type.door_contact" then
      local open = nil
      if s:find("dc_open", 1, true) then open = true elseif s:find("dc_close", 1, true) then open = false end
      show(k, open, {name = name, type = "binary_sensor", class = "opening"})
      if s:find("dc_", 1, true) then show(k .. "_low", s:find("low_battery", 1, true) ~= nil, {name = name .. ": low battery", type = "binary_sensor", class = "battery"}) end
    elseif x.type == "device_type.temperature_sensor" then
      show(k, tonumber(x.status_temp), {name = name, unit = "°C", class = "temperature"})
    elseif x.type == "device_type.door_lock" then
      local bits, locked = tonumber(x.minigw_lock_status or "", 16), nil
      -- Bit 5: the door is closed. Bit 1: the bolt is out.
      if bits then locked = bits & 17 == 17
      elseif s:find("device_status.lock", 1, true) then locked = true elseif s:find("device_status.unlock", 1, true) then locked = false end
      show(k, locked, {name = name .. " locked", type = "switch", class = "lock", on_set = function(on)
        local at = "area=" .. enc(x.area or area) .. "&zone=" .. enc(x.no or "")
        if on then return change("/api/panel/device_control/", at .. "&device_sid=" .. enc(x.address or "") .. "&device_type=" .. enc(x.type) .. "&request_value=1", name) end
        local pin = trim(option("code") or "")
        if not option("allow_unlock") then return kopplo.log("Unlocking is not allowed in the settings of this integration") end
        if pin == "" then return kopplo.log("Write your code in the settings of this integration to change this", name) end
        change("/api/minigw/unlock/", at .. "&pincode=" .. enc(pin), name)
      end})
      if bits then show(k .. "_door", bits & 16 == 0, {name = name .. " open", type = "binary_sensor", class = "door"}) end
    end
  end
  local p = d[2].data
  for _, f in ipairs{{"acfail", "Power cut", "problem"}, {"battery", "Low battery", "battery"}, {"tamper", "Tampering", "tamper"}, {"jam", "Radio disturbed", "problem"}} do
    local v = type(p) == "table" and p[f[1]] or nil
    if v then show(f[1], v ~= "main.normal", {name = f[2], type = "binary_sensor", class = f[3]}) end
  end
end}
