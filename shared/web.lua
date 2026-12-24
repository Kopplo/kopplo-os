-- A device or service that answers with JSON.
--@use contact
-- pick(d, "a.b.1.c"): the value deep inside, or nil. Lists begin at 1.
local function pick(d, path)
  for part in path:gmatch("[^.]+") do
    if type(d) ~= "table" then return nil end
    local n = math.tointeger(tonumber(part))
    if n and d[n] ~= nil then d = d[n] else d = d[part] end          -- a place in a list, or a name that is a number
  end
  return d
end
-- show_all(d, {{"path.in.it", "key", "Name", "W", "power", factor or map or function, type=, device=, ...}, ...}, prefix, device)
-- Texts that are numbers count as numbers when there is a unit.
local function show_all(d, list, prefix, device)
  for _, v in ipairs(list) do
    local x, f = pick(d, v[1]), v[6]
    if v[4] and type(x) == "string" then x = tonumber(x) end
    if x ~= nil then
      if type(f) == "number" then x = type(x) == "number" and tonumber(string.format("%.4f", x * f)) or nil
      elseif type(f) == "table" then x = f[x]
      elseif f then x = f(x, d) end
    end
    if type(x) == "table" then x = nil end
    show((prefix or "") .. v[2], x, {name = v[3], unit = v[4], class = v[5], type = v.type, device = v.device or device, min = v.min, max = v.max, step = v.step, options = v.options, on_set = v.on_set})
  end
end
-- request{url=, method=, headers=, json= or body=, own_certificate=, timeout=, max_body=}, function(d, res) end; d is nil when it went wrong
local function request(r, done)
  local headers = {}
  for k, v in pairs(r.headers or {}) do headers[k] = v end
  if r.json then headers["Content-Type"] = "application/json" end
  kopplo.http({url = r.url, method = r.method or (r.json or r.body) and "POST" or "GET", headers = headers, body = r.json and kopplo.json_encode(r.json) or r.body,
    timeout = r.timeout or 10, max_body = r.max_body or 65536, own_certificate = r.own_certificate, keep = r.keep}, function(res)
    local d = res.status >= 200 and res.status < 300 and (kopplo.json_decode(res.body)) or nil
    done(type(d) == "table" and d or nil, res)
  end)
end
-- One poll at a time, also when there are several: small devices do not like two questions at once.
local turns, taken = {}, false
local function turn(f)
  if f then turns[#turns + 1] = f end
  if taken or #turns == 0 then return end
  taken = true
  table.remove(turns, 1)(function() taken = false turn() end)
end
-- poll{who = "The meter", every = 30, url = or request = function() return {...} end, use = function(d) end}: `use` may return a
-- text when the answer is not what it should be. ask = what asks instead of `request`, such as a session. Gives a function that asks at once, for after a change.
local function poll(p)
  local line, busy, wait = p.line or contact(p.keys), false, 0
  local every, ask = p.every or option("interval") or 30, nil
  -- What is asked seldom is tried again sooner after a failure.
  local function failed(...)
    line.failed(...)
    if every > 120 then kopplo.after(math.min(every, 60 * math.min(line.count(), 10)), function() ask(true) end) end
  end
  function ask(quiet)
    if busy then return end
    if not quiet and wait > 0 then wait = wait - 1 return end
    local r = p.request and p.request() or {url = p.url, headers = p.headers, own_certificate = p.own_certificate, max_body = p.max_body, keep = p.keep}
    if r.skip then return end
    busy = true
    wait = line.rest()
    turn(function(free) (p.ask or request)(r, function(d, res)
      busy = false
      free()
      if (res.status == 401 or res.status == 403) then
        if p.refused then p.refused(res) end
        return failed(p.denied or p.who .. " refuses the login")
      end
      if not d then return failed(p.who .. " does not answer: %s", res.error or (res.status == 200 and "not understood" or "HTTP " .. res.status)) end
      local wrong = p.use(d, res)
      if wrong then return failed(p.who .. " does not answer: %s", wrong) end
      line.ok()
    end) end)
  end
  kopplo.after(p.first or 1, ask)
  kopplo.every(every, ask)
  return function() ask(true) end
end
-- order(r, name, again): sends a change and tells the log when it was refused; then reads again.
local function order(r, name, again, ask)
  ;(ask or request)(r, function(_, res)
    if res.status < 200 or res.status > 299 then kopplo.log("The device did not accept the change", name, res.error or "HTTP " .. res.status) end
    if again then kopplo.after(1, again) end
  end)
end
