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
-- stamp(t): seconds since 1970 as "2026-12-22T00:15:00Z"
local function stamp(t)
  t = math.floor(t)
  local z, s = t // 86400 + 719468, t % 86400
  local era = z // 146097
  local doe = z - era * 146097
  local yoe = (doe - doe // 1460 + doe // 36524 - doe // 146096) // 365
  local doy = doe - (365 * yoe + yoe // 4 - yoe // 100)
  local mp = (5 * doy + 2) // 153
  local m = mp < 10 and mp + 3 or mp - 9
  return string.format("%04d-%02d-%02dT%02d:%02d:%02dZ", yoe + era * 400 + (m <= 2 and 1 or 0), m, doy - (153 * mp + 2) // 5 + 1, s // 3600, s // 60 % 60, s % 60)
end
