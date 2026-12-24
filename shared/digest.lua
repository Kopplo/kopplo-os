-- A login where the device first asks a riddle ("Digest"), as printers, cameras and Shelly devices do.
-- local ask = digest(user, password): ask(r, done) is used like `request`, or as `ask` of poll and order.
--@use web
local function hex(s) return (s:gsub(".", function(c) return string.format("%02x", c:byte()) end)) end
local function digest(user, password)
  local riddle, count = nil, 0
  local function answer(r)
    count = count + 1
    local kind = (riddle.algorithm or "MD5"):upper():find("256") and "sha256" or "md5"
    local function h(s) return hex(kopplo.hash(kind, s)) end
    local path, nc, own = r.url:match("^%w+://[^/]+(.*)$"), string.format("%08x", count), hex(kopplo.random(8))
    if path == "" then path = "/" end
    local method = r.method or (r.json or r.body) and "POST" or "GET"
    local a, b = h(user .. ":" .. (riddle.realm or "") .. ":" .. password), h(method .. ":" .. path)
    local qop = riddle.qop and "auth"
    local proof = qop and h(table.concat({a, riddle.nonce, nc, own, qop, b}, ":")) or h(a .. ":" .. riddle.nonce .. ":" .. b)
    return string.format('Digest username="%s", realm="%s", nonce="%s", uri="%s", response="%s"', user, riddle.realm or "", riddle.nonce, path, proof)
      .. (riddle.algorithm and ", algorithm=" .. riddle.algorithm or "") .. (riddle.opaque and ', opaque="' .. riddle.opaque .. '"' or "")
      .. (qop and ", qop=auth, nc=" .. nc .. ', cnonce="' .. own .. '"' or "")
  end
  local function ask(r, done, again)
    local copy = {}
    for k, v in pairs(r) do copy[k] = v end
    copy.keep, copy.headers = {"www-authenticate"}, {}
    for k, v in pairs(r.headers or {}) do copy.headers[k] = v end
    if riddle then copy.headers.Authorization = answer(r) end
    request(copy, function(d, res)
      local told = res.status == 401 and res.headers and res.headers["www-authenticate"]
      if told and told:find("[Dd]igest") and not again then
        riddle, count = {}, 0
        for k, v in told:gmatch('(%w+)="([^"]*)"') do riddle[k:lower()] = v end
        for k, v in told:gmatch('(%w+)=([^",%s]+)') do riddle[k:lower()] = riddle[k:lower()] or v end
        if riddle.nonce then return ask(r, done, true) end
        riddle = nil
      end
      done(d, res)
    end)
  end
  return ask
end
