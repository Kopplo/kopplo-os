--@use web
local host = "http://" .. trim(kopplo.setting("address"))
local STATE = {AUTO = "Automatic", MAN1 = "Low for a while", MAN2 = "Medium for a while", MAN3 = "High for a while", CNT1 = "Low", CNT2 = "Medium", CNT3 = "High", EMPT = "Away", AUT1 = "Automatic, boost low", AUT2 = "Automatic, boost medium", AUT3 = "Automatic, boost high"}
local ALL = {"Automatic", "Away", "Low", "Medium", "High", "Low for a while", "Medium for a while", "High for a while"}
local again
local function v(t, a, b) local x = pick(t, a .. "." .. b .. ".Val") return x end
again = poll{who = "The Duco box", url = host .. "/info/nodes", max_body = 131072, use = function(d)
  if type(d.Nodes) ~= "table" then return "not understood" end
  for _, n in ipairs(d.Nodes) do
    local id = tonumber(n.Node)
    if id then
      id = math.floor(id)
      local kind, k = v(n, "General", "Type") or "?", "n" .. id .. "_"
      local name = v(n, "General", "Name")
      local about = {id = "n" .. id, name = name and name ~= "" and name or kind == "BOX" and "Ventilation box" or "Sensor " .. id, model = kind}
      for _, x in ipairs{{"Temp", "temperature", "Temperature", "°C", "temperature"}, {"Rh", "humidity", "Humidity", "%", "humidity"}, {"Co2", "co2", "Carbon dioxide", "ppm", "carbon_dioxide"}, {"IaqRh", "quality_rh", "Air quality by humidity", "%"}, {"IaqCo2", "quality_co2", "Air quality by CO2", "%"}} do
        local q = tonumber(v(n, "Sensor", x[1]))
        if q then show(k .. x[2], q, {name = x[3], unit = x[4], class = x[5], device = about}) end
      end
      local state = v(n, "Ventilation", "State")
      if kind == "BOX" and state then
        show(k .. "state", STATE[tostring(state):match("^%u+%d?")] or tostring(state), {name = "Runs", type = "select", options = ALL, device = about, on_set = function(to)
          for code, name in pairs(STATE) do if name == to then order({url = host .. "/action/nodes/" .. id, json = {Action = "SetVentilationState", Val = code}}, "Runs", again) end end
        end})
        if tonumber(v(n, "Ventilation", "FlowLvlTgt")) then show(k .. "flow", v(n, "Ventilation", "FlowLvlTgt"), {name = "Flow", unit = "%", device = about}) end
        if tonumber(v(n, "Ventilation", "TimeStateRemain")) then show(k .. "left", v(n, "Ventilation", "TimeStateRemain") // 60, {name = "Time left", unit = "min", class = "duration", device = about}) end
      end
    end
  end
end}
poll{who = "The Duco box", url = host .. "/info", first = 4, every = 120, keys = nil, max_body = 131072, use = function(d)
  if type(d.General) ~= "table" and type(d.HeatRecovery) ~= "table" and type(d.Ventilation) ~= "table" then return "not understood" end
  for _, x in ipairs{{"TempOda", "outdoor", "Outdoor air"}, {"TempSup", "supply", "Supply air"}, {"TempEta", "extract", "Extract air"}, {"TempEha", "exhaust", "Exhaust air"}} do
    local t = tonumber(pick(d, "Ventilation.Sensor." .. x[1] .. ".Val"))
    if t then show(x[2], t / 10, {name = x[3], unit = "°C", class = "temperature"}) end
  end
  local left = tonumber(pick(d, "HeatRecovery.General.TimeFilterRemain.Val"))
  if left then show("filter", left, {name = "Days left for the filter", unit = "d", class = "duration"}) end
end}
