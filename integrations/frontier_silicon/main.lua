--@use several
--@use xml
--@use media
local base, pin, modes, steps, again = "http://" .. trim(kopplo.setting("address")) .. "/fsapi/", trim(kopplo.setting("pin")):gsub("%W", ""), nil, 20, nil
local function ask(what, more) return {url = base .. what .. "?pin=" .. pin .. (more or "")} end
local function get(node) return ask("GET/netRemote." .. node) end
local function set(node, v, name) order(ask("SET/netRemote." .. node, "&value=" .. v), name, again, plain) end
local function value(d) if not d or not d.s or tag(d.s, "status") ~= "FS_OK" then return nil end local x = tag(d.s, "value") return x and unescape(x:match("^%s*<[%w_]+>(.-)</[%w_]+>%s*$") or "") end
local STATE = {[1] = "Playing", [2] = "Playing", [3] = "Paused"}
again = poll{who = "The radio", denied = "The radio refuses the PIN", ask = several(plain), request = function()
  local list = {get("sys.power"), get("sys.audio.volume"), get("sys.audio.mute"), get("sys.mode"), get("play.status"), get("play.info.name"), get("play.info.text"), get("play.info.artist")}
  if not modes then list[9], list[10] = get("sys.caps.volumeSteps"), ask("LIST_GET_NEXT/netRemote.sys.caps.validModes/-1", "&maxItems=50") end
  return {list = list}
end, use = function(d)
  local on = value(d[1])
  if not on then return "not understood" end
  if not modes and d[10] and d[10].s then
    steps, modes = tonumber(value(d[9])) or 21, {}
    steps = math.max(1, steps - 1)
    for item, a in each(d[10].s, "item") do
      local id, label, pickable
      for f, n in each(item, "field") do
        local x = f:match("<[%w_]+>(.-)</[%w_]+>")
        n = attr(n, "name")
        if n == "label" then label = x and unescape(x) elseif n == "selectable" then pickable = x end
      end
      id = tonumber(attr(a, "key"))
      if id and label and pickable ~= "0" then modes[#modes + 1] = {id = id, name = label} end
    end
  end
  on = on == "1"
  local mode, list, now = tonumber(value(d[4])), {}, nil
  for i, m in ipairs(modes or {}) do list[i] = m.name if m.id == mode then now = m.name end end
  local v = tonumber(value(d[2]))
  local artist = value(d[8]) or ""
  player({on = on, volume = v and v / steps * 100, mute = value(d[3]) == "1", source = now, sources = list, state = not on and "Off" or STATE[tonumber(value(d[5]))] or "Idle", title = value(d[6]) or "", artist = artist ~= "" and artist or value(d[7]) or "", can = {"play", "pause", "next", "previous"}, tell = function(what, x, name)
    if what == "on" then set("sys.power", x and 1 or 0, name)
    elseif what == "volume" then set("sys.audio.volume", string.format("%d", math.floor(x / 100 * steps + 0.5)), name)
    elseif what == "mute" then set("sys.audio.mute", x and 1 or 0, name)
    elseif what == "source" then for _, m in ipairs(modes) do if m.name == x then set("sys.mode", string.format("%d", m.id), name) end end
    else set("play.control", ({play = 1, pause = 2, next = 3, previous = 4})[what], name) end
  end})
end}
