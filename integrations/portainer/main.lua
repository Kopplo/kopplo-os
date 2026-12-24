--@use web
local url = trim(kopplo.setting("url")):gsub("/+$", "")
local head, again, where = {["X-API-Key"] = trim(kopplo.setting("key"))}, nil, nil
local function r(path, method) return {url = url .. "/api/endpoints" .. path, method = method, headers = head, own_certificate = true, max_body = 262144} end
again = poll{who = "Portainer", denied = "Portainer refuses the key", request = function() return where and r("/" .. where .. "/docker/containers/json?all=true") or r("") end, use = function(d)
  if not where then
    for _, e in ipairs(d) do if e.Status == 1 or not where then where = math.floor(tonumber(e.Id) or 0) if e.Status == 1 then break end end end
    if not where then return "no environment is set up in Portainer" end
    kopplo.after(1, again)
    return
  end
  local running = 0
  for i, c in ipairs(d) do
    local on = c.State == "running"
    if on then running = running + 1 end
    local name = type(c.Names) == "table" and c.Names[1] and c.Names[1]:gsub("^/", "")
    if name and i <= 40 then
      local k = "c_" .. name:lower():gsub("[^%w]+", "_"):sub(1, 26)
      local dev = {id = k, name = name, model = c.Image}
      if option("allow_control") then show(k, on, {name = "Running", type = "switch", device = dev, on_set = function(v) order(r("/" .. where .. "/docker/containers/" .. c.Id .. (v and "/start" or "/stop"), "POST"), name, again) end})
      else show(k, on, {name = "Running", type = "binary_sensor", class = "running", device = dev}) end
    end
  end
  show("running", running, {name = "Running"})
  show("stopped", #d - running, {name = "Not running"})
end}
