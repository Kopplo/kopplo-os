local t_id, h_id, o_id, wall = kopplo.setting("temperature"), kopplo.setting("humidity"), kopplo.setting("outside"), kopplo.setting("wall")
if o_id == "" then o_id = nil end
kopplo.entity{key = "dew_point", name = "Dew point", unit = "°C", class = "temperature"}
kopplo.entity{key = "water", name = "Water in the air", unit = "g/m³"}
kopplo.entity{key = "feels", name = "Feels like", unit = "°C", class = "temperature"}
kopplo.entity{key = "comfort", name = "Air", type = "text"}
if o_id then
  kopplo.entity{key = "cold_spot", name = "Humidity at the coldest spot", unit = "%", class = "humidity"}
  kopplo.entity{key = "mould", name = "Risk of mould", type = "binary_sensor", class = "problem"}
end
local function round(v) return math.floor(v * 10 + 0.5) / 10 end
-- Pressure of the water in full air, hPa (Magnus).
local function full(t) return 6.112 * math.exp(17.62 * t / (243.12 + t)) end
local function look()
  local t, h = kopplo.get(t_id), kopplo.get(h_id)
  if type(t) ~= "number" or type(h) ~= "number" or h <= 0 then
    for _, k in ipairs{"dew_point", "water", "feels", "comfort"} do kopplo.update(k, nil) end
    if o_id then kopplo.update("cold_spot", nil) kopplo.update("mould", nil) end
    return kopplo.status("Waiting for the temperature and the humidity")
  end
  kopplo.status()
  h = math.min(h, 100)
  local e = full(t) * h / 100
  local x = math.log(e / 6.112)
  kopplo.update("dew_point", round(243.12 * x / (17.62 - x)))
  kopplo.update("water", round(216.7 * e / (273.15 + t)))
  kopplo.update("feels", round(t + 0.33 * e - 4))                               -- Steadman, without wind
  kopplo.update("comfort", h < 30 and "Dry" or h > 60 and "Damp" or t < 19 and "Cool" or t > 25 and "Warm" or "Good")
  if o_id then
    local o = kopplo.get(o_id)
    if type(o) ~= "number" then kopplo.update("cold_spot", nil) kopplo.update("mould", nil) return end
    local spot = math.min(100, e / full(o + (t - o) * wall) * 100)
    kopplo.update("cold_spot", round(spot))
    kopplo.update("mould", spot >= 80)
  end
end
for _, id in ipairs{t_id, h_id, o_id} do kopplo.on_change(id, look) end
kopplo.every(300, look)
kopplo.after(1, look)
