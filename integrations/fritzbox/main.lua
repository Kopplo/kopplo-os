--@use xml
local host = "http://" .. trim(kopplo.setting("address"))
local sid
-- The FRITZ!Box wants the password hashed together with its question, in letters of two bytes.
local function sign_in(done)
  plain({url = host .. "/login_sid.lua"}, function(d, res)
    local question = d and tag(d.s, "Challenge")
    if not question then return done(false, d and {status = 200} or res) end
    local s = {}
    for _, c in utf8.codes(question .. "-" .. kopplo.setting("password"), true) do s[#s + 1] = string.pack("<I2", c > 255 and 46 or c) end
    local answer = question .. "-" .. kopplo.hash("md5", table.concat(s), nil, "hex")
    plain({url = host .. "/login_sid.lua?username=" .. trim(kopplo.setting("user")):gsub("[^%w]", function(c) return string.format("%%%02X", c:byte()) end) .. "&response=" .. answer}, function(e, r)
      local id = e and tag(e.s, "SID")
      if not id then return done(false, e and {status = 200} or r) end
      if id:match("^0*$") then return done(false, {status = 403}) end
      sid = id
      done(true)
    end)
  end)
end
local function ask(r, done, second)
  local function go()
    plain({url = r.url .. "&sid=" .. sid, max_body = 131072}, function(d, res)
      if res.status == 403 and not second then sid = nil return ask(r, done, true) end
      done(d, res)
    end)
  end
  if sid then return go() end
  sign_in(function(ok, res) if ok then go() else done(nil, res) end end)
end
local again
local function command(ain, cmd, more, name) order({url = host .. "/webservices/homeautoswitch.lua?ain=" .. ain:gsub(" ", "%%20") .. "&switchcmd=" .. cmd .. (more or "")}, name, again, ask) end
again = poll{who = "The FRITZ!Box", denied = "The FRITZ!Box refuses the login", ask = ask, url = host .. "/webservices/homeautoswitch.lua?switchcmd=getdevicelistinfos", use = function(d)
  if not d.s:find("<devicelist", 1, true) then return "not understood" end
  for x, a in each(d.s, "device") do
    local ain = attr(a, "identifier")
    local function n(name) return tonumber(tag(x, name)) end
    -- A device of two parts stands twice; the first part says nothing of use.
    if ain and (x:find("<switch>", 1, true) or x:find("<hkr>", 1, true) or x:find("<simpleonoff>", 1, true) or x:find("<levelcontrol>", 1, true) or x:find("<alert>", 1, true) or x:find("<powermeter>", 1, true) or x:find("<temperature>", 1, true)) then
      local k = "f" .. key_of(ain:gsub("[^%w]", "")):sub(-7) .. "_"
      local name = tag(x, "name") or ain
      local about = {id = k:sub(1, -2), name = name, maker = attr(a, "manufacturer"), model = attr(a, "productname")}
      local here = n("present") == 1
      show(k .. "contact", here, {name = "In contact", type = "binary_sensor", class = "connectivity", device = about})
      if here then
        local function put(key, value, title, unit, class) if value then show(k .. key, value, {name = title, unit = unit, class = class, device = about}) end end
        put("temperature", n("celsius") and n("celsius") / 10, "Temperature", "°C", "temperature")
        put("humidity", n("rel_humidity"), "Humidity", "%", "humidity")
        put("power", n("power") and n("power") / 1000, "Power", "W", "power")
        put("energy", n("energy") and n("energy") / 1000, "Energy", "kWh", "energy")
        put("voltage", n("voltage") and n("voltage") / 1000, "Voltage", "V", "voltage")
        put("battery", n("battery"), "Battery", "%", "battery")
        local sw, on, h, level, alert = tag(x, "switch"), tag(x, "simpleonoff"), tag(x, "hkr"), tag(x, "levelcontrol"), tag(x, "alert")
        if sw then show(k .. "on", tag(sw, "state") == "1", {name = "On", type = "switch", device = about, on_set = function(v) command(ain, v and "setswitchon" or "setswitchoff", nil, name) end})
        elseif on then show(k .. "on", tag(on, "state") == "1", {name = "On", type = "switch", device = about, on_set = function(v) command(ain, "setsimpleonoff", "&onoff=" .. (v and 1 or 0), name) end}) end
        if level and tonumber(tag(level, "levelpercentage")) then
          local blind = x:find("<blind>", 1, true)
          show(k .. "level", tonumber(tag(level, "levelpercentage")), {name = blind and "Closed" or "Brightness", unit = "%", type = "number", min = 0, max = 100, step = 1, device = about, on_set = function(v) command(ain, "setlevelpercentage", "&level=" .. math.floor(v), name) end})
          if blind then show(k .. "move", "Stop", {name = "Move", type = "select", options = {"Open", "Close", "Stop"}, device = about, on_set = function(v) command(ain, "setblind", "&target=" .. v:lower(), name) end}) end
        end
        if alert and not level then show(k .. "alert", tonumber(tag(alert, "state")) ~= 0, {name = "Open or alarm", type = "binary_sensor", class = "opening", device = about}) end
        if h then
          local t = tonumber(tag(h, "tsoll"))
          show(k .. "mode", t == 253 and "Off" or t == 254 and "Fully open" or t and t == tonumber(tag(h, "komfort")) and "Comfort" or t and t == tonumber(tag(h, "absenk")) and "Saving" or "By hand", {name = "Mode", type = "select", options = {"Comfort", "Saving", "Off", "Fully open"}, device = about, on_set = function(v)
            command(ain, "sethkrtsoll", "&param=" .. (v == "Off" and 253 or v == "Fully open" and 254 or tag(h, v == "Comfort" and "komfort" or "absenk")), name)
          end})
          show(k .. "set", t and t < 253 and t / 2 or t == 253 and 8 or 28, {name = "Set temperature", unit = "°C", class = "temperature", type = "number", min = 8, max = 28, step = 0.5, device = about, on_set = function(v) command(ain, "sethkrtsoll", "&param=" .. math.floor(v * 2 + 0.5), name) end})
          show(k .. "window", tag(h, "windowopenactiv") == "1", {name = "Open window", type = "binary_sensor", class = "window", device = about})
          if tag(h, "errorcode") then show(k .. "problem", tag(h, "errorcode") ~= "0", {name = "Problem", type = "binary_sensor", class = "problem", device = about}) end
        end
      end
    end
  end
end}
