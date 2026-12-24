-- Numbers an add-on counts together, which stay through a restart.
-- local s = stored{total = 0}: a table with what was kept, or this at first. s:keep() writes it, at most every 15 minutes: a power cut loses that much at most.
-- s:keep(true) writes it now, for something rare such as a new day.
local function stored(first)
  local s, written, due = {}, -1e9, false
  local old = kopplo.json_decode(kopplo.kept("numbers") or "")
  for k, v in pairs(first) do s[k] = v end
  for k, v in pairs(type(old) == "table" and old or {}) do s[k] = v end
  function s:keep(now)
    local t = kopplo.now()
    if not t or not now and t - written < 900 then due = true return end
    local x = {}
    for k, v in pairs(self) do if type(v) ~= "function" then x[k] = v end end
    written, due = t, false
    kopplo.keep("numbers", kopplo.json_encode(x))
  end
  kopplo.every(300, function() if due then s:keep() end end)
  return s
end
