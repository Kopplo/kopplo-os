--@use once
local host, password = trim(kopplo.setting("address")), kopplo.setting("password") or ""
local line, busy, names, again = contact(), false, nil, nil
local KINDS = {["1"] = "RGB", ["2"] = "Video", ["3"] = "Digital", ["4"] = "Storage", ["5"] = "Network", ["6"] = "Internal"}
local function input(code) return (KINDS[code:sub(1, 1)] or "Input") .. " " .. code:sub(2) end
-- One short visit: the projector greets, and then takes commands one after another.
local function visit(commands, done)
  local got, i, before = {}, 0, ""
  once({host = host, port = 4352, timeout = 8, want = function(s)
    local row = s:match("^([^\r]*)\r")
    if not row then return nil end
    if i == 0 then
      local how, salt = row:match("^PJLINK (%d) ?(%w*)")
      if not how then return {wrong = "not understood"} end
      if how == "1" then before = kopplo.hash("md5", salt .. password, nil, "hex") end
    elseif row:find("PJLINK ERRA") then return {wrong = "refused"}
    else got[i] = row:match("=(.*)$") end
    i = i + 1
    if not commands[i] then return got end
    return nil, (i == 1 and before or "") .. commands[i] .. "\r"
  end}, done)
end
local function change(command, name)
  visit({command}, function(d, why)
    if not d or d[1] ~= "OK" then kopplo.log("The device did not accept the change", name, d and (d.wrong or d[1]) or why) end
    kopplo.after(1, again)
  end)
end
function again()
  if busy then return end
  busy = true
  visit({"%1POWR ?", "%1INPT ?", "%1LAMP ?", "%1ERST ?", "%1AVMT ?", "%1INST ?", "%1NAME ?"}, function(d, why)
    busy = false
    if not d or d.wrong == "not understood" then return line.failed("The projector does not answer: %s", why or d.wrong) end
    if d.wrong then return line.failed("The projector refuses the password") end
    line.ok()
    local on = d[1] == "1" or d[1] == "3"
    show("on", on, {name = "On", type = "switch", on_set = function(v) change("%1POWR " .. (v and 1 or 0), "On") end})
    show("state", ({["0"] = "Off", ["1"] = "On", ["2"] = "Cooling down", ["3"] = "Warming up"})[d[1]], {name = "State"})
    names = names or {}
    for c in (d[6] or ""):gmatch("%d%w") do names[input(c)] = c end
    local list = {}
    for n in pairs(names) do list[#list + 1] = n end
    table.sort(list)
    if #list > 0 then show("input", d[2] and d[2]:match("^%d%w$") and input(d[2]) or nil, {name = "Input", type = "select", options = list, on_set = function(v) change("%1INPT " .. names[v], "Input") end}) end
    show("lamp", tonumber((d[3] or ""):match("^(%d+)")), {name = "Lamp, hours", unit = "h", class = "duration"})
    if (d[4] or ""):find("^%d%d%d%d%d%d$") then
      show("fault", d[4]:find("2") ~= nil, {name = "Fault", type = "binary_sensor", class = "problem"})
      show("filter", d[4]:sub(5, 5) ~= "0", {name = "Clean the filter", type = "binary_sensor", class = "problem"})
      show("hot", d[4]:sub(3, 3) ~= "0", {name = "Too hot", type = "binary_sensor", class = "heat"})
    end
    if (d[5] or ""):find("^%d%d$") then show("blank", d[5]:sub(2) == "1" and d[5]:sub(1, 1) ~= "2", {name = "Picture off", type = "switch", on_set = function(v) change("%1AVMT " .. (v and "11" or "10"), "Picture off") end}) end
  end)
end
kopplo.after(1, again)
kopplo.every(option("interval") or 60, again)
