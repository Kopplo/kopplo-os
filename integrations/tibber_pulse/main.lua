--@use web
local host = "http://" .. trim(kopplo.setting("address"))
local headers = {Authorization = "Basic " .. kopplo.base64("admin:" .. trim(kopplo.setting("password")))}
local node = math.floor(kopplo.setting("node"))
local VALUES = {
  ["1.8.0"] = {"energy", "Energy from the grid", "kWh", "energy"}, ["2.8.0"] = {"energy_out", "Energy to the grid", "kWh", "energy"}, ["16.7.0"] = {"power", "Power, plus is buying", "W", "power"}, ["1.7.0"] = {"power_in", "Power from the grid", "W", "power"}, ["2.7.0"] = {"power_out", "Power to the grid", "W", "power"},
}
for i, c in ipairs{20, 40, 60} do
  VALUES[c + 1 .. ".7.0"] = {"power_l" .. i, "Power L" .. i, "W", "power"}
  VALUES[(c == 20 and 36 or c == 40 and 56 or 76) .. ".7.0"] = {"power_l" .. i, "Power L" .. i, "W", "power"}
  VALUES[c + 11 .. ".7.0"] = {"current_l" .. i, "Current L" .. i, "A", "current"}
  VALUES[c + 12 .. ".7.0"] = {"voltage_l" .. i, "Voltage L" .. i, "V", "voltage"}
end
local function put(code, x) local v = VALUES[code] if v and x then show(v[1], tonumber(string.format("%.3f", v[3] == "kWh" and x / 1000 or x)), {name = v[2], unit = v[3], class = v[4]}) return true end end
-- Swedish, Norwegian and Dutch meters send lines of text: 1-0:1.7.0(0001.234*kW)
local function text(s)
  local any, saw = false, {}
  for code, x, k in s:gmatch("1%-%d+:(%d+%.%d+%.%d+)[%*%d]*%(([%d%.%-]+)%*(k?)[WVA]") do
    x = tonumber(x) and tonumber(x) * (k == "k" and 1000 or 1)
    saw[code] = x
    any = put(code, x) or any
  end
  if not saw["16.7.0"] and saw["1.7.0"] and saw["2.7.0"] then put("16.7.0", saw["1.7.0"] - saw["2.7.0"]) end
  return any
end
-- German meters send SML: after the seven bytes 77 07 01 00 and the code come state, time, unit, scale and value, each with its length in front.
local function sml(s)
  local any, at = false, 1
  while true do
    local from = s:find("\x77\x07\x01\x00", at, true)
    if not from or from + 10 > #s then return any end
    local code, p, items = string.format("%d.%d.%d", s:byte(from + 4, from + 6)), from + 8, {}
    for i = 1, 5 do
      local b = s:byte(p)
      if not b then return any end
      local n = b & 15
      if b >> 4 == 7 then                     -- the time can be a list of two
        local q = p + 1
        for _ = 1, n do q = q + math.max(1, (s:byte(q) or 1) & 15) end
        p = q
      else
        local raw = s:sub(p + 1, p + n - 1)
        if (b >> 4 == 5 or b >> 4 == 6) and #raw > 0 and #raw <= 8 then items[i] = string.unpack((b >> 4 == 5 and ">i" or ">I") .. #raw, raw) end
        p = p + math.max(n, 1)
      end
    end
    local unit, x = items[3], items[5]
    if x and (unit == 27 or unit == 30 or unit == 33 or unit == 35) then any = put(code, x * 10.0 ^ (items[4] or 0)) or any end
    at = from + 8
  end
end
local paths, i = {"/data.json?node_id=", "/node_data.json?node_id="}, 1
poll{who = "The Tibber bridge", denied = "The Tibber bridge refuses the password", ask = function(r, done)
  kopplo.http({url = host .. paths[i] .. node, headers = headers, max_body = 16384}, function(res)
    if res.status == 404 then i = 3 - i end           -- newer bridges have another address
    local s = res.body or ""
    done(res.status == 200 and #s > 0 and {s = s} or nil, res)
  end)
end, url = host, use = function(d)
  if not (text(d.s) or sml(d.s)) then return "the meter's language is not understood" end
end}
