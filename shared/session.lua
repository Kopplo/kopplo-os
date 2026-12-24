-- A service on the internet that gives a token for a user name and a password.
-- local cloud = session{sign_in = function() return {url = ..., json = ...} end, use = function(d) return token, seconds end}
-- cloud(r, done) asks with "Authorization: Bearer <token>" and signs in again when the token is too old. Give it to poll as `ask`.
-- header, before: another header and what stands before the token; query = "sid" puts the token in the address instead.
-- refused: which answers mean a wrong password (400, 401 and 403). It is then tried again after 15 minutes, so that no account gets locked.
--@use web
local function session(s)
  local token, ends, waiting, no, no_until = nil, 0, {}, nil, 0
  local function now() return kopplo.now() or 0 end
  local function sign_in(done)
    if token and now() < ends then return done(token) end
    if no and now() < no_until then return done(nil, no) end
    waiting[#waiting + 1] = done
    if #waiting > 1 then return end
    request(s.sign_in(), function(d, res)
      local t, seconds
      if d then t, seconds = s.use(d) end
      token, ends, no = t, now() + (seconds or 3600) - 60, nil
      if not t then
        local wrong = res.status == 400 or res.status == 401 or res.status == 403
        res = {status = wrong and 401 or res.status == 200 and 502 or res.status, error = res.error}
        if wrong then no, no_until = res, now() + 900 end
      end
      local list = waiting
      waiting = {}
      for _, f in ipairs(list) do f(t, res) end
    end)
  end
  local function ask(r, done, again)
    sign_in(function(t, res)
      if not t then return done(nil, res) end
      local copy = {}
      for k, v in pairs(r) do copy[k] = v end
      copy.headers = {}
      if s.query then copy.url = r.url .. (r.url:find("?", 1, true) and "&" or "?") .. s.query .. "=" .. t
      else copy.headers[s.header or "Authorization"] = (s.before or "Bearer ") .. t end
      for k, v in pairs(s.headers or {}) do copy.headers[k] = v end
      for k, v in pairs(r.headers or {}) do copy.headers[k] = v end
      request(copy, function(d, x)
        if x.status == 401 and not again then
          if token == t then token = nil end
          return ask(r, done, true)
        end
        done(d, x)
      end)
    end)
  end
  return ask
end
