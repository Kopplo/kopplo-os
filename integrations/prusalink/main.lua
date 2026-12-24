--@use digest
local host = "http://" .. trim(kopplo.setting("address"))
local ask = digest(trim(kopplo.setting("user")), kopplo.setting("password") or "")
local WORDS = {IDLE = "Idle", BUSY = "Busy", PRINTING = "Printing", PAUSED = "Paused", FINISHED = "Finished", STOPPED = "Stopped", ERROR = "Error", ATTENTION = "Needs attention", READY = "Ready"}
local again, job
again = poll{who = "The printer", url = host .. "/api/v1/status", ask = ask, use = function(d)
  local p = d.printer
  if type(p) ~= "table" or not p.state then return "not understood" end
  show("state", WORDS[p.state] or p.state, {name = "Status", type = "sensor"})
  show("printing", p.state == "PRINTING", {name = "Printing", type = "binary_sensor", class = "running"})
  show_all(p, {{"temp_nozzle", "nozzle", "Nozzle", "°C", "temperature"}, {"target_nozzle", "nozzle_target", "Nozzle, wanted", "°C", "temperature"}, {"temp_bed", "bed", "Bed", "°C", "temperature"}, {"target_bed", "bed_target", "Bed, wanted", "°C", "temperature"},
    {"speed", "speed", "Speed", "%"}, {"flow", "flow", "Flow", "%"}, {"axis_z", "height", "Height", "mm", "distance"}, {"fan_hotend", "fan_hotend", "Fan of the nozzle", "rpm"}, {"fan_print", "fan_print", "Fan of the print", "rpm"}})
  job = pick(d, "job.id")
  show("progress", tonumber(pick(d, "job.progress")) or 0, {name = "Progress", unit = "%"})
  show("left", (tonumber(pick(d, "job.time_remaining")) or 0) // 60, {name = "Time left", unit = "min", class = "duration"})
  for _, b in ipairs{{"pause", "Pause", "PUT", "/pause"}, {"resume", "Continue", "PUT", "/resume"}, {"stop", "Stop the print", "DELETE", ""}} do
    show(b[1], true, {name = b[2], type = "button", on_set = function()
      if job then order({url = host .. "/api/v1/job/" .. math.floor(job) .. b[4], method = b[3]}, b[2], again, ask) end
    end})
  end
end}
