--@use xml
local host = "http://" .. trim(kopplo.setting("address"))
local id, again
local MODES = {["0"] = "Automatic", ["1"] = "Day", ["2"] = "Night"}
local function write(inner, name)
  order({url = host .. "/data/changes.xml", method = "POST", headers = {["Content-Type"] = "application/xml"}, body = '<?xml version="1.0" encoding="UTF-8"?>\n<Devices><Device><ID>' .. escape(id) .. "</ID>" .. inner .. "</Device></Devices>"}, name, again, plain)
end
again = poll{who = "The Alpha 2 base", ask = plain, url = host .. "/data/static.xml", use = function(d)
  local s = d.s
  id = tag(s, "ID")
  if not id then return "not understood" end
  local cooling, open, names = tag(s, "COOLING") == "1", {}, {}
  show("cooling", cooling, {name = "Cooling", type = "switch", on_set = function(v) write("<COOLING>" .. (v and 1 or 0) .. "</COOLING>", "Cooling") end})
  for x in each(s, "HEATCTRL") do
    local nr, part = tag(x, "HEATAREA_NR"), tonumber(tag(x, "ACTOR_PERCENT"))
    -- A room can have several valves: the one that is most open counts.
    if tag(x, "INUSE") == "1" and part then open[nr] = math.max(open[nr] or 0, part) end
  end
  for x, a in each(s, "HEATAREA") do
    local nr = attr(a, "nr")
    local k, name = "r" .. nr .. "_", tag(x, "HEATAREA_NAME") or "Room " .. nr
    if name == "" then name = "Room " .. nr end
    local about, mode = {id = "r" .. nr, name = name}, tag(x, "HEATAREA_MODE")
    names[nr] = about
    local function area(inner, what) write('<HEATAREA nr="' .. nr .. '">' .. inner .. "</HEATAREA>", name .. ", " .. what) end
    show(k .. "temperature", tonumber(tag(x, "T_ACTUAL")), {name = "Temperature", unit = "°C", class = "temperature", device = about})
    if open[nr] then show(k .. "valve", open[nr], {name = "Valve open", unit = "%", device = about}) end
    local set = tonumber(tag(x, "T_TARGET"))
    if set then show(k .. "set", set, {name = "Set temperature", unit = "°C", class = "temperature", type = "number", min = tonumber(tag(x, "T_TARGET_MIN")) or 5, max = tonumber(tag(x, "T_TARGET_MAX")) or 30, step = 0.2, device = about, on_set = function(v)
      -- In day or night mode the temperature of that part is changed too, or it would jump back.
      local t, part = string.format("%.1f", v), mode == "1" and "DAY" or mode == "2" and "NIGHT"
      local more = part and "T_" .. (cooling and "COOL_" or "HEAT_") .. part
      area("<T_TARGET>" .. t .. "</T_TARGET>" .. (more and "<" .. more .. ">" .. t .. "</" .. more .. ">" or ""), "set temperature")
    end}) end
    show(k .. "mode", MODES[mode], {name = "Mode", type = "select", options = {"Automatic", "Day", "Night"}, device = about, on_set = function(v)
      for c, n in pairs(MODES) do if n == v then area("<HEATAREA_MODE>" .. c .. "</HEATAREA_MODE>", "mode") end end
    end})
  end
  for x in each(s, "IODEVICE") do
    local nr, battery = tag(x, "HEATAREA_NR"), tonumber(tag(x, "BATTERY"))
    if names[nr] and battery then show("r" .. nr .. "_battery_low", battery < 2, {name = "Battery low", type = "binary_sensor", class = "battery", device = names[nr]}) end
  end
end}
