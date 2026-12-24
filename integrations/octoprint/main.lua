--@use web
local host = "http://" .. trim(kopplo.setting("address"))
local headers = {["X-Api-Key"] = trim(kopplo.setting("key"))}
local denied, again = "OctoPrint refuses the key", nil
local tools = {}
poll{who = "OctoPrint", denied = denied, url = host .. "/api/printer", headers = headers, keys = tools, use = function(d)
  for part, t in pairs(type(d.temperature) == "table" and d.temperature or {}) do
    if type(t) == "table" then
      local name = part == "bed" and "Bed" or part == "chamber" and "Chamber" or "Nozzle " .. (math.tointeger(tonumber(part:match("%d+"))) or 0) + 1
      for _, x in ipairs{{part, "actual", name}, {part .. "_target", "target", name .. ", wanted"}} do
        tools[x[1]] = true
        show(x[1], tonumber(t[x[2]]), {name = x[3], unit = "°C", class = "temperature"})
      end
    end
  end
end,
  -- 409: OctoPrint runs, but the printer is off. That is no fault.
  ask = function(r, done) request(r, function(d, res) done(res.status == 409 and {} or d, res) if res.status == 409 then for k in pairs(tools) do show(k, nil) end end end) end}
again = poll{who = "OctoPrint", denied = denied, url = host .. "/api/job", headers = headers, first = 3, keys = {state = true, progress = true, left = true, file = true, printing = true}, use = function(d)
  if type(d.state) ~= "string" then return "not understood" end
  show("state", d.state, {name = "Status", type = "sensor"})
  show("printing", d.state:find("^Printing") ~= nil, {name = "Printing", type = "binary_sensor", class = "running"})
  show("progress", tonumber(string.format("%.1f", tonumber(pick(d, "progress.completion")) or 0)), {name = "Progress", unit = "%"})
  show("left", (tonumber(pick(d, "progress.printTimeLeft")) or 0) // 60, {name = "Time left", unit = "min", class = "duration"})
  show("file", pick(d, "job.file.display") or pick(d, "job.file.name") or "", {name = "File", type = "sensor"})
  for _, b in ipairs{{"pause", "Pause", {command = "pause", action = "pause"}}, {"resume", "Continue", {command = "pause", action = "resume"}}, {"stop", "Stop the print", {command = "cancel"}}} do
    show(b[1], true, {name = b[2], type = "button", on_set = function() order({url = host .. "/api/job", json = b[3], headers = headers}, b[2], again) end})
  end
end}
