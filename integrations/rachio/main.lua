--@use web
local base, headers = "https://api.rach.io/1/public/", {Authorization = "Bearer " .. trim(kopplo.setting("key"))}
local denied, person, devices, asks = "Rachio refuses the key", nil, {}, {}
local function tell(path, body, name, again) order({url = base .. path, method = "PUT", json = body, headers = headers}, name, again) end
poll{who = "Rachio", denied = denied, every = 3600, max_body = 262144, headers = headers, keys = {}, ask = function(r, done)
  if person then return request(r, done) end
  request({url = base .. "person/info", headers = headers}, function(d, res)
    if not d or not d.id then return done(nil, res) end
    person = d.id
    r.url = base .. "person/" .. person
    request(r, done)
  end)
end, request = function() return {url = base .. "person/" .. (person or ""), headers = headers, max_body = 262144} end, use = function(d)
  if type(d.devices) ~= "table" then return "not understood" end
  for _, x in ipairs(d.devices) do
    if x.id and not devices[x.id] then
      devices[x.id] = x
      local k = key_of(x.id:sub(1, 8)) .. "_"
      local about, keys = {id = k:sub(1, -2), name = x.name or "Rachio", model = x.model}, {}
      for _, z in ipairs(type(x.zones) == "table" and x.zones or {}) do if z.enabled then keys[k .. "zone_" .. math.floor(z.zoneNumber)] = true end end
      -- What waters now. An empty answer means that nothing does.
      asks[x.id] = poll{who = "Rachio", denied = denied, url = base .. "device/" .. x.id .. "/current_schedule", headers = headers, keys = keys, use = function(s)
        for _, z in ipairs(x.zones or {}) do
          if z.enabled then
            show(k .. "zone_" .. math.floor(z.zoneNumber), s.status == "PROCESSING" and s.zoneId == z.id, {name = z.name, type = "switch", device = about, on_set = function(v)
              if v then tell("zone/start", {id = z.id, duration = math.floor(kopplo.setting("minutes")) * 60}, z.name, asks[x.id]) else tell("device/stop_water", {id = x.id}, z.name, asks[x.id]) end
            end})
          end
        end
        show(k .. "stop", true, {name = "Stop all watering", type = "button", device = about, on_set = function() tell("device/stop_water", {id = x.id}, "Stop all watering", asks[x.id]) end})
        show(k .. "delay", true, {name = "Rain delay, one day", type = "button", device = about, on_set = function() tell("device/rain_delay", {id = x.id, duration = 86400}, "Rain delay") end})
      end}
    end
  end
end}
