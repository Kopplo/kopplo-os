--@use oauth
--@use words
local base = "https://api.developer.electrolux.one/api/v1/"
local cloud = oauth{who = "Electrolux", url = base .. "token/refresh", json = true, refresh = kopplo.setting("refresh"), headers = {["x-api-key"] = trim(kopplo.setting("key"))}, send = {["x-api-key"] = trim(kopplo.setting("key"))}}
-- What is shown of all that an appliance tells: {field, name, unit, class, factor}. Fields it lacks are left out.
local FIELDS = {
  {"applianceState", "State"}, {"cyclePhase", "Phase"}, {"doorState", "Door"}, {"remoteControl", "Remote control"}, {"timeToEnd", "Time left", "min", "duration", 1 / 60}, {"applianceTotalWorkingTime", "Worked in total", "h", "duration", 1 / 3600}, {"totalCycleCounter", "Number of programs"},
  {"mode", "Mode"}, {"Workmode", "Mode"}, {"fanSpeedSetting", "Fan"}, {"Fanspeed", "Fan speed"}, {"targetTemperatureC", "Set temperature", "°C", "temperature"}, {"ambientTemperatureC", "Temperature", "°C", "temperature"}, {"displayTemperatureC", "Temperature inside", "°C", "temperature"}, {"displayFoodProbeTemperatureC", "Food probe", "°C", "temperature"},
  {"fanMode", "Fan"}, {"targetTemperature", "Set temperature", "°C", "temperature"}, {"temperature", "Temperature", "°C", "temperature"},
  {"targetHumidity", "Set humidity", "%", "humidity"}, {"sensorHumidity", "Humidity", "%", "humidity"}, {"Humidity", "Humidity", "%", "humidity"}, {"Temp", "Temperature", "°C", "temperature"}, {"PM1", "PM1", "µg/m³", "pm1"}, {"PM2_5", "PM2.5", "µg/m³", "pm25"}, {"PM2_5_approximate", "PM2.5", "µg/m³", "pm25"}, {"PM10", "PM10", "µg/m³", "pm10"}, {"CO2", "Carbon dioxide", "ppm", "carbon_dioxide"}, {"ECO2", "Carbon dioxide, estimated", "ppm", "carbon_dioxide"}, {"TVOC", "Volatile gases", "ppb", "volatile_organic_compounds_parts"}, {"FilterLife_1", "Filter left", "%"}, {"FilterLife_2", "Second filter left", "%"},
  {"filterState", "Filter"}, {"waterFilterState", "Water filter"}, {"airFilterState", "Air filter"}, {"waterTankFull", "Water tank full"}, {"sleepMode", "Sleep mode"}, {"cleanAirMode", "Clean air"}, {"verticalSwing", "Swing"}, {"UILight", "Lights on it"}, {"Ionizer", "Ioniser"}, {"SafetyLock", "Child lock"}, {"uiLockMode", "Child lock"},
  {"fastMode", "Fast cooling"}, {"vacationHolidayMode", "Holiday mode"}, {"energySavingMode", "Energy saving"}, {"iceMaker", "Ice maker"}, {"rinseAidLevel", "Rinse aid level"}, {"waterHardness", "Water hardness"}, {"endOfCycleSound", "Sound when done"}, {"batteryStatus", "Battery", "%", "battery"}, {"state", "State"}, {"vacuumMode", "Vacuum mode"},
}
local HOT = {OV = true, SO = true, HB = true, CO = true, HD = false}     -- ovens and hobs are only read
local known = {}
local function device(x, n)
  local id, abilities, again, model = tostring(x.applianceId), nil, nil, nil
  local k = key_of("e" .. id:gsub("[^%w]", ""):sub(-6)) .. "_"
  local dam = id:sub(1, 2) == "1:"
  local function about() return {id = k:sub(1, -2), name = x.applianceName or "Electrolux", model = model} end
  local function send(part, field, v, name)
    local body = {[field] = v}
    if part then body = {[part] = body} end
    if dam then body = {commands = {body}} end
    order({url = base .. "appliances/" .. id .. "/command", method = "PUT", json = body}, name, again, cloud)
  end
  local function values(state, can, part)
    for _, f in ipairs(FIELDS) do
      local v, a = state[f[1]], type(can[f[1]]) == "table" and can[f[1]] or {}
      if v ~= nil and type(v) ~= "table" then
        local name = f[2] .. (part and part ~= "airConditioner" and ", " .. said(part):lower() or "")
        local more = {name = name, unit = f[3], class = f[4], device = about()}
        local may = a.access == "readwrite" and not a.disabled and not HOT[x.applianceType]
        if v == "ON" or v == "OFF" then
          if may and a.values and a.values.ON then more.type, more.on_set = "switch", function(on) send(part, f[1], on and "ON" or "OFF", name) end elseif f[1] == "applianceState" or f[1] == "mode" then v = said(v) else more.type = "binary_sensor" end
          if type(v) == "string" and v:upper() == v then v = v == "ON" end
        elseif type(v) == "boolean" then
          more.type = may and "switch" or "binary_sensor"
          if may then more.on_set = function(on) send(part, f[1], on, name) end end
        end
        if type(v) == "number" then
          if v < 0 and f[4] == "duration" then v = nil elseif f[5] then v = v * f[5] // 1 end
          local low, high, step = a.min, a.max, a.step
          if type(a.range) == "table" then low, high, step = a.range[1], a.range[2], a.range[3] end
          if may and tonumber(low) and tonumber(high) then more.type, more.min, more.max, more.step, more.on_set = "number", low, high, tonumber(step) or 1, function(t) send(part, f[1], t == t // 1 and t // 1 or t, name) end end
        elseif type(v) == "string" then
          local list = {}
          for value in pairs(may and type(a.values) == "table" and a.values or {}) do list[#list + 1] = value end
          table.sort(list)
          if #list > 1 then
            local options, back = choice(list)
            more.type, more.options, more.on_set = "select", options, function(t) send(part, f[1], back[t], name) end
          end
          more.unit, more.class = nil, nil
          v = said(v)
        end
        show(k .. (part and (part == "airConditioner" and "ac" or key_of(part)) .. "_" or "") .. key_of(f[2]), v, more)
      end
    end
  end
  again = poll{who = "Electrolux", denied = "Electrolux refuses the login", first = 2 + n * 3, ask = cloud, max_body = 131072, request = function() return {url = base .. "appliances/" .. id .. (abilities and "/state" or "/info"), max_body = 131072} end, use = function(d)
    if not abilities then
      if type(d.capabilities) ~= "table" then return "not understood" end
      model = pick(d, "applianceInfo.model")
      -- Only what is shown is kept: the whole list is long.
      abilities = {}
      local function keep(from)
        local to = {}
        for _, f in ipairs(FIELDS) do to[f[1]] = from[f[1]] end
        return to
      end
      abilities[""] = keep(d.capabilities)
      for part, c in pairs(d.capabilities) do 
        -- In the newer appliances the parts are one step further in.
        if type(c) == "table" and type(c.properties) == "table" then c = c.properties end
        if type(c) == "table" and type(c.applianceState) == "table" and c.applianceState.access then abilities[part] = keep(c) end end
      kopplo.after(1, again)
      return
    end
    local s = pick(d, "properties.reported")
    if type(s) ~= "table" then return "not understood" end
    show(k .. "contact", tostring(d.connectionState):lower() == "connected", {name = "In contact", type = "binary_sensor", class = "connectivity", device = about()})
    values(s, abilities[""])
    for part, v in pairs(s) do if type(v) == "table" and v.applianceState and abilities[part] then values(v, abilities[part], part) end end
    if type(s.alerts) == "table" then
      local list = {}
      for _, a in ipairs(s.alerts) do list[#list + 1] = said(a.code or a) end
      show(k .. "alerts", #list > 0 and table.concat(list, ", ") or "None", {name = "Alerts", type = "sensor", device = about()})
    end
    local part = dam and type(s.airConditioner) == "table" and "airConditioner" or nil
    local works = part and s[part].applianceState or s.applianceState
    if pick(d, "properties.reported.executeCommand") == nil and (x.applianceType == "AC" or x.applianceType == "CA" or x.applianceType == "DH" or x.applianceType == "DAM_AC" or part) and works then
      show(k .. "on", tostring(works):upper() ~= "OFF", {name = "On", type = "switch", device = about(), on_set = function(on) send(part, "executeCommand", dam and (on and "on" or "off") or on and "ON" or "OFF", "On") end})
    end
  end}
end
poll{who = "Electrolux", denied = "Electrolux refuses the login", ask = cloud, url = base .. "appliances", every = 3600, keys = {}, use = function(d)
  local n = 0
  for _, x in ipairs(d) do if type(x) == "table" and x.applianceId and not known[x.applianceId] then known[x.applianceId], n = true, n + 1 device(x, n) end end
end}
