-- A device that answers with XML, or other text.
--@use web
-- plain(r, done): asks like `request` and gives the answer as text in d.s; for `ask` of poll.
local function plain(r, done)
  kopplo.http({url = r.url, method = r.method or r.body and "POST" or "GET", headers = r.headers, body = r.body, timeout = r.timeout or 10, max_body = r.max_body or 65536, own_certificate = r.own_certificate, keep = r.keep}, function(res)
    done(res.status >= 200 and res.status < 300 and {s = res.body or ""} or nil, res)
  end)
end
local SIGNS = {lt = "<", gt = ">", quot = '"', apos = "'", amp = "&"}
local function unescape(s)
  return (s:gsub("&(#?)(%w+);", function(n, x)
    if n == "" then return SIGNS[x] end
    local c = x:sub(1, 1) == "x" and tonumber(x:sub(2), 16) or tonumber(x)
    return c and c < 0x110000 and utf8.char(c) or ""
  end))
end
local function escape(s) return (tostring(s):gsub("[&<>\"']", {["&"] = "&amp;", ["<"] = "&lt;", [">"] = "&gt;", ['"'] = "&quot;", ["'"] = "&apos;"})) end
-- tag(s, "name"): what stands in the first <name>, without the spaces around it; or nil
local function tag(s, name)
  local x = s:match("<" .. name .. ">(.-)</" .. name .. ">") or s:match("<" .. name .. "%s[^>]*[^/]>(.-)</" .. name .. ">")
  return x and unescape(x:match("^%s*(.-)%s*$"))
end
-- each(s, "item"): goes through all <item>: for inside, attributes in each(s, "item") do
local function each(s, name)
  local at = 1
  return function()
    local from, to, a = s:find("<" .. name .. "([^%w_%-:][^>]*)>", at)
    local from2, to2 = s:find("<" .. name .. ">", at, true)
    if from2 and (not from or from2 <= from) then from, to, a = from2, to2, "" end
    if not from then return nil end
    if a:sub(-1) == "/" then at = to + 1 return "", a end
    local ends, after = s:find("</" .. name .. ">", to, true)
    if not ends then return nil end
    at = after + 1
    return s:sub(to + 1, ends - 1), a
  end
end
-- attr(attributes, "id"): the value of id="..."
local function attr(a, name) local x = (" " .. a):match("%s" .. name .. '%s*=%s*"([^"]*)"') return x and unescape(x) end
