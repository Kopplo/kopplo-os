--@use once
local host = trim(kopplo.setting("address"))
local port, user, password = math.floor(option("port") or 3493), trim(option("user")), option("password") or ""
local VALUES = {
  ["battery.charge"] = {"battery", "Battery", "%", "battery"}, ["battery.runtime"] = {"left", "Time left", "min", "duration", 1 / 60}, ["battery.voltage"] = {"battery_voltage", "Battery voltage", "V", "voltage"},
  ["battery.temperature"] = {"battery_temperature", "Battery temperature", "°C", "temperature"}, ["ups.load"] = {"load", "Load", "%"}, ["ups.temperature"] = {"temperature", "Temperature", "°C", "temperature"},
  ["ups.realpower"] = {"power", "Power", "W", "power"}, ["ups.power"] = {"apparent", "Apparent power", "VA", "apparent_power"}, ["input.voltage"] = {"input_voltage", "Voltage in", "V", "voltage"},
  ["input.frequency"] = {"frequency", "Frequency", "Hz", "frequency"}, ["output.voltage"] = {"output_voltage", "Voltage out", "V", "voltage"}, ["output.current"] = {"output_current", "Current out", "A", "current"},
}
-- The same words as in Home Assistant.
local STATES = {OL = "Online", OB = "On battery", LB = "Low battery", HB = "High battery", RB = "Battery needs to be replaced", CHRG = "Battery charging", DISCHRG = "Battery discharging", BYPASS = "Bypass active", CAL = "Runtime calibration", OFF = "Offline", OVER = "Overloaded", TRIM = "Trimming voltage", BOOST = "Boosting voltage", FSD = "Forced shutdown", ALARM = "Alarm"}
local line, busy, rest = contact(), false, 0
local function login() return user ~= "" and "USERNAME " .. user .. "\nPASSWORD " .. password .. "\n" or "" end
local function wrong(b)
  local e = b:match("ERR ([%w-]+)")
  return e and (e == "ACCESS-DENIED" and "refused" or e:lower())
end
local function use(ups, name, text)
  local k, about = key_of(ups) .. "_", {id = key_of(ups), name = name ~= "" and name or ups, model = text:match(' ups%.model "(.-)"') or text:match(' device%.model "(.-)"')}
  for key, value in text:gmatch('VAR %S+ (%S+) "(.-)"\n') do
    local v, x = VALUES[key], tonumber(value)
    if v and x then show(k .. v[1], tonumber(string.format("%.1f", x * (v[5] or 1))), {name = v[2], unit = v[3], class = v[4], device = about}) end
    if key == "ups.status" then
      local words = {}
      for w in value:gmatch("%S+") do words[#words + 1] = STATES[w] or w end
      show(k .. "status", table.concat(words, ", "), {name = "Status", type = "sensor", device = about})
      show(k .. "mains", (" " .. value .. " "):find(" OL ", 1, true) ~= nil, {name = "Mains power", type = "binary_sensor", class = "power", device = about})
    end
  end
end
local function read(list)
  local x = table.remove(list, 1)
  if not x then busy = false return line.ok() end
  once({host = host, port = port, send = login() .. "LIST VAR " .. x[1] .. "\n", want = function(b) return b:find("END LIST VAR", 1, true) and b or wrong(b) and "" or nil end}, function(b, why)
    if not b or b == "" then busy = false return line.failed("The NUT server does not answer: %s", why or "refused") end
    use(x[1], x[2], b)
    read(list)
  end)
end
local function ask()
  if busy then return end
  if rest > 0 then rest = rest - 1 return end
  busy, rest = true, line.rest()
  once({host = host, port = port, send = login() .. "LIST UPS\n", want = function(b) return (b:find("END LIST UPS", 1, true) or wrong(b)) and b or nil end}, function(b, why)
    local list = {}
    for ups, name in (b or ""):gmatch('\nUPS (%S+) "(.-)"') do list[#list + 1] = {ups, name} end
    if #list == 0 then busy = false return line.failed("The NUT server does not answer: %s", why or wrong(b or "") or "no UPS") end
    read(list)
  end)
end
kopplo.after(1, ask)
kopplo.every(option("interval") or 30, ask)
