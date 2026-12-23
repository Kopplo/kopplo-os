--@use session
local BASE = "https://api.wall-box.com/"
local STATUS = {[0] = "No car", [14] = "Fault", [15] = "Fault", [161] = "Ready", [162] = "Ready", [163] = "No contact", [164] = "Waiting", [165] = "Locked", [166] = "Updating", [177] = "Scheduled", [178] = "Paused", [179] = "Scheduled",
  [180] = "Waiting for the car", [181] = "Waiting for the car", [182] = "Paused", [183] = "Waiting for power", [184] = "Waiting for power", [185] = "Waiting for power", [186] = "Waiting for power", [187] = "Fault: meter", [188] = "Fault: meter",
  [189] = "Waiting for the sun", [193] = "Charging", [194] = "Charging", [195] = "Charging", [196] = "Giving power", [209] = "Locked", [210] = "Locked, car connected"}
local cloud = session{
  sign_in = function() return {url = "https://user-api.wall-box.com/users/signin", headers = {Partner = "wallbox", Authorization = "Basic " .. kopplo.base64(trim(kopplo.setting("user")) .. ":" .. kopplo.setting("password"))}} end,
  use = function(d) return pick(d, "data.attributes.token"), 3600 end}
local chargers = {}
local function charger(id, name)
  local device, again = {id = key_of(id), name = name}, nil
  local p = key_of(id) .. "_"
  local function put(body, what) order({url = BASE .. "v2/charger/" .. id, method = "PUT", json = body}, what, again, cloud) end
  again = poll{who = "Wallbox", ask = cloud, first = 0.2, url = BASE .. "chargers/status/" .. id, use = function(d)
    if not STATUS[d.status_id] then return "not understood" end
    local c = type(d.config_data) == "table" and d.config_data or {}
    show_all(d, {
      {"status_id", "status", "Status", nil, nil, STATUS},
      {"charging_power", "power", "Charging power", "W", "power", 1000},
      {"added_energy", "session", "Energy this time", "kWh", "energy"},
      {"added_green_energy", "session_green", "Solar energy this time", "kWh", "energy"},
      {"charging_time", "session_time", "Charging time", "s", "duration"},
      {"config_data.max_charging_current", "limit", "Highest current", "A", "current", type = "number", min = 6, max = d.max_available_power or 32, step = 1, on_set = function(x) put({maxChargingCurrent = math.floor(x)}, "Highest current") end},
      {"config_data.locked", "lock", "Lock", nil, nil, function(x) return x == 1 or x == true end, type = "switch", on_set = function(x) put({locked = x and 1 or 0}, "Lock") end},
    }, p, device)
    show(p .. "charge", d.status_id >= 193 and d.status_id <= 195, {name = "Charge", type = "switch", device = device, on_set = function(x)
      order({url = BASE .. "v3/chargers/" .. id .. "/remote-action", json = {action = x and 1 or 2}}, "Charge", again, cloud)
    end})
  end}
end
poll{who = "Wallbox", ask = cloud, every = 3600, url = BASE .. "v3/chargers/groups", keys = {}, denied = "Wallbox refuses the login. Check the e-mail and the password", use = function(d)
  local groups = pick(d, "result.groups")
  if type(groups) ~= "table" then return "not understood" end
  local n = 0
  for _, g in ipairs(groups) do for _, c in ipairs(g.chargers or {}) do
    n = n + 1
    local id = math.tointeger(c.id)
    if id and not chargers[id] then chargers[id] = true charger(id, c.name or "Charger") end
  end end
  if n == 0 then return "no charger on this account" end
end}
