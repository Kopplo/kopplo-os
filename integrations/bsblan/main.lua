--@use web
local host = "http://" .. trim(kopplo.setting("address")) .. (option("passkey") and "/" .. trim(option("passkey")) or "")
local headers = option("user") and {Authorization = "Basic " .. kopplo.base64(option("user") .. ":" .. (option("password") or ""))} or nil
local MODE = {["0"] = "Protection", ["1"] = "Automatic", ["2"] = "Reduced", ["3"] = "Comfort"}
local BACK = {Protection = "0", Automatic = "1", Reduced = "2", Comfort = "3"}
local again
local function write(p, v, name) order({url = host .. "/JS", headers = headers, json = {Parameter = p, Value = tostring(v), Type = "1"}}, name, again) end
local function circuit(d, k, tail, p)
  local function v(n) local x = d[tostring(n)] return type(x) == "table" and (x.error or 0) == 0 and x.value ~= "---" and x.value or nil end
  local function number(n) return tonumber(v(n)) end
  if v(p.mode) == nil then return end
  show(k .. "temperature", number(p.now), {name = "Room temperature" .. tail, unit = "°C", class = "temperature"})
  show(k .. "set", number(p.set), {name = "Set temperature" .. tail, unit = "°C", class = "temperature", type = "number", min = number(p.min) or 8, max = number(p.max) or 30, step = 0.5, on_set = function(x) write(p.set, x, "Set temperature" .. tail) end})
  show(k .. "mode", MODE[tostring(v(p.mode)):match("^%d")], {name = "Mode" .. tail, type = "select", options = {"Automatic", "Comfort", "Reduced", "Protection"}, on_set = function(x) write(p.mode, BACK[x], "Mode" .. tail) end})
  local s = d[tostring(p.state)]
  if type(s) == "table" and s.desc and s.desc ~= "" then show(k .. "status", s.desc, {name = "State" .. tail, type = "sensor"}) end
end
local ONE, TWO = {mode = 700, set = 710, min = 714, max = 716, now = 8740, state = 8000}, {mode = 1000, set = 1010, min = 1014, max = 1016, now = 8770, state = 8001}
local two = kopplo.setting("second")
again = poll{who = "The BSB-LAN adapter", denied = "The BSB-LAN adapter refuses the login", max_body = 32768, url = host .. "/JQ=700,710,714,716,8000,8740,8700,1600,1610,1614,8830,3113,8310,8743" .. (two and ",1000,1010,1014,1016,8001,8770" or ""), headers = headers, use = function(d)
  if type(d["700"]) ~= "table" and type(d["1600"]) ~= "table" then return "not understood" end
  circuit(d, "", "", ONE)
  if two then circuit(d, "c2_", ", circuit 2", TWO) end
  local function v(n) local x = d[n] return type(x) == "table" and (x.error or 0) == 0 and tonumber(x.value) or nil end
  for _, x in ipairs{{"8700", "outside", "Outside temperature"}, {"8310", "boiler", "Boiler temperature"}, {"8743", "flow", "Flow temperature"}, {"8830", "water", "Hot water"}} do
    if v(x[1]) then show(x[2], v(x[1]), {name = x[3], unit = "°C", class = "temperature"}) end
  end
  if v("3113") then show("energy", v("3113"), {name = "Energy in total", unit = "kWh", class = "energy"}) end
  if v("1610") then show("water_set", v("1610"), {name = "Set hot water", unit = "°C", class = "temperature", type = "number", min = 30, max = v("1614") or 65, step = 1, on_set = function(x) write(1610, x, "Set hot water") end}) end
  if v("1600") then show("water_on", v("1600") == 1, {name = "Hot water", type = "switch", on_set = function(x) write(1600, x and 1 or 0, "Hot water") end}) end
end}
