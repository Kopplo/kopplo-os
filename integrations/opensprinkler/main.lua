--@use web
local host = "http://" .. trim(kopplo.setting("address"))
local pw = "pw=" .. (kopplo.hash("md5", kopplo.setting("password")):gsub(".", function(c) return string.format("%02x", c:byte()) end))
local WRONG = {[2] = "wrong password", [16] = "not found", [32] = "not allowed", [48] = "not allowed"}
local again
local function tell(path, name) order({url = host .. path .. "&" .. pw}, name, again) end
again = poll{who = "OpenSprinkler", url = host .. "/ja?" .. pw, use = function(d)
  if d.result then return WRONG[d.result] or "error " .. tostring(d.result) end
  local s, on, names = d.settings, pick(d, "status.sn"), pick(d, "stations.snames")
  if type(s) ~= "table" or type(on) ~= "table" or type(names) ~= "table" then return "not understood" end
  show("enabled", s.en == 1, {name = "Watering allowed", type = "switch", on_set = function(v) tell("/cv?en=" .. (v and 1 or 0), "Watering allowed") end})
  show("delay", s.rd == 1 and math.max(0, math.ceil(((tonumber(s.rdst) or 0) - (tonumber(s.devt) or 0)) / 3600)) or 0, {name = "Rain delay", unit = "h", type = "number", min = 0, max = 168, step = 1, on_set = function(v) tell("/cv?rd=" .. math.floor(v), "Rain delay") end})
  show("level", tonumber(pick(d, "options.wl")), {name = "Water level", unit = "%", type = "number", min = 0, max = 250, step = 5, on_set = function(v) tell("/co?wl=" .. math.floor(v), "Water level") end})
  if (tonumber(pick(d, "options.sn1t")) or 0) > 0 then show("rain", s.sn1 == 1, {name = "Rain sensor", type = "binary_sensor", class = "moisture"}) end
  show("stop", true, {name = "Stop all watering", type = "button", on_set = function() tell("/cv?rsn=1", "Stop all watering") end})
  for i, x in ipairs(on) do
    local n = i - 1
    local name = names[i] or "Station " .. i
    -- A station that is turned off in OpenSprinkler, or that starts the pump, is left out.
    local byte, bit = n // 8 + 1, n % 8
    if (tonumber(pick(d, "stations.stn_dis." .. byte)) or 0) >> bit & 1 == 0 and s.mas ~= i then
      show("station_" .. i, x == 1, {name = name, type = "switch", on_set = function(v) tell("/cm?sid=" .. n .. (v and "&en=1&t=" .. math.floor(kopplo.setting("minutes")) * 60 or "&en=0"), name) end})
    end
  end
  for i, p in ipairs(type(pick(d, "programs.pd")) == "table" and d.programs.pd or {}) do
    local name = type(p[6]) == "string" and p[6] or type(p[#p]) == "string" and p[#p] or "Program " .. i
    show("program_" .. i, true, {name = "Run " .. name, type = "button", on_set = function() tell("/mp?pid=" .. i - 1 .. "&uwt=0", name) end})
  end
end}
