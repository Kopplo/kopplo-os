--@use session
local secure = option("https") == true
local base = (secure and "https" or "http") .. "://" .. trim(kopplo.setting("address")) .. ":" .. math.floor(option("port") or 5000) .. "/webapi/"
local function enc(s) return (tostring(s):gsub("[^%w%-_.~]", function(c) return string.format("%%%02X", c:byte()) end)) end
local FORM = {["Content-Type"] = "application/x-www-form-urlencoded"}
local WRONG = {[400] = "wrong user name or password", [401] = "the account is off", [402] = "not allowed", [403] = "two-step login is on", [404] = "two-step login failed", [407] = "the hub's address is blocked"}
local why
-- The session goes along as a cookie. The NAS answers 200 also when it says no.
local cloud = session{header = "Cookie", before = "id=",
  sign_in = function() return {url = base .. "entry.cgi", headers = FORM, own_certificate = secure or nil,
    body = "api=SYNO.API.Auth&version=6&method=login&format=sid&session=kopplo&account=" .. enc(trim(kopplo.setting("user"))) .. "&passwd=" .. enc(kopplo.setting("password"))} end,
  use = function(d) why = WRONG[tonumber(pick(d, "error.code"))] return pick(d, "data.sid"), 3600 * 24 end}
local function ask(api, version, method, use, more)
  poll{who = "The NAS", denied = "The NAS refuses the login", keys = more.keys, every = more.every, first = more.first, ask = function(r, done, again)
    cloud(r, function(d, res)
      if why then return done(nil, {status = 0, error = why}) end
      local code = d and tonumber(pick(d, "error.code"))
      if code == 105 or code == 106 or code == 107 or code == 119 then res = {status = 401} d = nil end      -- the session is too old
      done(d, res)
    end)
  end, url = base .. "entry.cgi?api=" .. api .. "&version=" .. version .. "&method=" .. method, own_certificate = secure or nil, max_body = 262144, use = function(d)
    if type(d.data) ~= "table" then return pick(d, "error.code") and "error " .. pick(d, "error.code") or "not understood" end
    return use(d.data)
  end}
end
ask("SYNO.Core.System.Utilization", 1, "get", function(d)
  if type(d.cpu) ~= "table" then return "not understood" end
  show("cpu", (tonumber(d.cpu.user_load) or 0) + (tonumber(d.cpu.system_load) or 0) + (tonumber(d.cpu.other_load) or 0), {name = "Processor", unit = "%"})
  show_all(d, {{"memory.real_usage", "memory", "Memory used", "%"}})
  for _, n in ipairs(type(d.network) == "table" and d.network or {}) do
    if n.device == "total" then show_all(n, {{"rx", "received", "Received", "kB/s", "data_rate", 0.001}, {"tx", "sent", "Sent", "kB/s", "data_rate", 0.001}}) end
  end
end, {first = 1})
local keys = {}
ask("SYNO.Storage.CGI.Storage", 1, "load_info", function(d)
  if type(d.volumes) ~= "table" then return "not understood" end
  local function put(key, v, about) keys[key] = true show(key, v, about) end
  for _, v in ipairs(d.volumes) do
    local k, total, used = key_of(v.id or "volume"), tonumber(pick(v, "size.total")), tonumber(pick(v, "size.used"))
    local name = (v.id or "Volume"):gsub("_", " "):gsub("^%l", string.upper)
    if total and used and total > 0 then
      put(k .. "_used", tonumber(string.format("%.1f", used / total * 100)), {name = name .. ", used", unit = "%"})
      put(k .. "_free", tonumber(string.format("%.1f", (total - used) / 1e12)), {name = name .. ", free", unit = "TB", class = "data_size"})
    end
    put(k .. "_well", v.status == "normal", {name = name .. ", all is well", type = "binary_sensor"})
  end
  for _, x in ipairs(type(d.disks) == "table" and d.disks or {}) do
    if x.id then
      put(key_of(x.id) .. "_temperature", tonumber(x.temp), {name = (x.name or x.id) .. ", temperature", unit = "°C", class = "temperature"})
      put(key_of(x.id) .. "_well", x.status == "normal", {name = (x.name or x.id) .. ", all is well", type = "binary_sensor"})
    end
  end
end, {first = 4, every = 600, keys = keys})
