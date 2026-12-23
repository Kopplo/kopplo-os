--@use web
local base, head = "https://app.ngenic.se/api/v3/", {Authorization = "Bearer " .. trim(kopplo.setting("token"))}
local tune, rooms, nodes, control = nil, {}, {}, nil
local again
local function measure(path, use) return function(done)
  request({url = base .. "tunes/" .. tune .. path, headers = head}, function(d) if d then use(d) end done() end)
end end
local function in_turn(list, i)
  i = i or 1
  if list[i] then list[i](function() in_turn(list, i + 1) end) end
end
again = poll{who = "Ngenic", refused = function() tune = nil end, denied = "The login is wrong", request = function()
  return {url = base .. (tune and "tunes/" .. tune .. "/rooms/" or "tunes"), headers = head}
end, use = function(d)
  if not tune then
    tune = pick(d, "1.tuneUuid") or pick(d, "1.uuid")
    if not tune then return "not understood" end
    kopplo.after(1, again)
    return
  end
  local ask = {}
  for _, r in ipairs(d) do if type(r) == "table" and r.uuid and r.name then
    local id = key_of("r" .. r.uuid:sub(1, 13))
    local device = {id = id, name = r.name}
    show(id .. "_wanted", tonumber(r.targetTemperature), {name = "Wanted temperature", unit = "°C", class = "temperature", type = "number", min = 10, max = 28, step = 0.5, device = device, on_set = function(v)
      local body = {}
      for k, x in pairs(r) do body[k] = x end
      body.targetTemperature = v
      order({url = base .. "tunes/" .. tune .. "/rooms/" .. r.uuid, method = "PUT", headers = head, json = body}, "Wanted temperature", again)
    end})
    if r.nodeUuid then
      for _, m in ipairs{{"temperature_C", "", "Temperature", "°C", "temperature"}, {"humidity_relative_percent", "_humidity", "Humidity", "%", "humidity"}} do
        ask[#ask + 1] = measure("/measurements/" .. r.nodeUuid .. "/latest?type=" .. m[1], function(x)
          if x.hasValue ~= false then show(id .. m[2], tonumber(x.value), {name = m[3], unit = m[4], class = m[5], device = device}) end
        end)
      end
    end
  end end
  -- The part at the heat pump knows the outdoor temperature and what it tells the heat pump.
  if not control then
    ask[#ask + 1] = measure("/gateway/nodes/", function(list) for _, n in ipairs(list) do if n.type == 1 then control = n.uuid end end end)
  else
    ask[#ask + 1] = measure("/measurements/" .. control .. "/latest?type=temperature_C", function(x) show("outdoor", tonumber(x.value), {name = "Outdoor", unit = "°C", class = "temperature"}) end)
    ask[#ask + 1] = measure("/measurements/" .. control .. "/latest?type=control_value_C", function(x) show("told", tonumber(x.value), {name = "Outdoor temperature the heat pump is told", unit = "°C", class = "temperature"}) end)
  end
  in_turn(ask)
end}
