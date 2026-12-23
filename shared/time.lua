-- "2026-12-22T00:15:00+01:00", "...Z" or without a zone (then `offset` seconds, or 0) as seconds since 1970; nil when it is something else.
local function epoch(s, offset)
  local y, m, d, h, mi, rest = tostring(s or ""):match("^(%d%d%d%d)%-(%d%d)%-(%d%d)[T ](%d%d):(%d%d)(.*)$")
  if not y then return nil end
  y, m, d = tonumber(y), tonumber(m), tonumber(d)
  if m <= 2 then y, m = y - 1, m + 12 end
  local n = (365 * y + y // 4 - y // 100 + y // 400 + (153 * (m - 3) + 2) // 5 + d - 719469) * 86400 + tonumber(h) * 3600 + tonumber(mi) * 60
  local sec = tonumber(rest:match("^:(%d%d)")) or 0
  local sign, oh, om = rest:match("([+-])(%d%d):?(%d%d)$")
  local off = offset or 0
  if rest:sub(-1) == "Z" then off = 0
  elseif sign then off = (tonumber(oh) * 60 + tonumber(om)) * (sign == "-" and -60 or 60) end
  return math.tointeger(n + sec - off)
end
