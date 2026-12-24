--@use web
local host = "http://" .. trim(kopplo.setting("address"))
if not host:match(":%d+$") then host = host .. ":61208" end
local headers
if trim(option("user")) ~= "" then headers = {Authorization = "Basic " .. kopplo.base64(trim(option("user")) .. ":" .. (option("password") or ""))} end
local GB = 1 / 1073741824
local function ask(first, path, keys, use, every) poll{who = "Glances", url = host .. "/api/4/" .. path, headers = headers, first = first, every = every, keys = keys, max_body = 131072, use = use} end
ask(1, "quicklook", {cpu = true, memory = true, swap = true}, function(d)
  if not tonumber(d.cpu) then return "not understood" end
  show_all(d, {{"cpu", "cpu", "Processor", "%"}, {"mem", "memory", "Memory used", "%"}, {"swap", "swap", "Swap used", "%"}})
end)
ask(2, "mem", {memory_used = true, memory_free = true}, function(d)
  if not tonumber(d.used) then return "not understood" end
  show_all(d, {{"used", "memory_used", "Memory used", "GiB", "data_size", GB}, {"free", "memory_free", "Memory free", "GiB", "data_size", GB}})
end)
ask(3, "load", {load = true}, function(d) if not tonumber(d.min15) then return "not understood" end show_all(d, {{"min15", "load", "Load, 15 minutes"}}) end)
ask(4, "processcount", {processes = true}, function(d) if not tonumber(d.total) then return "not understood" end show_all(d, {{"total", "processes", "Processes"}}) end)
-- An empty list is a right answer in these: not every computer has disks or sensors to tell about.
local function list(first, path, use, every)
  local keys = {}
  local function put(key, value, about) keys[key] = true show(key, value, about) end
  ask(first, path, keys, function(d) for _, x in ipairs(d) do if type(x) == "table" then use(x, put) end end end, every)
end
list(5, "fs", function(x, put)
  if x.mnt_point and tonumber(x.percent) then
    local k = "disk_" .. key_of(x.mnt_point == "/" and "root" or x.mnt_point)
    put(k, x.percent, {name = "Disk " .. x.mnt_point, unit = "%"})
    put(k .. "_free", tonumber(string.format("%.1f", (tonumber(x.free) or 0) * GB)), {name = "Free on " .. x.mnt_point, unit = "GiB", class = "data_size"})
  end
end, 300)
list(6, "sensors", function(x, put)
  local v = tonumber(x.value)
  if not x.label or not v then return end
  if (x.type or ""):find("temperature") then put("t_" .. key_of(x.label), v, {name = x.label, unit = "°C", class = "temperature"})
  elseif x.type == "battery" then put("b_" .. key_of(x.label), v, {name = x.label, unit = "%", class = "battery"})
  elseif x.type == "fan_speed" then put("f_" .. key_of(x.label), v, {name = x.label, unit = "rpm"}) end
end)
