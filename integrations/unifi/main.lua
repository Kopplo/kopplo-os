--@use web
local base = "https://" .. trim(kopplo.setting("address")) .. "/proxy/network/integration/v1/sites"
local headers = {["X-API-KEY"] = trim(kopplo.setting("key"))}
local site
local function ask(first, path, keys, use)
  poll{who = "UniFi", denied = "UniFi refuses the key", first = first, keys = keys, max_body = 262144, request = function()
    if not site and path ~= "" then return {skip = true} end
    return {url = base .. (path ~= "" and "/" .. site .. path or ""), headers = headers, own_certificate = true, max_body = 262144}
  end, use = function(d)
    if type(d.data) ~= "table" then return "not understood" end
    return use(d)
  end}
end
ask(1, "", {}, function(d) site = pick(d, "data.1.id") if not site then return "no site" end end)
local devices = {}
ask(4, "/devices?limit=100", devices, function(d)
  for _, x in ipairs(d.data) do
    if x.macAddress then
      local k = key_of(x.macAddress)
      devices[k] = true
      show(k, x.state == "ONLINE", {name = "In contact", type = "binary_sensor", class = "connectivity", device = {id = k, name = x.name or x.model, model = x.model}})
    end
  end
end)
for i, w in ipairs{{"WIRELESS", "wireless", "Connected by Wi-Fi"}, {"WIRED", "wired", "Connected by cable"}, {"VPN", "vpn", "Connected by VPN"}} do
  ask(5 + i, "/clients?limit=1&filter=type.eq(%27" .. w[1] .. "%27)", {[w[2]] = true}, function(d)
    if not tonumber(d.totalCount) then return "not understood" end
    show(w[2], tonumber(d.totalCount), {name = w[3]})
  end)
end
