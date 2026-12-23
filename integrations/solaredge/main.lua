local site, auth = kopplo.setting("site"):gsub("%D", ""), "?api_key=" .. kopplo.setting("key"):gsub("[^%w]", "")
local round, fails, known, wait_until = 0, 0, {}, 0
local function put(key, name, unit, class, value)
  if type(value) ~= "number" then return end
  if not known[key] then known[key] = true kopplo.entity{key = key, name = name, unit = unit, class = class} end
  kopplo.update(key, value)
end
local function get(path, done)
  kopplo.http({url = "https://monitoringapi.solaredge.com/site/" .. site .. "/" .. path .. auth, timeout = 20, max_body = 16384}, function(res)
    local d = res.status == 200 and kopplo.json_decode(res.body)
    if type(d) == "table" and next(d) then fails = 0 kopplo.status() return done(d) end
    fails = fails + 1
    wait_until = kopplo.now() + 600 * fails
    if res.status == 403 then kopplo.status("SolarEdge does not accept the key for this site")
    elseif res.status == 429 then wait_until = kopplo.now() + 7200 kopplo.status("SolarEdge has no more questions left for today")
    else kopplo.status("No contact with SolarEdge: %s", res.error or res.status) end
    if fails == 3 then for key in pairs(known) do kopplo.update(key, nil) end end
  end)
end

local function overview()
  get("overview", function(d)
    local o = d.overview or {}
    put("solar_today", "Solar energy today", "kWh", "energy", o.lastDayData and o.lastDayData.energy and o.lastDayData.energy / 1000)
    put("solar_total", "Solar energy in total", "kWh", "energy", o.lifeTimeData and o.lifeTimeData.energy and o.lifeTimeData.energy / 1000)
    if not known.grid then put("solar", "Solar power", "W", "power", o.currentPower and o.currentPower.power) end
  end)
end
local function poll()
  if (kopplo.now() or 0) < wait_until then return end
  round = round + 1
  get("currentPowerFlow", function(d)
    local f = d.siteCurrentPowerFlow
    if type(f) == "table" and f.GRID then
      local k, to = f.unit == "W" and 1 or 1000, {}
      for _, c in ipairs(f.connections or {}) do to[tostring(c.to):upper()] = true end
      local function power(x, away) return type(x) == "table" and x.currentPower and math.floor(x.currentPower * k * (away and -1 or 1) + 0.5) end
      put("solar", "Solar power", "W", "power", power(f.PV))
      put("house", "Power to the house", "W", "power", power(f.LOAD))
      put("grid", "Power from the grid", "W", "power", power(f.GRID, to.GRID))
      put("battery_power", "Power from the battery", "W", "power", power(f.STORAGE, to.STORAGE))
      put("battery", "Battery", "%", "battery", f.STORAGE and f.STORAGE.chargeLevel)
    end
    if round % 6 == 1 then overview() end
  end)
end
kopplo.after(1, poll)
kopplo.every(600, poll)
