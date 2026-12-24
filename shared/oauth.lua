-- A service on the internet that gives short-lived keys ("OAuth").
--@use session
-- local cloud = oauth{who = "Netatmo", url = "https://.../token", id =, secret =, basic =, json =, headers =, extra = {audience = ...}, and one of
--   (nothing)            the id and the secret are the login ("client credentials")
--   refresh = "text"     what the owner has pasted; a newer one that the service sends is remembered
--   device = {url =, scope =}   the owner opens a page and approves; the address and the code are shown on the hub
-- }: cloud(r, done) asks like `request`. Until the owner has approved, questions wait.
local function enc(s) return (tostring(s):gsub("[^%w%-_.~]", function(c) return string.format("%%%02X", c:byte()) end)) end
local function form(t)
  local o = {}
  for k, v in pairs(t) do o[#o + 1] = enc(k) .. "=" .. enc(v) end
  table.sort(o)
  return table.concat(o, "&")
end
local function oauth(p)
  local FORM = {["Content-Type"] = "application/x-www-form-urlencoded"}
  local first = p.refresh and trim(p.refresh) or p.device and "" or nil
  -- What is remembered belongs to what was pasted: a new text there counts again.
  local mark, refresh, waiting = p.refresh and first:sub(-12) .. "\n" or "", first, {}
  local old = first and kopplo.kept("refresh")
  if old and old:sub(1, #mark) == mark then refresh = old:sub(#mark + 1) end
  local function ask_token(body)
    for k, v in pairs(p.extra or {}) do body[k] = v end
    local headers = {}
    for k, v in pairs(p.json and {} or FORM) do headers[k] = v end
    for k, v in pairs(p.headers or {}) do headers[k] = v end
    if p.basic then headers.Authorization = "Basic " .. kopplo.base64(p.id .. ":" .. (p.secret or ""))
    elseif p.id then body.client_id, body.client_secret = p.id, p.secret end
    return {url = p.url, method = "POST", headers = headers, json = p.json and body or nil, body = not p.json and form(body) or nil}
  end
  local function use(d)
    local t, r = d.access_token or d.accessToken, d.refresh_token or d.refreshToken
    if t and first and r and r ~= refresh then refresh = r kopplo.keep("refresh", mark .. r) end
    return t, tonumber(d.expires_in or d.expiresIn) or 3600
  end
  local refused = 0
  local cloud = session{headers = p.send, sign_in = function()
    return ask_token(first and {grant_type = not p.json and "refresh_token" or nil, [p.json and "refreshToken" or "refresh_token"] = refresh} or {grant_type = "client_credentials", scope = p.scope})
  end, use = function(d) refused = 0 return use(d) end}
  if not p.device then return cloud end

  local approve
  local function failed(res)
    kopplo.status(p.who .. " does not answer: %s", res.error or "HTTP " .. res.status)
    kopplo.after(60, approve)
  end
  function approve()
    request({url = p.device.url, method = "POST", headers = FORM, body = form{client_id = p.id, scope = p.device.scope}}, function(d, res)
      if not d or not d.device_code then return failed(res) end
      local ends, wait = kopplo.now() + (tonumber(d.expires_in) or 300), tonumber(d.interval) or 5
      kopplo.status("Open %s and approve. The code is %s", d.verification_uri_complete or d.verification_uri, d.user_code)
      local function look()
        if kopplo.now() > ends then return approve() end
        request(ask_token{grant_type = "urn:ietf:params:oauth:grant-type:device_code", device_code = d.device_code}, function(a)
          if not a or not use(a) or refresh == "" then return kopplo.after(wait, look) end
          kopplo.status()
          local list = waiting
          waiting = {}
          for _, f in ipairs(list) do f() end
        end)
      end
      kopplo.after(wait, look)
    end)
  end
  if refresh == "" then kopplo.after(1, approve) end
  return function(r, done)
    local function go()
      cloud(r, function(d, res)
        -- Refused several times in a row: the approval is gone, so ask the owner again.
        refused = res.status == 401 and refused + 1 or 0
        if refused >= 8 then refused, refresh = 0, "" kopplo.keep("refresh", "") kopplo.after(1, approve) end
        done(d, res)
      end)
    end
    if refresh == "" then waiting[#waiting + 1] = go else go() end
  end
end
