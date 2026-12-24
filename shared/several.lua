-- Several questions for one look at a device, one after another.
--@use web
-- poll{ask = several(request), request = function() return {list = {{url = ...}, {url = ...}}} end, use = function(d) d[1], d[2] ... end}
-- The first must be answered; what others do not answer is an empty table. With all = true every one must be answered.
local function several(ask)
  return function(r, done)
    local out = {}
    local function step(i)
      local q = r.list[i]
      if not q then return done(out, {status = 200}) end
      ask(q, function(d, res)
        if not d and (i == 1 or r.all or res.status == 0) then return done(nil, res) end
        out[i] = d or {}
        step(i + 1)
      end)
    end
    step(1)
  end
end
