--@use web
local host = "http://" .. trim(kopplo.setting("address"))
local new, again, scenes = kopplo.setting("hub") ~= "Second generation or older (hub)", nil, {}
local function text(s) return type(s) == "string" and kopplo.base64(s, true) or nil end
local function move(id, name, positions)
  if new then return order({url = host .. "/home/shades/positions?ids=" .. id, method = "PUT", json = {positions = positions}}, name, again) end
  order({url = host .. "/api/shades/" .. id, method = "PUT", json = {shade = {id = id, positions = positions}}}, name, again)
end
again = poll{who = "The hub", url = host .. (new and "/home/shades" or "/api/shades"), use = function(d)
  local list = new and d or d.shadeData
  if type(list) ~= "table" or new and #d == 0 and next(d) then return "not understood" end
  for _, x in ipairs(list) do
    if x.id then
      local id = math.floor(x.id)
      local k, name = "s" .. id .. "_", x.ptName or text(x.name) or "Shade " .. id
      local about, p = {id = "s" .. id, name = name}, type(x.positions) == "table" and x.positions or {}
      local at = {}
      if new then at = {p.primary, p.secondary, p.tilt}
      else for i = 1, 2 do local kind = p["posKind" .. i] if kind and kind <= 3 and p["position" .. i] then at[kind] = p["position" .. i] / 65535 end end end
      local kind = x.capabilities or 0
      local function put(i, key, title)
        if not at[i] then return end
        show(k .. key, math.floor(at[i] * 100 + 0.5), {name = title, unit = "%", type = "number", min = 0, max = 100, step = 1, device = about, on_set = function(v)
          if new then return move(id, name, {[({"primary", "secondary", "tilt"})[i]] = v / 100}) end
          local to = {posKind1 = i, position1 = math.floor(v * 655.35 + 0.5)}
          -- A shade with two rails wants to know where both shall be.
          if i ~= 3 and at[3 - i] then to.posKind2, to.position2 = 3 - i, math.floor(at[3 - i] * 65535 + 0.5) end
          move(id, name, to)
        end})
      end
      if kind ~= 5 then put(1, "open", "Open") end
      if kind == 7 or kind == 8 or kind == 9 or kind == 10 then put(2, "second", "Second rail") end
      if kind == 1 or kind == 2 or kind == 4 or kind == 5 or kind == 9 or kind == 10 then put(3, "tilt", "Tilt") end
      show(k .. "stop", true, {name = "Stop", type = "button", device = about, on_set = function()
        if new then order({url = host .. "/home/shades/stop?ids=" .. id, method = "PUT", json = {ids = {id}}}, name .. ", stop", again)
        else order({url = host .. "/api/shades/" .. id, method = "PUT", json = {shade = {motion = "stop"}}}, name .. ", stop", again) end
      end})
      if (x.batteryStatus or 0) > 0 then show(k .. "battery", ({"Low", "Medium", "High", "Plugged in"})[x.batteryStatus], {name = "Battery", device = about}) end
    end
  end
  for _, x in ipairs(scenes) do
    show("scene" .. x.id, true, {name = x.name, type = "button", device = {id = "scenes", name = "Scenes"}, on_set = function()
      order(new and {url = host .. "/home/scenes/" .. x.id .. "/activate", method = "PUT", json = {}} or {url = host .. "/api/scenes?sceneId=" .. x.id}, "Scene", again)
    end})
  end
end}
poll{who = "The hub", url = host .. (new and "/home/scenes" or "/api/scenes"), every = 3600, keys = {}, first = 3, use = function(d)
  if not new and type(d.sceneData) ~= "table" then return "not understood" end
  scenes = {}
  for _, x in ipairs(new and d or type(d.sceneData) == "table" and d.sceneData or {}) do
    if x.id then local id = math.floor(x.id) scenes[#scenes + 1] = {id = id, name = x.ptName or text(x.name) or "Scene " .. id} end
  end
  kopplo.after(1, again)
end}
