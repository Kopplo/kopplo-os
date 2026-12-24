--@use web
--@use words
local base, headers = "https://home-api.smartdevice.liebherr.com/v1/devices", {["api-key"] = trim(kopplo.setting("key"))}
local NAME = {superfrost = "SuperFrost", supercool = "SuperCool", partymode = "Party mode", nightmode = "Night mode", bottletimer = "Bottle timer"}
local MODES = {IceMakerControl = {"iceMakerMode", "Ice maker", {"OFF", "ON", "MAX_ICE"}}, HydroBreezeControl = {"hydroBreezeMode", "HydroBreeze", {"OFF", "LOW", "MEDIUM", "HIGH"}}, BioFreshPlusControl = {"bioFreshPlusMode", "BioFresh Plus", {}}}
local known = {}
local function device(x, n)
  local id = tostring(x.deviceId)
  local k = key_of("l" .. id:gsub("[^%w]", ""):sub(-8)) .. "_"
  local about = {id = k:sub(1, -2), name = x.nickname or "Liebherr", model = x.deviceName}
  local again
  local function send(control, body, name) order({url = base .. "/" .. id .. "/controls/" .. control, json = body, headers = headers}, name, again) end
  again = poll{who = "Liebherr", denied = "Liebherr refuses the key", first = 2 + n * 3, url = base .. "/" .. id .. "/controls", headers = headers, use = function(d)
    for _, c in ipairs(d) do
      if type(c) == "table" and c.name then
        local zone = tonumber(c.zoneId)
        local place = type(c.zonePosition) == "string" and c.zonePosition or zone and zone > 0 and "zone " .. math.floor(zone) + 1 or nil
        local key, tail = k .. (zone and "z" .. math.floor(zone) .. "_" or ""), place and ", " .. said(place):lower() or ""
        local mode = MODES[c.type]
        if c.type == "TemperatureControl" then
          local f = c.unit == "°F"
          local function deg(v) return tonumber(v) and (f and (v - 32) / 1.8 or v) or nil end
          show(key .. "temperature", deg(c.value), {name = "Temperature" .. tail, unit = "°C", class = "temperature", device = about})
          show(key .. "target", deg(c.target), {name = "Set temperature" .. tail, unit = "°C", class = "temperature", type = "number", min = deg(c.min) or -30, max = deg(c.max) or 20, step = 1, device = about,
            on_set = function(v) send("temperature", {zoneId = zone, target = f and (v * 1.8 + 32.5) // 1 or v // 1, unit = c.unit}, "Set temperature") end})
        elseif c.type == "ToggleControl" then
          local name = NAME[c.name] or said(c.name)
          show(key .. key_of(c.name), c.value, {name = name .. tail, type = "switch", device = about, on_set = function(on) send(c.name, {zoneId = zone, value = on}, name) end})
        elseif mode then
          local options, back = choice(type(c.supportedModes) == "table" and #c.supportedModes > 0 and c.supportedModes or c.hasMaxIce == false and {"OFF", "ON"} or mode[3])
          show(key .. key_of(c.name), c.currentMode and said(c.currentMode), {name = mode[2] .. tail, type = #options > 0 and "select" or "sensor", options = #options > 0 and options or nil, device = about, on_set = #options > 0 and function(v) send(c.name, {zoneId = zone, [mode[1]] = back[v]}, mode[2]) end or nil})
        elseif c.type == "PresentationLightControl" then
          show(key .. "light", tonumber(c.value), {name = "Presentation light", type = "number", min = 0, max = tonumber(c.max) or 5, step = 1, device = about, on_set = function(v) send(c.name, {target = v // 1}, "Presentation light") end})
        end
      end
    end
  end}
end
poll{who = "Liebherr", denied = "Liebherr refuses the key", url = base, headers = headers, every = 3600, keys = {}, use = function(d)
  local n = 0
  for _, x in ipairs(d) do if type(x) == "table" and x.deviceId and not known[x.deviceId] then known[x.deviceId], n = true, n + 1 device(x, n) end end
end}
