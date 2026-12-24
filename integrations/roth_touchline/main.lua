--@use xml
--@use words
local host = "http://" .. trim(kopplo.setting("address"))
local count, again
local PLANS = {["00"] = "Normal", ["10"] = "Night", ["20"] = "Holiday", ["01"] = "Program 1", ["02"] = "Program 2", ["03"] = "Program 3"}
local NAMES = {"Normal", "Night", "Holiday", "Program 1", "Program 2", "Program 3"}
-- All rooms are asked for in one question, some values at a time.
local function ask(list)
  local s = {}
  for i, n in ipairs(list) do s[i] = "<i><n>" .. n .. "</n></i>" end
  return {url = host .. "/cgi-bin/ILRReadValues.cgi", headers = {["Content-Type"] = "text/xml"}, body = "<body><version>1.0</version><client>IMaster6_02_00</client><client_ver>6.02.0006</client_ver><file_name>room</file_name><item_list_size>0</item_list_size><item_list>" .. table.concat(s) .. "</item_list></body>"}
end
local function write(key, value, name) order({url = host .. "/cgi-bin/writeVal.cgi?" .. key .. "=" .. value}, name, again, plain) end
again = poll{who = "The Touchline module", ask = plain, request = function()
  if not count then return ask{"totalNumberOfDevices"} end
  local list = {}
  for i = 0, count - 1 do for _, n in ipairs{"name", "SollTemp", "RaumTemp", "SollTempMinVal", "SollTempMaxVal", "OPMode", "WeekProg"} do list[#list + 1] = "G" .. i .. "." .. n end end
  return ask(list)
end, use = function(d)
  local v = {}
  for x in each(d.s, "i") do local n = tag(x, "n") if n then v[n] = tag(x, "v") end end
  if not count then
    count = tonumber(v.totalNumberOfDevices)
    if not count then return "not understood" end
    count = math.min(math.floor(count), 40)
    return kopplo.after(1, again)
  end
  if count > 0 and not v["G0.RaumTemp"] then count = nil return "not understood" end
  for i = 0, count - 1 do
    local p, k = "G" .. i .. ".", "r" .. i .. "_"
    local name = v[p .. "name"] or "Room " .. i + 1
    local about = {id = "r" .. i, name = name}
    local now, set = tonumber(v[p .. "RaumTemp"]), tonumber(v[p .. "SollTemp"])
    if now then show(k .. "temperature", now / 100, {name = "Temperature", unit = "°C", class = "temperature", device = about}) end
    if set then show(k .. "set", set / 100, {name = "Set temperature", unit = "°C", class = "temperature", type = "number", min = (tonumber(v[p .. "SollTempMinVal"]) or 500) / 100, max = (tonumber(v[p .. "SollTempMaxVal"]) or 3000) / 100, step = 0.5, device = about,
      on_set = function(t) write(p .. "SollTemp", math.floor(t * 100 + 0.5), name .. ", set temperature") end}) end
    show(k .. "mode", PLANS[(v[p .. "OPMode"] or "") .. (v[p .. "WeekProg"] or "")], {name = "Mode", type = "select", options = NAMES, device = about, on_set = function(to)
      for c, n in pairs(PLANS) do if n == to then
        order({url = host .. "/cgi-bin/writeVal.cgi?" .. p .. "OPMode=" .. c:sub(1, 1)}, name .. ", mode", nil, plain)
        write(p .. "WeekProg", c:sub(2), name .. ", mode")
      end end
    end})
  end
end}
