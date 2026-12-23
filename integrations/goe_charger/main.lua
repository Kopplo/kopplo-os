local base = "http://" .. kopplo.setting("address"):gsub("%s", "") .. "/api/"
local control, busy, fails = kopplo.setting("control"), false, 0
local poll
local function set(what) kopplo.http({url = base .. "set?" .. what, timeout = 8, max_body = 4096}, function(res)
  if res.status ~= 200 then kopplo.log("The charger did not accept", what, res.error or res.status) end
  poll()
end) end
local function sensor(key, name, unit, class) kopplo.entity{key = key, name = name, unit = unit, class = class} end
sensor("status", "Charger status")
sensor("power", "Charging power", "W", "power")
sensor("session_energy", "Energy this time", "kWh", "energy")
sensor("total_energy", "Energy in total", "kWh", "energy")
for i = 1, 3 do sensor("current_l" .. i, "Charging current, phase " .. i, "A", "current") end
kopplo.entity{key = "allowed", name = "Allowed to charge", type = "binary_sensor"}
local MODES = {[0] = "Automatic", "Stopped", "Charge"}
kopplo.entity{key = "mode", name = "Charging mode", type = control and "select" or "sensor", options = control and {"Automatic", "Stopped", "Charge"} or nil,
  on_set = control and function(v) for i = 0, 2 do if MODES[i] == v then set("frc=" .. i) end end end or nil}
kopplo.entity{key = "current_limit", name = "Current limit", type = control and "number" or "sensor", unit = "A", class = "current", min = control and 6 or nil, max = control and 32 or nil,
  on_set = control and function(v) set("amp=" .. math.floor(v)) end or nil}
local ALL = {"status", "power", "session_energy", "total_energy", "current_l1", "current_l2", "current_l3", "allowed", "mode", "current_limit"}
local CAR = {[0] = "Unknown", "No car connected", "Charging", "Waiting", "Completed", "Error"}

poll = function()
  if busy then return end
  busy = true
  kopplo.http({url = base .. "status?filter=alw,car,eto,nrg,wh,amp,frc", timeout = 8, max_body = 8192}, function(res)
    busy = false
    local d = res.status == 200 and kopplo.json_decode(res.body)
    if type(d) ~= "table" or not d.car then
      fails = fails + 1
      if res.status == 404 then kopplo.status("Turn on Local HTTP API v2 in the go-e app")
      elseif fails >= 3 then kopplo.status("The charger does not answer") end
      if fails == 3 then for _, k in ipairs(ALL) do kopplo.update(k, nil) end end
      return
    end
    fails = 0
    kopplo.status()
    local n = type(d.nrg) == "table" and d.nrg or {}      -- voltages 1 to 4, currents 5 to 7, powers 8 to 12
    kopplo.update("status", CAR[d.car])
    kopplo.update("power", n[12])
    for i = 1, 3 do kopplo.update("current_l" .. i, n[4 + i]) end
    kopplo.update("session_energy", d.wh and d.wh / 1000)
    kopplo.update("total_energy", d.eto and d.eto / 1000)
    kopplo.update("allowed", d.alw)
    kopplo.update("mode", MODES[d.frc])
    kopplo.update("current_limit", d.amp)
  end)
end
kopplo.after(1, poll)
kopplo.every(kopplo.setting("interval"), poll)
