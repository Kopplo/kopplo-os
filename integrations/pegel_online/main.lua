--@use web
--@use time
local function enc(s) return (tostring(s):gsub("[^%w%-_.~]", function(c) return string.format("%%%02X", c:byte()) end)) end
local WHAT = {W = {"Water level", nil, "level"}, Q = {"Flow", nil, "flow"}, VA = {"Water speed", nil, "speed"}, WT = {"Water temperature", "temperature", "water"}, LT = {"Air temperature", "temperature", "air"}, DFH = {"Room under the bridge", nil, "bridge"}, O2 = {"Oxygen", nil, "oxygen"}, PH = {"pH", "ph", "ph"}}
poll{who = "PEGELONLINE", url = "https://www.pegelonline.wsv.de/webservices/rest-api/v2/stations/" .. enc(trim(kopplo.setting("station"))) .. ".json?includeTimeseries=true&includeCurrentMeasurement=true", use = function(d)
  if type(d.timeseries) ~= "table" then return "not understood" end
  show("river", pick(d, "water.longname"), {name = "River"})
  for _, s in ipairs(d.timeseries) do
    local w, m = WHAT[s.shortname], s.currentMeasurement
    if w and type(m) == "table" then
      show(w[3], m.value, {name = w[1], unit = s.shortname ~= "PH" and s.unit or nil, class = w[2]})
      if s.shortname == "W" then
        local SAY = {["-1"] = "Falling", ["0"] = "Steady", ["1"] = "Rising"}
        show("trend", SAY[tostring(m.trend and math.floor(m.trend))], {name = "Water level is"})
        local STATE = {low = "Low", normal = "Normal", high = "High", unknown = "Unknown", ["out-dated"] = "Out of date"}
        show("state", STATE[m.stateMnwMhw], {name = "Compared with other years"})
        show("measured", epoch(m.timestamp or ""), {name = "Measured", class = "timestamp"})
      end
    end
  end
end}
