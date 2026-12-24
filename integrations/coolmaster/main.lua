--@use once
local host, port = trim(kopplo.setting("address")), math.floor(kopplo.setting("port"))
local line, busy, rest, again = contact(), false, 0, nil
local MODES, FANS = {"Auto", "Cool", "Dry", "Fan", "Heat"}, {"Low", "Med", "High", "Top", "Auto"}
-- It says ">" when it is ready; the answer to a question ends with a new ">".
local function ask(text, done)
  local asked = false
  once({host = host, port = port, timeout = 8, want = function(b)
    if not asked then if b:sub(-1) == ">" then asked = true return nil, text .. "\n" end return nil end
    return b:match("^(.*)\n>$")
  end}, done)
end
local function send(text, name) ask(text, function(s, why)
  if not s or not s:find("OK") then kopplo.log("The device did not accept the change", name, why or trim(s)) end
  kopplo.after(1, again)
end) end
function again()
  if busy then return end
  busy = true
  ask("ls2", function(s, why)
    busy = false
    local n = 0
    for row in (s or ""):gmatch("[^\r\n]+") do
      local f = {}
      for x in row:gmatch("%S+") do f[#f + 1] = x end
      if #f >= 8 and f[1]:find("^L?%d*%.?%d+$") then
        n = n + 1
        local id, uid = f[1]:lower():gsub("%W", "_"), f[1]
        local dev, unit = {id = id, name = "Unit " .. uid}, f[3]:sub(-1) == "F" and "°F" or "°C"
        local function name(list, x) x = x:lower() for _, v in ipairs(list) do if v:lower() == x then return v end end return x end
        show(id .. "_on", f[2] == "ON", {name = "On", type = "switch", device = dev, on_set = function(v) send((v and "on " or "off ") .. uid, "On") end})
        show(id .. "_target", tonumber(f[3]:match("[%d.]+")), {name = "Wanted temperature", unit = unit, class = "temperature", type = "number", min = unit == "°F" and 50 or 10, max = unit == "°F" and 86 or 30, step = 0.5, device = dev, on_set = function(v) send(string.format("temp %s %.1f", uid, v), "Wanted temperature") end})
        show(id .. "_temperature", tonumber((f[4]:gsub(",", "."):match("%-?[%d.]+"))), {name = "Temperature", unit = unit, class = "temperature", device = dev})
        show(id .. "_fan", name(FANS, f[5]), {name = "Fan", type = "select", options = FANS, device = dev, on_set = function(v) send("fspeed " .. uid .. " " .. v:sub(1, 1):lower(), "Fan") end})
        show(id .. "_mode", name(MODES, f[6]), {name = "Mode", type = "select", options = MODES, device = dev, on_set = function(v) send(v:lower() .. " " .. uid, "Mode") end})
        show(id .. "_fault", f[7] ~= "OK" and f[7] or "None", {name = "Fault", device = dev})
        show(id .. "_filter", f[8] == "#" or f[8] == "1", {name = "Clean the filter", type = "binary_sensor", class = "problem", device = dev})
      end
    end
    if n == 0 then return line.failed("The CoolMaster does not answer: %s", why or "not understood") end
    line.ok()
  end)
end
kopplo.after(1, again)
kopplo.every(kopplo.setting("interval"), function() if rest > 0 then rest = rest - 1 else rest = line.rest() again() end end)
