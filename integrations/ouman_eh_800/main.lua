--@use xml
local host = "http://" .. trim(kopplo.setting("address"))
local MODES = {["0"] = "Automatic", ["3"] = "Normal temperature", ["1"] = "Lower temperature", ["2"] = "Much lower temperature", ["5"] = "Off", ["6"] = "Valve by hand"}
local HOME = {["0"] = "Home", ["1"] = "Away", ["2"] = "Off"}
-- key, name, unit, class, the register, and for what can be set: the lowest, the highest and the step
local LIST = {{"outside", "Outside temperature", "°C", "temperature", "S_227_85"}, {"flow", "Flow temperature", "°C", "temperature", "S_259_85"}, {"flow_set", "Flow temperature wanted", "°C", "temperature", "S_275_85"}, {"valve", "Valve", "%", nil, "S_272_85"},
  {"room", "Room temperature", "°C", "temperature", "S_261_85", room = true}, {"set", "Set room temperature", "°C", "temperature", "S_81_85", 5, 30, 0.5, room = true}, {"adjust", "Fine adjustment", "°C", nil, "S_102_85", -4, 4, 0.5, room = true}, {"adjust", "Fine adjustment", "°C", nil, "S_134_85", -4, 4, 0.5, room = false},
  {"flow_lowest", "Lowest flow temperature", "°C", "temperature", "S_54_85", 5, 95, 1}, {"flow_highest", "Highest flow temperature", "°C", "temperature", "S_55_85", 5, 95, 1},
  {"curve_cold", "Curve at -20 °C", "°C", "temperature", "S_61_85", 0, 99, 1}, {"curve_zero", "Curve at 0 °C", "°C", "temperature", "S_63_85", 0, 99, 1}, {"curve_mild", "Curve at 20 °C", "°C", "temperature", "S_65_85", 0, 99, 1}}
local ids = {"S_135_85", "S_59_85", "S_261_111", "S_1000_0"}
for _, v in ipairs(LIST) do ids[#ids + 1] = v[5] end
local function values(s) local t = {} for k, v in s:gmatch("([^=;?]+)=([^;]*)") do t[k] = v:match("^%s*(.-)%s*$") end return t end
local again
local function update(what, name)
  local tries = 0
  local function go()
    tries = tries + 1
    plain({url = host .. "/update?" .. what .. ";"}, function(d, res)
      -- 404: not signed in yet
      if not d and res.status == 404 and tries == 1 then
        return plain({url = host .. "/login?uid=" .. trim(kopplo.setting("user")) .. ";pwd=" .. trim(kopplo.setting("password")) .. ";"}, function(l)
          if l and values(l.s).result == "ok" then return go() end
          kopplo.log("The Ouman refuses the password", name)
        end)
      end
      if not d then kopplo.log("The device did not accept the change", name, res.error or "HTTP " .. res.status) end
      kopplo.after(1, again)
    end)
  end
  go()
end
again = poll{who = "The Ouman", ask = plain, url = host .. "/request?" .. table.concat(ids, ";") .. ";", use = function(d)
  local v = values(d.s)
  if not tonumber(v["S_227_85"]) then return "not understood" end
  local room = (v["S_261_111"] or ""):match("^on") ~= nil
  for _, x in ipairs(LIST) do
    local n = tonumber(v[x[5]])
    if n and (x.room == nil or x.room == room) then
      show(x[1], n, {name = x[2], unit = x[3], class = x[4], type = x[6] and "number" or nil, min = x[6], max = x[7], step = x[8], on_set = x[6] and function(to) update("@_" .. x[5] .. "=" .. string.format(x[8] == 1 and "%.0f" or "%.1f", to), x[2]) end or nil})
    end
  end
  show("mode", MODES[v["S_59_85"]] or "Unknown", {name = "Runs", type = "select", options = {"Automatic", "Normal temperature", "Lower temperature", "Much lower temperature", "Off"}, on_set = function(to) for n, name in pairs(MODES) do if name == to then update("S_59_85=" .. n, "Runs") end end end})
  show("home", HOME[v["S_135_85"]] or "Unknown", {name = "Home or away", type = "select", options = {"Home", "Away", "Off"}, on_set = function(to) for n, name in pairs(HOME) do if name == to then update("S_135_85=" .. n .. ";S_222_85=" .. n, "Home or away") end end end})
  if v["S_1000_0"] and v["S_1000_0"] ~= "" then show("status", v["S_1000_0"], {name = "State", type = "sensor"}) end
end}
