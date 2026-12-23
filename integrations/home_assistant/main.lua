--@use web
local host = trim(kopplo.setting("address")):gsub("^https?://", ""):gsub("/+$", "")
if not host:find(":%d+$") then host = host .. ":8123" end
local base, head = "http://" .. host .. "/api/", {Authorization = "Bearer " .. trim(kopplo.setting("token"))}
local ids = {}
for id in kopplo.setting("entities"):gmatch("[%w_]+%.[%w_]+") do if #ids < 30 then ids[#ids + 1] = id:lower() end end
local SWITCH = {switch = true, light = true, input_boolean = true, fan = true, automation = true}
local again
local function call(service, name, make) return function(v)
  order({url = base .. "services/" .. (type(service) == "function" and service(v) or service), headers = head, json = make(v)}, name, again)
end end
local function one(id, d)
  local kind, a, state = id:match("^(.-)%."), type(d.attributes) == "table" and d.attributes or {}, d.state
  local name, key = a.friendly_name or id, key_of((id:gsub("%.", "_")))
  local away = state == "unavailable" or state == "unknown"
  if SWITCH[kind] then
    show(key, not away and state == "on" or nil, {name = name, type = "switch", on_set = call(function(v) return kind .. (v and "/turn_on" or "/turn_off") end, name, function() return {entity_id = id} end)})
  elseif kind == "binary_sensor" then
    local on
    if not away then on = state == "on" end
    show(key, on, {name = name, class = a.device_class, type = "binary_sensor"})
  elseif kind == "climate" then
    local device = {id = key, name = name}
    show(key, tonumber(a.current_temperature), {name = "Temperature", unit = "°C", class = "temperature", device = device})
    show(key .. "_wanted", tonumber(a.temperature), {name = "Wanted temperature", unit = "°C", class = "temperature", type = "number", min = tonumber(a.min_temp) or 5, max = tonumber(a.max_temp) or 35, step = tonumber(a.target_temp_step) or 0.5, device = device,
      on_set = call("climate/set_temperature", name, function(v) return {entity_id = id, temperature = v} end)})
  elseif (kind == "number" or kind == "input_number") and tonumber(a.min) and tonumber(a.max) then
    show(key, tonumber(state), {name = name, unit = a.unit_of_measurement, class = a.device_class, type = "number", min = a.min, max = a.max, step = tonumber(a.step), on_set = call(kind .. "/set_value", name, function(v) return {entity_id = id, value = v} end)})
  elseif (kind == "select" or kind == "input_select") and type(a.options) == "table" and #a.options > 0 then
    show(key, not away and state or nil, {name = name, type = "select", options = a.options, on_set = call(kind .. "/select_option", name, function(v) return {entity_id = id, option = v} end)})
  elseif a.unit_of_measurement then show(key, tonumber(state), {name = name, unit = a.unit_of_measurement, class = a.device_class})
  else show(key, not away and tostring(state) or nil, {name = name}) end
end
if #ids == 0 then kopplo.status("Type at least one entity ID, such as sensor.outdoor_temperature")
else
  local n = 0
  -- One after another, so that nothing big has to be read.
  again = poll{who = "Home Assistant", every = math.max(1, (option("interval") or 20) / #ids), denied = "The login is wrong", request = function()
    n = n % #ids + 1
    return {url = base .. "states/" .. ids[n], headers = head}
  end, use = function(d)
    if type(d.state) ~= "string" then return "not understood" end
    one(ids[n], d)
  end}
end
