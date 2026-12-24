--@use oauth
local id = trim(kopplo.setting("id"))
local cloud = oauth{who = "Husqvarna", url = "https://api.authentication.husqvarnagroup.dev/v1/oauth2/token", id = id, secret = trim(kopplo.setting("secret")), send = {["X-Api-Key"] = id, ["Authorization-Provider"] = "husqvarna"}}
local base = "https://api.amc.husqvarna.dev/v1/mowers"
local DOES = {MOWING = "Mowing", GOING_HOME = "Going home", CHARGING = "Charging", LEAVING = "Leaving the station", PARKED_IN_CS = "Parked", STOPPED_IN_GARDEN = "Stopped in the garden", NOT_APPLICABLE = "Nothing", UNKNOWN = "Unknown"}
local STATES = {PAUSED = "Paused", IN_OPERATION = "In operation", WAIT_UPDATING = "Updating", WAIT_POWER_UP = "Starting up", RESTRICTED = "Waiting for the schedule", OFF = "Off", STOPPED = "Stopped", ERROR = "Error", FATAL_ERROR = "Fatal error", ERROR_AT_POWER_UP = "Error at start", NOT_APPLICABLE = "Nothing", UNKNOWN = "Unknown"}
local again
local function tell(mower, name, path, body) return function()
  order({url = base .. "/" .. mower .. "/" .. path, json = {data = body}, headers = {["Content-Type"] = "application/vnd.api+json"}}, name, again, cloud)
end end
again = poll{who = "Husqvarna", ask = cloud, url = base, max_body = 200000, use = function(d)
  if type(d.data) ~= "table" then return "not understood" end
  for _, x in ipairs(d.data) do
    local a = x.attributes or {}
    local k = key_of(x.id:sub(1, 8)) .. "_"
    local about = {id = k:sub(1, -2), name = pick(a, "system.name") or "Automower", model = pick(a, "system.model")}
    local m = a.mower or {}
    show(k .. "contact", pick(a, "metadata.connected"), {name = "In contact", type = "binary_sensor", class = "connectivity", device = about})
    show(k .. "error", (tonumber(m.errorCode) or 0) ~= 0, {name = "Fault", type = "binary_sensor", class = "problem", device = about})
    show_all(a, {{"mower.activity", "activity", "What it does", nil, nil, function(v) return DOES[v] or v end}, {"mower.state", "state", "State", nil, nil, function(v) return STATES[v] or v end}, {"battery.batteryPercent", "battery", "Battery", "%", "battery"},
      {"mower.errorCode", "error_code", "Number of the fault"}, {"statistics.totalCuttingTime", "cutting", "Mowed in total", "h", "duration", 1 / 3600}, {"statistics.totalDriveDistance", "distance", "Driven in total", "km", "distance", 0.001},
      {"statistics.cuttingBladeUsageTime", "blades", "Use of the blades", "h", "duration", 1 / 3600}, {"statistics.numberOfCollisions", "bumps", "Bumps"}, {"statistics.numberOfChargingCycles", "charges", "Charges"},
      {"settings.cuttingHeight", "height", "Cutting height", type = "number", min = 1, max = 9, step = 1, on_set = function(v) tell(x.id, "Cutting height", "settings", {type = "settings", attributes = {cuttingHeight = math.floor(v)}})() end}}, k, about)
    -- The time of the next start is told in the mower's own local time, as if it were UTC.
    local n = (tonumber(pick(a, "planner.nextStartTimestamp")) or 0) // 1000
    show(k .. "next", n > 0 and string.format("%02d:%02d", n % 86400 // 3600, n % 3600 // 60) or "None", {name = "Next start", type = "sensor", device = about})
    for _, b in ipairs{{"start", "Follow the schedule", {type = "ResumeSchedule"}}, {"mow", "Mow for three hours", {type = "Start", attributes = {duration = 180}}}, {"pause", "Pause", {type = "Pause"}}, {"park", "Park until the next time", {type = "ParkUntilNextSchedule"}}, {"stay", "Park until told otherwise", {type = "ParkUntilFurtherNotice"}}} do
      show(k .. b[1], true, {name = b[2], type = "button", device = about, on_set = tell(x.id, b[2], "actions", b[3])})
    end
  end
end}
