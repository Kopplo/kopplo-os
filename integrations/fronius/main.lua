local url = "http://" .. kopplo.setting("address"):gsub("%s", "") .. "/solar_api/v1/GetPowerFlowRealtimeData.fcgi"
local known, fails, busy = {}, 0, false
local function put(key, name, unit, class, value)
  if type(value) ~= "number" then
    if known[key] then kopplo.update(key, nil) end
    return
  end
  if not known[key] then known[key] = true kopplo.entity{key = key, name = name, unit = unit, class = class} end
  kopplo.update(key, math.floor(value * 100 + 0.5) / 100)
end

local function poll()
  if busy then return end
  busy = true
  kopplo.http({url = url, timeout = 8, max_body = 16384}, function(res)
    busy = false
    local d = res.status == 200 and kopplo.json_decode(res.body)
    local data = type(d) == "table" and type(d.Body) == "table" and d.Body.Data
    local site = type(data) == "table" and data.Site
    if type(site) ~= "table" then
      fails = fails + 1
      if res.status == 404 then kopplo.status("Turn on Solar API on the inverter's own page")
      elseif fails >= 3 then kopplo.status("The inverter does not answer") end
      if fails == 3 then for key in pairs(known) do kopplo.update(key, nil) end end
      return
    end
    fails = 0
    kopplo.status()
    put("solar", "Solar power", "W", "power", site.P_PV or 0)          -- nothing at night
    put("grid", "Power from the grid", "W", "power", site.P_Grid)
    put("house", "Power to the house", "W", "power", site.P_Load and -site.P_Load)
    put("battery_power", "Power from the battery", "W", "power", site.P_Akku)
    for _, i in pairs(type(data.Inverters) == "table" and data.Inverters or {}) do
      if type(i) == "table" and i.SOC then put("battery", "Battery", "%", "battery", i.SOC) break end
    end
    put("solar_today", "Solar energy today", "kWh", "energy", site.E_Day and site.E_Day / 1000)
    put("solar_total", "Solar energy in total", "kWh", "energy", site.E_Total and site.E_Total / 1000)
    put("self_sufficient", "Own energy right now", "%", nil, site.rel_Autonomy)
  end)
end
kopplo.after(1, poll)
kopplo.every(kopplo.setting("interval"), poll)
