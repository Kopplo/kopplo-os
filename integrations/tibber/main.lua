local QUERY = "{viewer{homes{appNickname currentSubscription{priceInfo(resolution:QUARTER_HOURLY){current{currency}today{total startsAt level}tomorrow{total startsAt level}}}consumption(resolution:DAILY,last:1){nodes{consumption cost}}}}}"
local slots, last, busy, fails, wait_until = {}, 0, false, 0, 0
kopplo.entity{key = "level", name = "Price level"}
kopplo.entity{key = "used_yesterday", name = "Used yesterday", unit = "kWh", class = "energy"}
local currency

local LEVEL = {VERY_CHEAP = "Very cheap", CHEAP = "Cheap", NORMAL = "Normal", EXPENSIVE = "Expensive", VERY_EXPENSIVE = "Very expensive"}

-- "2026-12-23T00:15:00.000+01:00" as seconds since 1970
local function epoch(s)
  local y, m, d, h, mi, sign, oh, om = tostring(s):match("^(%d+)-(%d+)-(%d+)T(%d+):(%d+).*([+-])(%d+):(%d+)$")
  if not y then return end
  y, m, d = tonumber(y), tonumber(m), tonumber(d)
  if m <= 2 then y, m = y - 1, m + 12 end
  local off = (oh * 60 + om) * 60
  return math.tointeger((365 * y + y // 4 - y // 100 + y // 400 + (153 * (m - 3) + 2) // 5 + d - 719469) * 86400 + h * 3600 + mi * 60 - (sign == "+" and off or -off))
end

local function show()
  local now = kopplo.now()
  if not now or not currency then return end
  for _, s in ipairs(slots) do
    if now >= s[1] and now < s[2] then
      kopplo.update("price", s[3])
      return kopplo.update("level", LEVEL[s.level])
    end
  end
  kopplo.update("price", nil)
  kopplo.update("level", nil)
end

local function failed(why)
  fails = fails + 1
  wait_until = kopplo.now() + math.min(3600, 60 * 2 ^ fails)
  kopplo.status("No prices from Tibber: %s", why)
end

local function fetch()
  busy = true
  kopplo.http({url = "https://api.tibber.com/v1-beta/gql", method = "POST", timeout = 20, max_body = 60000, body = kopplo.json_encode({query = QUERY}),
    headers = {Authorization = "Bearer " .. kopplo.setting("token"), ["Content-Type"] = "application/json"}}, function(res)
    busy = false
    if res.status == 401 or res.status == 403 then return failed("the token is not accepted") end
    local d = res.status == 200 and kopplo.json_decode(res.body)
    if type(d) ~= "table" then return failed(res.error or res.status) end
    local homes = type(d.data) == "table" and type(d.data.viewer) == "table" and d.data.viewer.homes
    if type(homes) ~= "table" then return failed("the token is not accepted") end
    local home = homes[kopplo.setting("home")]
    local sub = home and home.currentSubscription
    if type(sub) ~= "table" or type(sub.priceInfo) ~= "table" then return failed("this home has no agreement with Tibber") end
    local info, list = sub.priceInfo, {}
    for _, day in ipairs{info.today or {}, info.tomorrow or {}} do
      for _, x in ipairs(day) do
        local at = epoch(x.startsAt)
        if at and x.total then
          if #list > 0 then list[#list][2] = math.min(at, list[#list][1] + 3600) end
          list[#list + 1] = {at, at + (list[#list] and list[#list][2] - list[#list][1] or 900), x.total, level = x.level}
        end
      end
    end
    if #list == 0 then return failed("no prices yet") end
    if not currency then
      currency = type(info.current) == "table" and info.current.currency or "SEK"
      kopplo.entity{key = "price", name = "Electricity price", unit = currency .. "/kWh", class = "monetary"}
      kopplo.entity{key = "paid_yesterday", name = "Paid yesterday", unit = currency, class = "monetary"}
    end
    slots, last, fails = list, kopplo.now(), 0
    kopplo.series("price", list)
    local y = type(home.consumption) == "table" and type(home.consumption.nodes) == "table" and home.consumption.nodes[1]
    kopplo.update("used_yesterday", y and y.consumption or nil)
    kopplo.update("paid_yesterday", y and y.cost or nil)
    kopplo.status()
    show()
  end)
end

-- Asks when something is missing: today's prices, or tomorrow's once they are out at about 13.
-- Every hub waits a little differently, so they do not all ask in the same second.
local spread = math.random(0, 900)
local function look()
  show()
  local t = kopplo.time()
  if not t or busy or kopplo.now() < wait_until then return end
  local till = #slots > 0 and slots[#slots][2] or 0
  local missing = till <= kopplo.now()
  if till <= t.tomorrow and kopplo.now() > t.midnight + 13 * 3600 + spread and kopplo.now() - last > 1200 then missing = true end
  if missing or kopplo.now() - last > 6 * 3600 then fetch() end
end
kopplo.after(1, look)
kopplo.every(30, look)
