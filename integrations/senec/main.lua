--@use web
local host = "https://" .. trim(kopplo.setting("address"))
-- The numbers come as text: fl_ and the bits of a number, u8_ and so on for whole ones.
local function value(s)
  local kind, hex = tostring(s):match("^(%a%w)_(%x+)$")
  if not kind then return nil end
  if kind == "fl" and #hex == 8 then return tonumber(string.format("%.2f", (string.unpack(">f", (hex:gsub("%x%x", function(h) return string.char(tonumber(h, 16)) end))))) ) end
  local n = tonumber(hex, 16)
  if kind:sub(1, 1) == "i" then local bits = #hex * 4 if n >= 1 << (bits - 1) then n = n - (1 << bits) end end
  return n
end
local ASK = {ENERGY = {STAT_STATE = "", GUI_GRID_POW = "", GUI_HOUSE_POW = "", GUI_INVERTER_POWER = "", GUI_BAT_DATA_POWER = "", GUI_BAT_DATA_FUEL_CHARGE = "", GUI_BAT_DATA_VOLTAGE = "", GUI_BAT_DATA_CURRENT = ""}, TEMPMEASURE = {BATTERY_TEMP = "", CASE_TEMP = ""}}
local STATE = {[13] = "Full", [14] = "Charging", [15] = "Empty", [16] = "Discharging", [17] = "Solar power and discharging", [18] = "Solar power and discharging"}
poll{who = "The SENEC", request = function() return {url = host .. "/lala.cgi", json = ASK, own_certificate = true} end, use = function(d)
  local e = d.ENERGY
  if type(e) ~= "table" or not value(e.GUI_HOUSE_POW) then return "not understood" end
  show("battery", value(e.GUI_BAT_DATA_FUEL_CHARGE), {name = "Battery", unit = "%", class = "battery"})
  show("battery_power", -(value(e.GUI_BAT_DATA_POWER) or 0), {name = "Battery power, plus is discharging", unit = "W", class = "power"})
  show("home", value(e.GUI_HOUSE_POW), {name = "Power used at home", unit = "W", class = "power"})
  show("solar", math.abs(value(e.GUI_INVERTER_POWER) or 0), {name = "Solar power", unit = "W", class = "power"})
  show("grid", value(e.GUI_GRID_POW), {name = "Grid, plus is buying", unit = "W", class = "power"})
  show("voltage", value(e.GUI_BAT_DATA_VOLTAGE), {name = "Voltage of the battery", unit = "V", class = "voltage"})
  show("status", STATE[value(e.STAT_STATE)] or "State " .. tostring(value(e.STAT_STATE)), {name = "State", type = "sensor"})
  local t = type(d.TEMPMEASURE) == "table" and d.TEMPMEASURE or {}
  if value(t.BATTERY_TEMP) then show("temperature", value(t.BATTERY_TEMP), {name = "Temperature of the battery", unit = "°C", class = "temperature"}) end
end}
