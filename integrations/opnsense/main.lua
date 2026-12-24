--@use several
local host = trim(kopplo.setting("address"))
if not host:find("^https?://") then host = "https://" .. host end
local head = {Authorization = "Basic " .. kopplo.base64(trim(kopplo.setting("key")) .. ":" .. trim(kopplo.setting("secret")))}
local function ask(path) return {url = host .. "/api/" .. path, headers = head, own_certificate = true, timeout = 20} end
poll{who = "OPNsense", denied = "OPNsense refuses the key, or it has too few rights", ask = several(request), request = function() return {list = {ask("routes/gateway/status"), ask("diagnostics/system/system_time"), ask("diagnostics/system/system_resources"), ask("core/firmware/status")}} end, use = function(d)
  if type(d[1].items) ~= "table" then return "not understood" end
  local function ms(s) return tonumber(tostring(s or ""):match("[%d.]+")) end
  for i, g in ipairs(d[1].items) do
    if i > 8 then break end
    local k = "g_" .. tostring(g.name):lower():gsub("[^%w]", "_"):sub(1, 20)
    local dev = {id = k, name = g.name}
    -- "none" means that nothing is wrong.
    show(k .. "_up", g.status == "none" or g.status == "online", {name = "Online", type = "binary_sensor", class = "connectivity", device = dev})
    show(k .. "_loss", ms(g.loss), {name = "Loss", unit = "%", device = dev})
    show(k .. "_delay", ms(g.delay), {name = "Delay", unit = "ms", class = "duration", device = dev})
  end
  local t = d[2]
  show("uptime", t.uptime, {name = "On for"})
  show("load", tonumber(tostring(t.loadavg or ""):match("^[%d.]+")), {name = "Load"})
  local total, used = tonumber(pick(d[3], "memory.total")), tonumber(pick(d[3], "memory.used"))
  show("memory", total and used and total > 0 and math.floor(used / total * 1000 + 0.5) / 10 or nil, {name = "Memory used", unit = "%"})
  local f = d[4]
  show("version", f.product_version or pick(f, "product.product_version"), {name = "Version"})
  if f.status and f.status ~= "error" then show("update", f.status == "update" or f.status == "upgrade", {name = "Update waiting", type = "binary_sensor", class = "update"}) end
end}
