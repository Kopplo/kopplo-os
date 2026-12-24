--@use web
local host = "https://" .. trim(kopplo.setting("address"))
if not host:match(":%d+$") then host = host .. ":8006" end
local headers = {Authorization = "PVEAPIToken=" .. trim(kopplo.setting("token")) .. "=" .. trim(kopplo.setting("secret"))}
local again
again = poll{who = "Proxmox", url = host .. "/api2/json/cluster/resources", headers = headers, own_certificate = true, max_body = 262144, use = function(d)
  if type(d.data) ~= "table" then return "not understood" end
  for _, x in ipairs(d.data) do
    local name = x.name or x.node or x.id
    if x.type == "node" and x.node then
      local k, about = key_of("node_" .. x.node) .. "_", {id = key_of("node_" .. x.node), name = x.node, model = "Proxmox VE"}
      show(k .. "running", x.status == "online", {name = "Running", type = "binary_sensor", class = "running", device = about})
      if tonumber(x.cpu) then show(k .. "cpu", tonumber(string.format("%.1f", x.cpu * 100)), {name = "Processor", unit = "%", device = about}) end
      if (tonumber(x.maxmem) or 0) > 0 then show(k .. "memory", tonumber(string.format("%.1f", (tonumber(x.mem) or 0) / x.maxmem * 100)), {name = "Memory used", unit = "%", device = about}) end
      if (tonumber(x.maxdisk) or 0) > 0 then show(k .. "disk", tonumber(string.format("%.1f", (tonumber(x.disk) or 0) / x.maxdisk * 100)), {name = "Disk used", unit = "%", device = about}) end
    elseif (x.type == "qemu" or x.type == "lxc") and x.vmid and x.template ~= 1 then
      local id = math.floor(x.vmid)
      local k, about = "vm" .. id .. "_", {id = "vm" .. id, name = name, model = x.type == "lxc" and "Container" or "Virtual machine"}
      show(k .. "running", x.status == "running", {name = "Running", type = "switch", device = about, on_set = function(v)
        order({url = host .. "/api2/json/nodes/" .. x.node .. "/" .. x.type .. "/" .. id .. "/status/" .. (v and "start" or "shutdown"), method = "POST", headers = headers, own_certificate = true}, name, again)
      end})
      if tonumber(x.cpu) then show(k .. "cpu", tonumber(string.format("%.1f", x.cpu * 100)), {name = "Processor", unit = "%", device = about}) end
      if (tonumber(x.maxmem) or 0) > 0 then show(k .. "memory", tonumber(string.format("%.1f", (tonumber(x.mem) or 0) / x.maxmem * 100)), {name = "Memory used", unit = "%", device = about}) end
    end
  end
end}
