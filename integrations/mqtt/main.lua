-- MQTT 3.1.1 and Home Assistant's MQTT discovery: https://www.home-assistant.io/integrations/mqtt#mqtt-discovery
-- A device describes itself once in JSON (the broker keeps it), then sends its values to the topics named there.
local MAX_PACKET, MAX_THINGS = 48 * 1024, 120
local prefix = kopplo.setting("prefix") or "homeassistant"
if prefix == "" then prefix = "homeassistant" end
local only = {}
for word in (kopplo.setting("only") or ""):gmatch("[^,]+") do
  word = word:lower():match("^%s*(.-)%s*$")
  if word ~= "" then only[#only + 1] = word end
end

-- ------------------------------------------------ templates
-- The part of Jinja that such devices use: paths, filters, sums, comparisons, "a if b else c", {% if %} and {% set %}.
-- compile() gives a function of the variables. What is not known is an error at once, and the value is left out.
local function truth(v)
  if type(v) == "table" then return next(v) ~= nil end
  return v ~= nil and v ~= false and v ~= 0 and v ~= ""
end
local function str(v)                                   -- as Python writes it
  if v == true then return "True" elseif v == false then return "False" elseif v == nil then return "" end
  if type(v) == "table" then return kopplo.json_encode(v) end
  return tostring(v)
end
local function num(v, other)
  if type(v) == "boolean" then return v and 1 or 0 end
  return tonumber(v) or other
end
local function rounded(v, n)
  v, n = num(v), num(n, 0)
  if not v then return nil end
  local p = 10 ^ n
  v = v * p
  local whole = math.floor(v)
  if v - whole > 0.5 or v - whole == 0.5 and whole % 2 == 1 then whole = whole + 1 end
  return n > 0 and whole / p or whole // p
end
local FILTERS = {
  float = function(v, d) v = num(v, d) return v and v + 0.0 end,
  int = function(v, d) v = num(v, d) return v and (v >= 0 and math.floor(v) or math.ceil(v)) end,
  round = rounded,
  abs = function(v) return math.abs(num(v)) end,
  lower = function(v) return str(v):lower() end,
  upper = function(v) return str(v):upper() end,
  trim = function(v) return str(v):match("^%s*(.-)%s*$") end,
  string = str,
  default = function(v, d) if v == nil then return d end return v end,
  is_defined = function(v) return v end,
  length = function(v) return #v end,
  replace = function(v, a, b)
    a = str(a):gsub("%p", "%%%0")
    return (str(v):gsub(a, (str(b):gsub("%%", "%%%%"))))
  end,
  tojson = function(v) return kopplo.json_encode(v) end,
}
FILTERS.to_json, FILTERS.d = FILTERS.tojson, FILTERS.default
local BINARY = {
  ["+"] = function(a, b) if type(a) == "string" then return a .. str(b) end return num(a) + num(b) end,
  ["-"] = function(a, b) return num(a) - num(b) end,
  ["*"] = function(a, b) return num(a) * num(b) end,
  ["/"] = function(a, b) return num(a) / num(b) end,
  ["//"] = function(a, b) return num(a) // num(b) end,
  ["%"] = function(a, b) return num(a) % num(b) end,
  ["~"] = function(a, b) return str(a) .. str(b) end,
  ["=="] = function(a, b) return a == b end,
  ["!="] = function(a, b) return a ~= b end,
  ["<"] = function(a, b) return a < b end,
  [">"] = function(a, b) return a > b end,
  ["<="] = function(a, b) return a <= b end,
  [">="] = function(a, b) return a >= b end,
}
local function within(a, list)
  if type(list) == "string" then return list:find(str(a), 1, true) ~= nil end
  if type(list) ~= "table" then return false end
  if list[a] ~= nil and type(a) == "string" then return true end
  for _, v in ipairs(list) do if v == a then return true end end
  return false
end
local function get(o, k)
  if type(o) ~= "table" or k == nil then return nil end
  if math.type(k) == "integer" then return o[k >= 0 and k + 1 or #o + 1 + k] end
  return o[k]
end

local function tokens(s)
  local list, at = {}, 1
  while true do
    at = s:find("%S", at)
    if not at then return list end
    local c, word = s:sub(at, at), s:match("^[%a_][%w_]*", at)
    if word then list[#list + 1] = {"name", word} at = at + #word
    elseif c:match("%d") then
      word = s:match("^%d+%.%d+", at) or s:match("^%d+", at)
      list[#list + 1] = {"value", tonumber(word)} at = at + #word
    elseif c == "'" or c == '"' then
      local stop = s:find(c, at + 1, true)
      if not stop then error("a text without an end", 0) end
      list[#list + 1] = {"value", s:sub(at + 1, stop - 1)} at = stop + 1
    else
      word = s:sub(at, at + 1)
      if not (word == "==" or word == "!=" or word == "<=" or word == ">=" or word == "//") then word = c end
      list[#list + 1] = {word} at = at + #word
    end
  end
end
local function expression(source)
  local t, at = tokens(source), 1
  local function peek(kind, name) local x = t[at] return x and x[1] == kind and (not name or x[2] == name) end
  local function take(kind, name) if peek(kind, name) then at = at + 1 return t[at - 1] end end
  local function need(kind, name) return take(kind, name) or error("not understood: " .. source, 0) end
  local whole
  local function arguments()
    local list = {}
    if take(")") then return list end
    repeat
      if t[at + 1] and t[at + 1][1] == "=" then at = at + 2 end      -- the name of an argument
      list[#list + 1] = whole()
    until not take(",")
    need(")")
    return list
  end
  local function filter(name, value, args)
    local f = FILTERS[name] or error("unknown filter: " .. name, 0)
    return function(v)
      local a, b = args[1], args[2]
      return f(value(v), a and a(v), b and b(v))
    end
  end
  local function primary()
    local x, f = take("value"), nil
    if x then local v = x[2] f = function() return v end
    elseif take("(") then f = whole() need(")")
    elseif take("[") then
      local list = {}
      if not take("]") then
        repeat list[#list + 1] = whole() until not take(",")
        need("]")
      end
      f = function(v) local o = {} for i, e in ipairs(list) do o[i] = e(v) end return o end
    else
      local name = need("name")[2]
      local plain = name:lower()
      if plain == "true" then f = function() return true end
      elseif plain == "false" then f = function() return false end
      elseif plain == "none" or plain == "null" then f = function() return nil end
      elseif take("(") then
        local args = arguments()
        if not args[1] then error("unknown function: " .. name, 0) end
        f = filter(name, table.remove(args, 1), args)
      else f = function(v) return v[name] end end
    end
    while true do
      local o = f
      if take(".") then
        local name = (take("value") or need("name"))[2]
        if take("(") then
          local args = arguments()
          if name == "get" and args[1] then
            f = function(v) local r = get(o(v), args[1](v)) if r == nil and args[2] then return args[2](v) end return r end
          else f = filter(name, o, args) end
        else f = function(v) return get(o(v), name) end end
      elseif take("[") then
        local k = whole()
        need("]")
        f = function(v) return get(o(v), k(v)) end
      elseif take("|") then f = filter(need("name")[2], o, take("(") and arguments() or {})
      else return f end
    end
  end
  local function sign()
    if take("-") then local a = sign() return function(v) return -num(a(v)) end end
    return primary()
  end
  local function level(ops, below)
    return function()
      local a = below()
      while true do
        local op
        for _, o in ipairs(ops) do if peek(o) then op = o end end
        if not op then return a end
        at = at + 1
        local left, right, f = a, below(), BINARY[op]
        a = function(v) return f(left(v), right(v)) end
      end
    end
  end
  local sum = level({"+", "-", "~"}, level({"*", "/", "//", "%"}, sign))
  local plain = level({"==", "!=", "<", ">", "<=", ">="}, sum)
  local function compared()
    local a = plain()
    if take("name", "in") then local b = plain() return function(v) return within(a(v), b(v)) end end
    if peek("name", "not") and t[at + 1] and t[at + 1][2] == "in" then
      at = at + 2
      local b = plain()
      return function(v) return not within(a(v), b(v)) end
    end
    if take("name", "is") then
      local no, what = take("name", "not"), need("name")[2]:lower()
      if what == "defined" then return function(v) return (a(v) ~= nil) == not no end end
      if what == "none" or what == "undefined" then return function(v) return (a(v) == nil) == not no end end
      if what == "number" then return function(v) return (type(a(v)) == "number") == not no end end
      error("unknown test: " .. what, 0)
    end
    return a
  end
  local function no()
    if take("name", "not") then local a = no() return function(v) return not truth(a(v)) end end
    return compared()
  end
  local function both()
    local a = no()
    while take("name", "and") do
      local left, right = a, no()
      a = function(v) local x = left(v) if truth(x) then return right(v) end return x end
    end
    return a
  end
  local function either()
    local a = both()
    while take("name", "or") do
      local left, right = a, both()
      a = function(v) local x = left(v) if truth(x) then return x end return right(v) end
    end
    return a
  end
  whole = function()
    local a = either()
    if not take("name", "if") then return a end
    local when, other = either(), nil
    if take("name", "else") then other = whole() end
    return function(v) if truth(when(v)) then return a(v) end return other and other(v) end
  end
  local f = whole()
  if t[at] then error("not understood: " .. source, 0) end
  return f
end

local function compile(source)
  local at, block = 1, nil
  local function next_tag()
    local from, stop, open = source:find("{([{%%#])", at)
    if not from then return nil end
    local close = open == "{" and "}}" or open == "%" and "%}" or "#}"
    local e = source:find(close, stop + 1, true) or error("a template without an end", 0)
    local text = source:sub(at, from - 1)
    at = e + 2
    return text, open, source:sub(stop + 1, e - 1):match("^%-?%s*(.-)%s*%-?$")
  end
  local function plain(list, text) if text:find("%S") or #list > 0 and text ~= "" then list[#list + 1] = function(_, out) out[#out + 1] = text end end end
  block = function(inside)
    local list = {}
    while true do
      local text, kind, code = next_tag()
      if not text then
        if inside then error("an if without an end", 0) end
        plain(list, source:sub(at))
        return list
      end
      plain(list, text)
      if kind == "{" then
        local f = expression(code)
        list[#list + 1] = function(v, out) local x = f(v) if x ~= nil then out[#out + 1] = x end end
      elseif kind == "%" then
        local word, rest = code:match("^(%a+)%s*(.*)$")
        if word == "if" then
          local ways = {}
          repeat
            local when = word ~= "else" and expression(rest)
            local body
            body, word, rest = block(true)
            ways[#ways + 1] = {when, body}
          until word == "endif"
          list[#list + 1] = function(v, out)
            for _, w in ipairs(ways) do
              if not w[1] or truth(w[1](v)) then for _, f in ipairs(w[2]) do f(v, out) end return end
            end
          end
        elseif word == "set" then
          local name, value = rest:match("^([%a_][%w_]*)%s*=%s*(.+)$")
          if not name then error("not understood: " .. code, 0) end
          local f = expression(value)
          list[#list + 1] = function(v) v[name] = f(v) end
        elseif inside and (word == "elif" or word == "else" or word == "endif") then return list, word, rest
        else error("not understood: " .. code, 0) end
      end
    end
  end
  local list = block()
  return function(v)
    local out = {}
    for _, f in ipairs(list) do f(v, out) end
    local last
    for i, x in ipairs(out) do                          -- a value alone keeps its kind; with text around it all is text
      if type(x) ~= "string" or x:find("%S") then
        if last then
          for j, y in ipairs(out) do out[j] = str(y) end
          return (table.concat(out):match("^%s*(.-)%s*$"))
        end
        last = i
      end
    end
    local x = out[last or 1]
    return type(x) == "string" and x:match("^%s*(.-)%s*$") or x
  end
end

-- ------------------------------------------------ the short names a device may use
local SHORT = {
  act_t = "action_topic", act_tpl = "action_template", avty = "availability", avty_mode = "availability_mode", avty_t = "availability_topic", avty_tpl = "availability_template",
  bri_cmd_t = "brightness_command_topic", bri_scl = "brightness_scale", bri_stat_t = "brightness_state_topic", bri_val_tpl = "brightness_value_template",
  cmd_t = "command_topic", cmd_tpl = "command_template", cmps = "components", curr_temp_t = "current_temperature_topic", curr_temp_tpl = "current_temperature_template",
  dev = "device", dev_cla = "device_class", en = "enabled_by_default", exp_aft = "expire_after",
  mode_cmd_t = "mode_command_topic", mode_cmd_tpl = "mode_command_template", mode_stat_t = "mode_state_topic", mode_stat_tpl = "mode_state_template",
  ops = "options", p = "platform", pct_cmd_t = "percentage_command_topic", pct_cmd_tpl = "percentage_command_template", pct_stat_t = "percentage_state_topic", pct_val_tpl = "percentage_value_template",
  pl_avail = "payload_available", pl_not_avail = "payload_not_available", pl_cls = "payload_close", pl_lock = "payload_lock", pl_off = "payload_off", pl_on = "payload_on",
  pl_open = "payload_open", pl_prs = "payload_press", pl_stop = "payload_stop", pl_unlk = "payload_unlock", pos_clsd = "position_closed", pos_open = "position_open",
  pos_t = "position_topic", pos_tpl = "position_template", ret = "retain", set_pos_t = "set_position_topic", set_pos_tpl = "set_position_template", schema = "schema",
  spd_rng_max = "speed_range_max", spd_rng_min = "speed_range_min", stat_cla = "state_class", stat_closed = "state_closed", stat_closing = "state_closing", stat_locked = "state_locked", stat_off = "state_off", stat_on = "state_on",
  stat_open = "state_open", stat_t = "state_topic", stat_tpl = "state_template", stat_unlocked = "state_unlocked", stat_val_tpl = "state_value_template", sup_clrm = "supported_color_modes",
  t = "topic", temp_cmd_t = "temperature_command_topic", temp_cmd_tpl = "temperature_command_template", temp_stat_t = "temperature_state_topic", temp_stat_tpl = "temperature_state_template",
  temp_unit = "temperature_unit", unit_of_meas = "unit_of_measurement", uniq_id = "unique_id", val_tpl = "value_template",
}
local TEMPLATES = {}
for _, k in pairs(SHORT) do if k:sub(-9) == "_template" then TEMPLATES[#TEMPLATES + 1] = k end end
local SHORT_DEVICE = {cns = "connections", ids = "identifiers", mf = "manufacturer", mdl = "model", sa = "suggested_area", sn = "serial_number"}
local function long(o, names)
  local r = {}
  for k, v in pairs(o) do r[names[k] or k] = v end
  return r
end
local function topics(c, base)
  if type(base) ~= "string" then return end
  for k, v in pairs(c) do
    if type(v) == "string" and (k == "topic" or k:sub(-6) == "_topic") then
      if v:sub(1, 1) == "~" then c[k] = base .. v:sub(2) elseif v:sub(-1) == "~" then c[k] = v:sub(1, -2) .. base end
    end
  end
end

-- ------------------------------------------------ the conversation
local link, waits, ready, open
local failures, heard, packet = 0, 0, 0
local things, count, left_out, full = {}, 0, {}, false  -- things: discovery topic (and part) = what it describes
local listeners, asked, to_ask = {}, {}, {}             -- topic = functions; topics that the broker knows we want

local function text(s) return string.pack(">s2", s) end
local function send(kind, body)
  local n, size = #body, ""
  repeat
    size, n = size .. string.char(n & 127 | (n > 127 and 128 or 0)), n >> 7
  until n == 0
  return link and kopplo.send(link, string.char(kind) .. size .. body)
end
local function subscribe()
  while ready and #to_ask > 0 do
    local list = {}
    while #to_ask > 0 and #list < 20 do
      local topic = table.remove(to_ask)
      if asked[topic] then asked[topic] = "done" end
      list[#list + 1] = text(topic) .. "\0"
    end
    packet = packet % 65535 + 1
    send(0x82, string.pack(">I2", packet) .. table.concat(list))
  end
end
local function listen(topic, owner, fn)
  if type(topic) ~= "string" or topic == "" or topic:find("[+#]") then return end
  listeners[topic] = listeners[topic] or {}
  table.insert(listeners[topic], {owner = owner, fn = fn})
  if asked[topic] ~= "soon" then                        -- also when we have it already: the broker then sends what it keeps again
    asked[topic] = "soon"
    if #to_ask == 0 then kopplo.after(1, subscribe) end
    to_ask[#to_ask + 1] = topic
  end
end
local function publish(c, topic, payload)
  if type(topic) ~= "string" then return end
  if not ready or not send(c.retain == true and 0x31 or 0x30, text(topic) .. payload) then kopplo.log("could not be changed, there is no connection to the broker") end
end

-- ------------------------------------------------ values
local function put(th, slot, value)
  local s = th.slots[slot]
  if not s then return end
  s.last, s.at = value, kopplo.now()
  if not th.away then kopplo.update(s.key, value) end
end
local function gone(th) for _, s in pairs(th.slots) do kopplo.update(s.key, nil) end end
local function shown(th) for _, s in pairs(th.slots) do kopplo.update(s.key, s.last) end end
-- One timer for everything that has to wait.
local waiting, timer = {}, nil
local function tick()
  local now, rest = waiting, {}
  waiting, timer = {}, nil
  for _, w in ipairs(now) do
    w.seconds = w.seconds - 1
    if w.seconds > 0 then rest[#rest + 1] = w elseif not w.off then w.fn() end
  end
  for _, w in ipairs(waiting) do rest[#rest + 1] = w end
  waiting = rest
  if #waiting > 0 and not timer then timer = kopplo.after(1, tick) end
end
local function later(seconds, fn)
  local w = {seconds = seconds, fn = fn}
  waiting[#waiting + 1] = w
  timer = timer or kopplo.after(1, tick)
  return w
end
-- Some devices tell a value many times a second. Once a second is enough for a home.
local function calm(th, slot, value)
  local s, now = th.slots[slot], kopplo.now()
  if not s then return end
  if not now or s.at ~= now then s.next = nil return put(th, slot, value) end
  if s.next == nil then later(1, function() if s.next ~= nil and not th.dead then put(th, slot, s.next) s.next = nil end end) end
  s.next = value
end

-- The same templates come back for every device: each is kept once.
local compiled = setmetatable({}, {__mode = "v"})
local function reader(source)
  if type(source) ~= "string" or source == "" then return nil end
  local f = compiled[source] or compile(source)
  compiled[source] = f
  return f
end
-- Gives what the template makes of a message; nil when it says nothing about this value.
local function read(f, m)
  if not f then return m.text end
  local ok, v = pcall(f, {value = m.text, value_json = m.json()})
  if ok then return v end
end
local function hear(th, topic, template, fn)
  local f = reader(template)
  listen(topic, th, function(m)
    local v = read(f, m)
    if v ~= nil and v ~= "" then fn(v) end
  end)
end
-- What goes out: the template with the value in it, or the value itself.
local function writer(c, topic, template)
  local f = reader(template)
  return function(v)
    if math.type(v) == "float" and v == math.floor(v) then v = math.floor(v) end
    publish(c, topic, f and str(f({value = v, position = v, percentage = v})) or type(v) == "number" and string.format("%.10g", v) or str(v))
  end
end

local function sum(s)
  local h = 5381
  for i = 1, #s do h = (h * 33 + s:byte(i)) & 0xFFFFFFFF end
  return h
end
local function title(s) return (s:gsub("_", " "):gsub("^%l", string.upper)) end
-- The same key every time the hub starts: from the device's own number and the name in the discovery topic.
local function declare(th, slot, about)
  local id = th.object .. (about.part and "_" .. about.part or "")
  id = id:lower():gsub("[^%w]", "_")
  if #id > 21 then id = id:sub(1, 16) .. string.format("_%04x", sum(id) & 0xFFFF) end
  local key = th.device.id .. "_" .. id
  about.name = (th.name or title(th.c.device_class or th.component)) .. (about.part and " " .. title(about.part):lower() or "")
  if about.alone then about.name = about.alone end
  about.part, about.alone = nil, nil
  about.key, about.device = key, th.device
  local set = about.on_set                              -- after a new description the same value may go to another topic
  if th.known[key] then th.known[key].set = set end
  if not th.known[key] then
    if count >= MAX_THINGS then full = true return end
    for _, other in pairs(things) do if other ~= th and other.known[key] then return end end
    local mine = {set = set}
    if set then about.on_set = function(v) mine.set(v) end end
    kopplo.entity(about)
    count, th.known[key] = count + 1, mine
  end
  th.slots[slot] = th.slots[slot] or {}
  th.slots[slot].key = key
  return true
end
local function numbers(c) return tonumber(c.min) or 1, tonumber(c.max) or 100, tonumber(c.step) or 1 end
local function on_off(th, c, names)
  local on, off = str(c.payload_on == nil and (names and names[1] or "ON") or c.payload_on), str(c.payload_off == nil and (names and names[2] or "OFF") or c.payload_off)
  local state_on, state_off = c.state_on == nil and on or str(c.state_on), c.state_off == nil and off or str(c.state_off)
  return function(v)
    v = str(v)
    if v == state_on then put(th, "main", true) elseif v == state_off then put(th, "main", false) end
  end, on, off
end
local function percent(v, low, high) return math.floor((v - low) / (high - low) * 100 + 0.5) end

local KINDS = {}
function KINDS.sensor(th, c)
  local numeric = c.unit_of_measurement or c.state_class
  declare(th, "main", {unit = type(c.unit_of_measurement) == "string" and c.unit_of_measurement or nil, class = c.device_class})
  hear(th, c.state_topic, c.value_template, function(v)
    if type(v) == "table" then return end
    local n = type(v) ~= "boolean" and tonumber(v)
    if n then calm(th, "main", n) elseif not numeric then calm(th, "main", str(v):sub(1, 200)) elseif v == "None" or v == "unknown" or v == "unavailable" then put(th, "main", nil) end
  end)
end
function KINDS.binary_sensor(th, c)
  declare(th, "main", {type = "binary_sensor", class = c.device_class})
  hear(th, c.state_topic, c.value_template, (on_off(th, c)))
  if tonumber(c.off_delay) then
    listen(c.state_topic, th, function()
      if th.off then th.off.off = true end
      th.off = later(math.max(1, tonumber(c.off_delay)), function() if not th.dead then put(th, "main", false) end end)
    end)
  end
end
KINDS["switch"] = function(th, c)
  local show, on, off = on_off(th, c)
  local write = writer(c, c.command_topic, c.command_template)
  declare(th, "main", {type = "switch", on_set = function(v) write(v and on or off) if not c.state_topic then put(th, "main", v) end end})
  hear(th, c.state_topic, c.value_template, show)
end
KINDS.siren = KINDS["switch"]
function KINDS.light(th, c)
  local modes, dim = c.supported_color_modes, c.brightness == true
  if type(modes) == "table" then for _, m in ipairs(modes) do dim = dim or m ~= "onoff" end end
  local scale = tonumber(c.brightness_scale) or 255
  local function level(v) put(th, "level", math.max(1, percent(v, 0, scale))) end
  if c.schema == "json" then
    local function write(o) publish(c, c.command_topic, kopplo.json_encode(o)) end
    declare(th, "main", {type = "switch", on_set = function(v) write{state = v and "ON" or "OFF"} if not c.state_topic then put(th, "main", v) end end})
    if dim then declare(th, "level", {part = "brightness", type = "number", unit = "%", min = 1, max = 100, step = 1, on_set = function(v) write{state = "ON", brightness = math.floor(v * scale / 100 + 0.5)} end}) end
    listen(c.state_topic, th, function(m)
      local s = m.json()
      if type(s) ~= "table" then return end
      if s.state == "ON" then put(th, "main", true) elseif s.state == "OFF" then put(th, "main", false) end
      if dim and tonumber(s.brightness) then level(tonumber(s.brightness)) end
    end)
  elseif c.schema == nil or c.schema == "basic" or c.schema == "default" then
    local show, on, off = on_off(th, c)
    declare(th, "main", {type = "switch", on_set = function(v) publish(c, c.command_topic, v and on or off) if not c.state_topic then put(th, "main", v) end end})
    hear(th, c.state_topic, c.state_value_template or c.value_template, show)
    if c.brightness_command_topic then
      local write = writer(c, c.brightness_command_topic, c.brightness_command_template)
      declare(th, "level", {part = "brightness", type = "number", unit = "%", min = 1, max = 100, step = 1, on_set = function(v) write(math.floor(v * scale / 100 + 0.5)) end})
      hear(th, c.brightness_state_topic, c.brightness_value_template, function(v) if tonumber(v) then level(tonumber(v)) end end)
    end
  else error("this kind of light", 0) end
end
function KINDS.cover(th, c)
  local low, high = tonumber(c.position_closed) or 0, tonumber(c.position_open) or 100
  local options, send_it = {}, {Open = c.payload_open or "OPEN", Close = c.payload_close or "CLOSE", Stop = c.payload_stop or "STOP"}
  if c.command_topic then
    options = {"Open", "Close"}
    if c.payload_stop ~= "" then options[3] = "Stop" end
    local write = writer(c, c.command_topic)
    declare(th, "main", {type = "select", options = options, on_set = function(v) write(send_it[v]) if not c.state_topic and not c.position_topic and v ~= "Stop" then put(th, "main", v) end end})
    local closed, opened = str(c.state_closed or "closed"), str(c.state_open or "open")
    hear(th, c.state_topic, c.value_template, function(v)
      v = str(v)
      if v == closed then put(th, "main", "Close") elseif v == opened or v == "opening" or v == "closing" then put(th, "main", "Open") end
    end)
  end
  if c.set_position_topic then
    local write = writer(c, c.set_position_topic, c.set_position_template)
    declare(th, "level", {part = "position", type = "number", unit = "%", min = 0, max = 100, step = 1, on_set = function(v) write(math.floor(low + v / 100 * (high - low) + 0.5)) end})
  elseif c.position_topic then declare(th, "level", {part = "position", unit = "%"}) end
  hear(th, c.position_topic, c.position_template, function(v)
    v = tonumber(v)
    if not v then return end
    v = percent(v, low, high)
    put(th, "level", v)
    if not c.state_topic then put(th, "main", v == 0 and "Close" or "Open") end
  end)
end
KINDS.valve = function(th, c)
  if c.reports_position then error("this kind of valve", 0) end
  KINDS.cover(th, c)
end
function KINDS.lock(th, c)
  local write = writer(c, c.command_topic, c.command_template)
  declare(th, "main", {type = "select", options = {"Lock", "Unlock"}, on_set = function(v)
    write(v == "Lock" and (c.payload_lock or "LOCK") or c.payload_unlock or "UNLOCK")
    if not c.state_topic then put(th, "main", v) end
  end})
  hear(th, c.state_topic, c.value_template, function(v)
    v = str(v)
    if v == str(c.state_locked or "LOCKED") then put(th, "main", "Lock") elseif v == str(c.state_unlocked or "UNLOCKED") then put(th, "main", "Unlock") end
  end)
end
function KINDS.number(th, c)
  local low, high, step = numbers(c)
  local write = writer(c, c.command_topic, c.command_template)
  declare(th, "main", {type = "number", unit = c.unit_of_measurement, class = c.device_class, min = low, max = high, step = step, on_set = function(v) write(v) if not c.state_topic then put(th, "main", v) end end})
  hear(th, c.state_topic, c.value_template, function(v) if tonumber(v) then put(th, "main", tonumber(v)) end end)
end
function KINDS.select(th, c)
  if type(c.options) ~= "table" or not c.options[1] then return end
  local options = {}
  for i, o in ipairs(c.options) do options[i] = str(o) end
  local write = writer(c, c.command_topic, c.command_template)
  declare(th, "main", {type = "select", options = options, on_set = function(v) write(v) if not c.state_topic then put(th, "main", v) end end})
  hear(th, c.state_topic, c.value_template, function(v) if within(str(v), options) then put(th, "main", str(v)) end end)
end
function KINDS.button(th, c)
  local write = writer(c, c.command_topic, c.command_template)
  declare(th, "main", {type = "button", on_set = function() write(c.payload_press or "PRESS") end})
end
function KINDS.fan(th, c)
  local show, on, off = on_off(th, c)
  local write = writer(c, c.command_topic, c.command_template)
  declare(th, "main", {type = "switch", on_set = function(v) write(v and on or off) if not c.state_topic then put(th, "main", v) end end})
  hear(th, c.state_topic, c.state_value_template, show)
  if c.percentage_command_topic then
    local low, high = (tonumber(c.speed_range_min) or 1) - 1, tonumber(c.speed_range_max) or 100
    local speed = writer(c, c.percentage_command_topic, c.percentage_command_template)
    declare(th, "level", {part = "speed", type = "number", unit = "%", min = 1, max = 100, step = 1, on_set = function(v) speed(math.ceil(low + v / 100 * (high - low))) end})
    hear(th, c.percentage_state_topic, c.percentage_value_template, function(v) if tonumber(v) and tonumber(v) > low then put(th, "level", percent(tonumber(v), low, high)) end end)
  end
end
function KINDS.climate(th, c)
  local unit = c.temperature_unit == "F" and "°F" or "°C"
  if c.current_temperature_topic then
    declare(th, "now", {part = "temperature", alone = "Temperature", unit = unit, class = "temperature"})
    hear(th, c.current_temperature_topic, c.current_temperature_template, function(v) if tonumber(v) then calm(th, "now", tonumber(v)) end end)
  end
  if c.temperature_command_topic then
    local write = writer(c, c.temperature_command_topic, c.temperature_command_template)
    declare(th, "target", {part = "target", alone = "Set to", type = "number", unit = unit, class = "temperature", min = tonumber(c.min_temp) or 7, max = tonumber(c.max_temp) or 35, step = tonumber(c.temp_step) or 1, on_set = function(v)
      write(v)
      if not c.temperature_state_topic then put(th, "target", v) end
    end})
    hear(th, c.temperature_state_topic, c.temperature_state_template, function(v) if tonumber(v) then put(th, "target", tonumber(v)) end end)
  end
  if c.mode_command_topic then
    local modes, options, own = c.modes or {"auto", "off", "cool", "heat", "dry", "fan_only"}, {}, {}
    local NAMES = {off = "Off", heat = "Heat", cool = "Cool", auto = "Automatic", heat_cool = "Heat or cool", dry = "Dry", fan_only = "Fan only"}
    for i, m in ipairs(modes) do options[i] = NAMES[m] or m own[options[i]] = m own[m] = options[i] end
    if #options == 0 then return end
    local write = writer(c, c.mode_command_topic, c.mode_command_template)
    declare(th, "mode", {part = "mode", alone = "Mode", type = "select", options = options, on_set = function(v)
      write(own[v])
      if not c.mode_state_topic then put(th, "mode", v) end
    end})
    hear(th, c.mode_state_topic, c.mode_state_template, function(v) if own[str(v)] and NAMES[v] then put(th, "mode", own[str(v)]) end end)
  end
  if c.action_topic then
    declare(th, "action", {part = "action", alone = "Now"})
    hear(th, c.action_topic, c.action_template, function(v) put(th, "action", title(str(v))) end)
  end
end

local function report()
  if ready and count == 0 and next(left_out) == nil then return kopplo.status("No device has announced itself yet") end
  if full then return kopplo.status("There is room for %s values. Choose devices by name in the settings", tostring(MAX_THINGS)) end
  kopplo.status()
end

local function availability(th, c)
  local list = type(c.availability) == "table" and c.availability or {}
  if #list == 0 and c.availability_topic then list = {{topic = c.availability_topic, value_template = c.availability_template, payload_available = c.payload_available, payload_not_available = c.payload_not_available}} end
  local states, mode = {}, c.availability_mode or "latest"
  for i, a in ipairs(list) do
    a = long(a, SHORT)
    topics(a, c["~"])
    hear(th, a.topic, a.value_template, function(v)
      v = str(v)
      if v == str(a.payload_available or "online") then states[i] = true elseif v == str(a.payload_not_available or "offline") then states[i] = false else return end
      local away = not states[i]
      if mode == "all" then for _, s in pairs(states) do away = away or not s end end
      if mode == "any" then for _, s in pairs(states) do away = away and not s end end
      if away == (th.away or false) then return end
      th.away = away
      if away then gone(th) else shown(th) end
    end)
  end
end

local function forget(id)
  local th = things[id]
  if not th then return end
  for topic, list in pairs(listeners) do
    for i = #list, 1, -1 do if list[i].owner == th then table.remove(list, i) end end
  end
  th.dead = true
end

-- One thing: a sensor, a switch...
local function describe(id, component, node, object, c, mark)
  if full and not things[id] then return end
  local old = things[id]
  if old and old.mark == mark and not old.dead then return end
  if not KINDS[component] or c.enabled_by_default == false or c.platform == "device_automation" then return end
  local d = type(c.device) == "table" and long(c.device, SHORT_DEVICE) or {}
  local own = d.identifiers or d.connections or node or object
  while type(own) == "table" do own = own[1] == nil and "" or own[#own] end
  own = str(own)
  local name = str(d.name ~= nil and d.name or title(node or object))
  if #only > 0 then
    local fits = false
    for _, word in ipairs(only) do fits = fits or name:lower():find(word, 1, true) ~= nil end
    if not fits then return end
  end
  if old then forget(id) gone(old) end
  local model = d.model and str(d.model) or nil
  if model and d.manufacturer then model = str(d.manufacturer) .. " " .. model end
  local th = {mark = mark, component = component, object = object, c = c, name = type(c.name) == "string" and c.name ~= "" and c.name or nil, slots = {}, known = old and old.known or {},
              device = {id = string.format("m%08x", sum(own)), name = name:sub(1, 60), model = model and model:sub(1, 60)}}
  things[id] = th
  local ok, why = pcall(function()
    if not pcall(reader, c.action_template) then c.action_topic, c.action_template = nil, nil end      -- only tells what it does right now
    for _, k in ipairs(TEMPLATES) do reader(c[k]) end   -- before anything is shown
    KINDS[component](th, c)
    availability(th, c)
  end)
  if ok then
    th.expires = tonumber(c.expire_after)
    left_out[id] = nil
    if next(th.slots) == nil then forget(id) if not old then things[id] = nil end end      -- no room for it
  else
    forget(id)
    gone(th)
    left_out[id] = true
    kopplo.log("left out", name, object, why)
  end
  th.c = nil
end

local function config(topic, payload)
  local parts = {}
  for p in topic:sub(#prefix + 2):gmatch("[^/]+") do parts[#parts + 1] = p end
  if parts[#parts] ~= "config" or #parts < 3 or #parts > 4 then return end
  local component, node, object = parts[1], #parts == 4 and parts[2] or nil, parts[#parts - 1]
  local mark = sum(payload)
  local seen = {}
  local c = payload ~= "" and kopplo.json_decode(payload)
  if type(c) == "table" then
    c = long(c, SHORT)
    if component == "device" then                       -- a whole device in one message
      local parts_of = type(c.components) == "table" and c.components or {}
      c.components, c.origin, c.o = nil, nil, nil
      for k, part in pairs(parts_of) do
        if type(part) == "table" then
          local x = {}
          for a, b in pairs(c) do x[a] = b end
          for a, b in pairs(long(part, SHORT)) do x[a] = b end
          topics(x, x["~"])
          seen[topic .. "#" .. k] = true
          if type(x.platform) == "string" then describe(topic .. "#" .. k, x.platform, object, tostring(k), x, mark) end
        end
      end
    else
      topics(c, c["~"])
      seen[topic] = true
      describe(topic, component, node, object, c, mark)
    end
  end
  for id, th in pairs(things) do                        -- taken away
    if not seen[id] and not th.dead and (id == topic or id:sub(1, #topic + 1) == topic .. "#") then forget(id) gone(th) end
  end
end

local function received(topic, payload)
  if topic:sub(1, #prefix + 1) == prefix .. "/" and topic:sub(-7) == "/config" then return config(topic, payload) end
  local list = listeners[topic]
  if not list then return end
  local decoded, json
  local m = {text = payload, json = function()
    if not decoded then decoded, json = true, kopplo.json_decode(payload) end
    return json
  end}
  for i = 1, #list do
    local ok, why = pcall(list[i].fn, m)
    if not ok then kopplo.log(topic, why) end
  end
end

-- ------------------------------------------------ the connection
local function failed(why)
  if link then kopplo.disconnect(link) link = nil end
  if waits then kopplo.cancel(waits) waits = nil end
  ready, failures = false, failures + 1
  if failures >= 2 then kopplo.status(why) end
  if failures == 2 then for _, th in pairs(things) do if not th.dead then gone(th) end end end
  kopplo.after(math.min(300, 5 * 2 ^ math.min(6, failures)), function() open() end)
end

local function message(kind, body)
  if kind >> 4 == 3 then
    if #body < 2 then error("damaged message", 0) end
    local topic, at = string.unpack(">s2", body)
    if kind & 6 > 0 then at = at + 2 end                -- its number; we ask for messages without one
    received(topic, body:sub(at))
  elseif kind >> 4 == 2 then
    local code = body:byte(2)
    if code ~= 0 then return failed((code == 4 or code == 5) and "The broker does not accept the username or the password" or "The broker refuses the connection") end
    if waits then kopplo.cancel(waits) waits = nil end
    ready = true
    kopplo.status()
    for _, th in pairs(things) do if not th.dead and not th.away then shown(th) end end
    to_ask = {prefix .. "/+/+/config", prefix .. "/+/+/+/config"}
    for topic in pairs(asked) do to_ask[#to_ask + 1] = topic end
    subscribe()
    -- As Home Assistant does: devices whose values the broker does not keep send them once more.
    kopplo.after(5, function() if ready then publish({}, prefix .. "/status", "online") end end)
    kopplo.after(30, function() if ready then failures = 0 report() end end)
  end
end

open = function()
  local parts, size = {}, 0                             -- what has come of the next message
  local skip = 0
  local username, password = kopplo.setting("username") or "", kopplo.setting("password") or ""
  link = kopplo.connect({host = kopplo.setting("address"), port = math.floor(kopplo.setting("port") or 1883)}, function(event, data)
    if event == "closed" then
      link = nil
      return failed(ready and "The connection to the broker was lost" or "No answer from the broker")
    end
    if event == "open" then
      waits = kopplo.after(15, function() waits = nil failed("No answer from the broker") end)
      local id = kopplo.kept("id")
      if not id then
        id = string.format("kopplo_%08x", math.random(0, 0xFFFFFFFF))
        kopplo.keep("id", id)
      end
      local flags = 2 | (username ~= "" and 128 | (password ~= "" and 64 or 0) or 0)
      heard = 0
      send(0x10, text("MQTT") .. "\4" .. string.char(flags) .. string.pack(">I2", 90) .. text(id) .. (username ~= "" and text(username) .. (password ~= "" and text(password) or "") or ""))
      return
    end
    heard = 0
    local mine = link
    if skip > 0 then
      local n = math.min(skip, #data)
      skip, data = skip - n, data:sub(n + 1)
    end
    parts[#parts + 1], size = data, size + #data
    if parts.need and size < parts.need then return end
    local all, at = table.concat(parts), 1
    parts, size = {}, 0
    while link == mine do
      local length, shift, p = 0, 0, at + 1
      local c = all:byte(p)
      while c do
        length, shift, p = length | (c & 127) << shift, shift + 7, p + 1
        if c < 128 then break end
        if shift > 21 then return failed("Unexpected answer from the broker") end
        c = all:byte(p)
      end
      if not c then break end
      if length > MAX_PACKET then                       -- not for a small hub: let it pass by
        local rest = p + length - #all - 1
        if rest > 0 then skip = rest return end
        at = p + length
      elseif #all < p + length - 1 then
        parts.need = p + length - at
        break
      else
        local ok, why = pcall(message, all:byte(at), all:sub(p, p + length - 1))
        if not ok then kopplo.log(why) end
        at = p + length
      end
    end
    if at <= #all then parts[1] = all:sub(at) size = #parts[1] end
  end)
end

kopplo.every(30, function()
  if not ready then return end
  heard = heard + 1
  if heard > 3 then return failed("No answer from the broker") end
  send(0xC0, "")
  local now = kopplo.now()
  for _, th in pairs(things) do
    if th.expires and now and not th.dead then
      for _, s in pairs(th.slots) do if s.at and s.last ~= nil and now - s.at > th.expires then s.last = nil kopplo.update(s.key, nil) end end
    end
  end
end)
open()
