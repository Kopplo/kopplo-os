--@use once
local host, line, busy, rest, again = trim(kopplo.setting("address")), contact(), false, 0, nil
local MODES = {[0] = "Off", "Low", "Medium", "High", "Highest", "Boost", "Night", "Free cooling"}
-- The unit answers one question for each connection and then closes it.
local function ask(text, done, left)
  once({host = host, port = 5001, send = text, want = function(b, over) return over and trim(b) or nil end, timeout = 8}, function(s, why)
    if (not s or s == "") and (left or 2) > 0 then return kopplo.after(1, function() ask(text, done, (left or 2) - 1) end) end
    done(s, why)
  end)
end
local function send(text, name) ask(text, function(s, why)
  if s ~= "OK" then kopplo.log("The device did not accept the change", name, why or tostring(s)) end
  kopplo.after(1, again)
end) end
local function numbers(s, head)
  if not s or s:sub(1, 5) ~= head .. "," then return nil end
  local t = {}
  for n in s:gmatch("%-?%d+") do t[#t + 1] = tonumber(n) end
  return t
end
local function degrees(n) return n and (n >= 32768 and n - 65536 or n) / 10 end
function again()
  if busy then return end
  busy = true
  ask("VMGI?", function(a, why)
    local v = numbers(a, "VMGI")
    if not v or #v < 3 then busy = false return line.failed("The unit does not answer: %s", why or "not understood") end
    ask("VMGH?", function(b, why2)
      busy = false
      local s = numbers(b, "VMGO")
      if not s or #s < 2 then return line.failed("The unit does not answer: %s", why2 or "not understood") end
      line.ok()
      show("mode", MODES[s[1]], {name = "Fan", type = "select", options = {"Off", "Low", "Medium", "High", "Highest", "Boost", "Night", "Free cooling"}, on_set = function(m) for n, x in pairs(MODES) do if x == m then send("VMWH000000" .. n, "Fan") end end end})
      show("inside", degrees(v[1]), {name = "Inside", unit = "°C", class = "temperature"})
      show("outside", degrees(v[2]), {name = "Outside", unit = "°C", class = "temperature"})
      show("humidity", v[3] / 10, {name = "Humidity", unit = "%", class = "humidity"})
      if v[4] and v[4] > 0 and v[4] < 16000 then show("co2", v[4], {name = "Carbon dioxide", unit = "ppm", class = "carbon_dioxide"}) end
      show("filter", s[5], {name = "Filter used", unit = "h", class = "duration"})
      show("lamps", s[2] == 10, {name = "Lamps on the panel", type = "switch", on_set = function(on) send(on and "VMWH0100010" or "VMWH0100000", "Lamps on the panel") end})
      if s[7] then show("light", s[7] // 100, {name = "Light", unit = "%", type = "number", min = 0, max = 100, step = 25, on_set = function(x) send(string.format("VMWH06%03d000", math.floor(x)), "Light") end}) end
      show("filter_new", true, {name = "The filter is changed", type = "button", on_set = function() send("VMWH0417744", "The filter is changed") end})
    end)
  end)
end
kopplo.after(1, again)
kopplo.every(kopplo.setting("interval"), function() if rest > 0 then rest = rest - 1 else rest = line.rest() again() end end)
