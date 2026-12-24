--@use web
local base, again = "http://" .. trim(kopplo.setting("address")), nil
local LEVELS, NAMES = {"Automatic", "Level 1", "Level 2", "Level 3", "Level 4", "Holiday"}, {}
for _, n in ipairs(LEVELS) do NAMES[n:gsub(" ", "")] = n end
NAMES.Off = "Automatic"
local function send(field, value, name) order({url = base .. "/JSON/Vars/" .. field:gsub(" ", "%%20") .. "?index0=0&index1=0&index2=0", json = {Value = tostring(value)}}, name, again) end
local function level(s) return s and (NAMES[tostring(s):gsub("%s+$", ""):match("%S+$") or ""] or tostring(s)) end
again = poll{who = "The ventilation unit", url = base .. "/JSON/ModifiedItems?wsn=150324488709", max_body = 131072, use = function(d)
  if type(d.ModifiedItems) ~= "table" then return "not understood" end
  local v = {}
  for _, x in ipairs(d.ModifiedItems) do if x.Name and (x.Index or 0) == 0 then v[x.Name] = x.Value end end
  if not v["Current ventilation level"] then return "not understood" end
  show("level", level(v["Current ventilation level"]), {name = "Ventilation now"})
  for _, x in ipairs{{"CO2", "co2", "Carbon dioxide", "ppm", "carbon_dioxide"}, {"IAQ", "air", "Air quality, less is better", "ppm"}, {"RH11", "humidity", "Humidity of the extract air", "%", "humidity"}, {"T11", "extract", "Extract air", "°C", "temperature"}, {"T21", "outside", "Outside air", "°C", "temperature"},
    {"Current ETA airflow", "flow_out", "Airflow out", "m³/h"}, {"Current SUP airflow", "flow_in", "Airflow in", "m³/h"}, {"Filter remaining time", "filter", "Filter lasts", "d", "duration"}} do
    show(x[2], tonumber(v[x[1]]), {name = x[3], unit = x[4], class = x[5]})
  end
  show("frost", tonumber(v["Frost protection active"]) == 1, {name = "Frost protection", type = "binary_sensor"})
  show("manual", level(v["Manual level"]), {name = "Level by hand", type = "select", options = LEVELS, on_set = function(n) send("Manual level", n == "Automatic" and "Off" or n:gsub(" ", ""), "Level by hand") end})
  if v["Breeze enable"] then show("breeze", tonumber(v["Breeze enable"]) == 1, {name = "Breeze on warm nights", type = "switch", on_set = function(on) send("Breeze enable", on and 1 or 0, "Breeze on warm nights") end}) end
  if tonumber(v["Bypass activation temperature"]) then show("bypass", tonumber(v["Bypass activation temperature"]), {name = "Bypass above", unit = "°C", class = "temperature", type = "number", min = 0, max = 50, step = 1, on_set = function(t) send("Bypass activation temperature", math.floor(t), "Bypass above") end}) end
  show("boost", true, {name = "Level 4 for 30 minutes", type = "button", on_set = function() send("Ventilation timer", "30 min Level4", "Level 4 for 30 minutes") end})
end}
