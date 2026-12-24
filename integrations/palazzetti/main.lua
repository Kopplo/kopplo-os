--@use web
local base, again, info = "http://" .. trim(kopplo.setting("address")) .. "/cgi-bin/sendmsg.lua?cmd=", nil, nil
local STATUS = {[0] = "Off", [1] = "Off, on a timer", [2] = "Testing the fire", [3] = "Heating up", [4] = "Feeding pellets", [5] = "Lighting", [6] = "Burning", [7] = "Burning, less", [9] = "Waiting, warm enough", [10] = "Putting out", [11] = "Cleaning the fire", [12] = "Cooling", [50] = "Cleaning", [51] = "Economy", [241] = "Chimney alarm", [243] = "Grate fault", [244] = "Pellet or water fault", [245] = "Probe T05 fault", [247] = "Hatch or door open", [248] = "Pressure fault", [249] = "Main probe fault", [250] = "Flue probe fault", [252] = "Flue gas too hot", [253] = "Out of pellets",
  [501] = "Off", [502] = "Feeding", [503] = "Lighting", [504] = "Burning", [505] = "Out of firewood", [506] = "Cooling", [507] = "Cleaning the fire", [1239] = "Door open", [1240] = "Too hot", [1241] = "Needs cleaning", [1243] = "Fuel fault"}
local function send(cmd, name) order({url = base .. cmd:gsub(" ", "%%20")}, name, again) end
again = poll{who = "The stove", request = function() return {url = base .. (info and "GET%20ALLS" or "GET%20STDT"), timeout = 20} end, use = function(d)
  local x = type(d.DATA) == "table" and d.DATA or {}
  if d.SUCCESS == false then return "the box does not reach the stove" end
  if not info then
    if not x.STOVETYPE then return "not understood" end
    info = x
    kopplo.after(2, again)
    return
  end
  if not x.STATUS then return "not understood" end
  local status = tonumber(x.LSTATUS) or x.STATUS
  local alarm = status >= 1000 or status >= 241 and status < 500 or status == 505
  show("status", STATUS[status] or STATUS[status - 1000] or "Unknown", {name = "Status"})
  show("problem", alarm, {name = "Problem", type = "binary_sensor", class = "problem"})
  if info.STOVETYPE ~= 7 and info.STOVETYPE ~= 8 then
    show("on", x.STATUS > 1, {name = "On", type = "switch", on_set = function(v)
      if v and not option("allow_start") then return kopplo.log("Lighting the stove is not allowed in the settings of this integration") end
      send(v and "CMD ON" or "CMD OFF", "On")
    end})
    if x.PWR then show("power", x.PWR, {name = "Power level", type = "number", min = 1, max = 5, step = 1, on_set = function(v) send("SET POWR " .. math.floor(v), "Power level") end}) end
  end
  if x.SETP and x.SETP ~= 0 then show("target", x.SETP, {name = "Wanted temperature", unit = "°C", class = "temperature", type = "number", min = info.SPLMIN or 10, max = info.SPLMAX or 30, step = 1, on_set = function(v) send("SET SETP " .. math.floor(v), "Wanted temperature") end}) end
  local water = info.STOVETYPE == 2 or info.STOVETYPE == 4 or info.STOVETYPE == 6
  local probe = (water and info.UICONFIG == 1 and 1 or water and info.UICONFIG == 10 and 4 or tonumber(info.MAINTPROBE) or 0) + 1
  show("temperature", x["T" .. probe], {name = "Temperature", unit = "°C", class = "temperature"})
  if x.F2L and (tonumber(info.FAN2TYPE) or 0) > 1 then show("fan", x.F2L, {name = "Fan", type = "number", min = 0, max = 5, step = 1, on_set = function(v) send("SET RFAN " .. math.floor(v), "Fan") end}) end
  if x.PQT and x.PQT < 65535 then show("pellets", x.PQT, {name = "Pellets used", unit = "kg", class = "weight"}) end
  if x.PLEVEL and (info.PSENSTYPE or 0) > 0 then show("level", x.PLEVEL, {name = "Pellets left"}) end
end}
