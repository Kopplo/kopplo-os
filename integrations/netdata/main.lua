--@use several
local url = trim(kopplo.setting("url")):gsub("/+$", "")
local function chart(name) return {url = url .. "/api/v1/data?after=-60&points=1&group=average&format=json&chart=" .. name} end
local function row(d)
  local r, v = type(d.data) == "table" and d.data[1], {}
  if type(d.labels) ~= "table" or type(r) ~= "table" then return nil end
  for i, n in ipairs(d.labels) do v[n] = tonumber(r[i]) end
  return v
end
poll{who = "Netdata", ask = several(request), request = function()
  return {list = {chart("system.cpu"), chart("system.ram"), chart("system.load"), chart("disk_space." .. trim(option("disk") or "_"):gsub("[^%w_%-./]", "")), chart("system.net"), {url = url .. "/api/v1/alarms"}}}
end, use = function(d)
  local cpu, ram, load, disk, net = row(d[1]), row(d[2]), row(d[3]), row(d[4]), row(d[5])
  if not cpu then return "not understood" end
  local sum = 0
  for k, v in pairs(cpu) do if k ~= "time" and k ~= "idle" and k ~= "iowait" then sum = sum + v end end
  local function tenth(v) return v and math.floor(v * 10 + 0.5) / 10 end
  show("cpu", tenth(sum), {name = "Processor", unit = "%"})
  if ram then
    local all = (ram.used or 0) + (ram.free or 0) + (ram.cached or 0) + (ram.buffers or 0)
    if all > 0 then show("memory", tenth((ram.used or 0) / all * 100), {name = "Memory", unit = "%"}) end
  end
  if load then show("load", load.load5 or load.load1, {name = "Load, 5 minutes"}) end
  if disk and disk.avail and disk.used then
    show("disk", tenth(disk.used / (disk.used + disk.avail) * 100), {name = "Disk used", unit = "%"})
    show("disk_free", tenth(disk.avail), {name = "Disk free", unit = "GB", class = "data_size"})
  end
  if net then
    show("received", net.received and tenth(math.abs(net.received) / 1000), {name = "Received", unit = "Mbit/s", class = "data_rate"})
    show("sent", net.sent and tenth(math.abs(net.sent) / 1000), {name = "Sent", unit = "Mbit/s", class = "data_rate"})
  end
  if type(d[6].alarms) == "table" then
    local bad, warn = 0, 0
    for _, a in pairs(d[6].alarms) do if a.status == "CRITICAL" then bad = bad + 1 elseif a.status == "WARNING" then warn = warn + 1 end end
    show("critical", bad, {name = "Critical alarms"})
    show("warnings", warn, {name = "Warnings"})
  end
end}
