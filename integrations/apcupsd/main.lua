--@use once
local host, port = trim(kopplo.setting("address")), math.floor(option("port") or 3551)
local VALUES = {
  BCHARGE = {"battery", "Battery", "%", "battery"}, TIMELEFT = {"left", "Time left", "min", "duration"}, BATTV = {"battery_voltage", "Battery voltage", "V", "voltage"}, LOADPCT = {"load", "Load", "%"},
  LINEV = {"input_voltage", "Voltage in", "V", "voltage"}, OUTPUTV = {"output_voltage", "Voltage out", "V", "voltage"}, LINEFREQ = {"frequency", "Frequency", "Hz", "frequency"}, ITEMP = {"temperature", "Temperature", "°C", "temperature"},
  NOMPOWER = {"nominal_power", "Highest power", "W", "power"}, NUMXFERS = {"transfers", "Times on battery"}, TONBATT = {"on_battery", "Time on battery", "s", "duration"},
}
local line, busy, rest = contact(), false, 0
-- Every line comes with its length before it, two bytes; a length of nothing is the end.
local function want(b)
  local at, rows = 1, {}
  while at + 1 <= #b do
    local n = string.unpack(">I2", b, at)
    if n == 0 then return rows end
    if at + 1 + n > #b then return nil end
    rows[#rows + 1] = b:sub(at + 2, at + 1 + n)
    at = at + 2 + n
  end
end
local function ask()
  if busy then return end
  if rest > 0 then rest = rest - 1 return end
  busy, rest = true, line.rest()
  once({host = host, port = port, send = string.pack(">s2", "status"), want = want}, function(rows, why)
    busy = false
    local d = {}
    for _, r in ipairs(rows or {}) do local k, v = r:match("^(%S+)%s*:%s*(.-)%s*$") if k then d[k] = v end end
    if not d.STATUS then return line.failed("apcupsd does not answer: %s", why or "not understood") end
    line.ok()
    local about = {id = "ups", name = d.UPSNAME or "UPS", model = d.MODEL}
    show("status", d.STATUS, {name = "Status", type = "sensor", device = about})
    show("mains", d.STATUS:find("ONLINE") ~= nil, {name = "Mains power", type = "binary_sensor", class = "power", device = about})
    for k, v in pairs(VALUES) do
      local x = tonumber((d[k] or ""):match("^-?[%d.]+"))
      if x then show(v[1], x, {name = v[2], unit = v[3], class = v[4], device = about}) end
    end
    if d.LASTXFER then show("last_reason", d.LASTXFER, {name = "Last reason for battery", type = "sensor", device = about}) end
  end)
end
kopplo.after(1, ask)
kopplo.every(option("interval") or 30, ask)
