-- A device with Modbus registers, as a table. Neighbours are read together; what a model lacks is left out by itself.
--   registers{who = "The inverter", unit = 1, gap = 8, most = 60, values = {
--     {"power", "Power", "W", "power", 32080, "i32"},                      key, name, unit, class, address, kind, factor
--     {"mode", "Mode", nil, nil, 100, "u16", map = {[0] = "Off", "On"}},   a text for each number
--     {"limit", "Limit", "A", "current", 200, "u16", 0.1, min = 6, max = 16, step = 1},      min and max: it can be changed
--     {"boost", "Boost", nil, nil, 201, "u16", on = 1, off = 0, write = true},                 a switch; without write only shown
--   }}
-- kind: u16 i16 u32 i32 u64 f32 f64 and s1 to s32 (a text of so many registers); with "l" at the end the low half comes first; "coil" and "bit".
-- after = function(v): called after each round with all the values, for sums. model = "A": only when the setting model says so.
-- For devices that forget: again = 30 writes the last order again so often, alive = {address, value} writes this along with it.
-- least = 6 with min = 0: what is less becomes 0. to = address when it is written elsewhere than read, single = true as one register. shift (for all): added to every address.
-- also for one value: input = true, unit, scale = function(raw), none = the number that means "no value", slow = true, bits = mask, device.
--@use contact
local function registers(t)
  local host, unit = trim(kopplo.setting("address")), math.tointeger(option("unit") or t.unit or 1)
  local port, rtu = math.tointeger(option("port") or t.port or 502), option("rtu")
  if rtu == nil then rtu = t.rtu end
  local h, p = host:match("^(.-):(%d+)$")
  if h then host, port = h, math.tointeger(tonumber(p)) end
  local SIZE = {u16 = 1, i16 = 1, u32 = 2, i32 = 2, f32 = 2, u64 = 4, f64 = 4, coil = 1, bit = 1}
  local line, busy, round, wait, blocks, last = contact(), false, 0, 0, {}, {}
  local function ask(v, more, done)
    more.host, more.port, more.unit, more.rtu = host, port, v.unit or unit, rtu
    more.timeout, more.settle, more.pause = t.timeout or 5, t.settle, t.pause
    if v.coil then more.bits = v.input and "input" or "coil" elseif not more.write then more.input = v.input end
    kopplo.modbus(more, done)
  end
  local function decode(v, d, at)
    if v.coil then
      local i = at - 1
      return d:byte(i // 8 + 1) >> (i % 8) & 1
    end
    at = (at - 1) * 2 + 1
    if v.text then
      local s = d:sub(at, at + v.size * 2 - 1):gsub("%z.*", "")
      s = trim(s)
      return s ~= "" and s or nil
    end
    local b = d:sub(at, at + v.size * 2 - 1)
    if v.low then
      local parts = {}
      for i = #b - 1, 1, -2 do parts[#parts + 1] = b:sub(i, i + 1) end
      b = table.concat(parts)
    end
    local x = string.unpack(v.format, b)
    if x == v.none or x ~= x then return nil end
    if v.bits then x = x & v.bits end
    return x
  end
  local read, blocks_of
  local function about(v)
    local a = {name = v[2], unit = v[3], class = v[4], device = v.device or t.device, type = v.type}
    local repeating
    local function write(list)
      local to = {start = (v.to or v.address), write = list, many = v.many or t.many}
      local function send(first)
        ask(v, {start = to.start, write = to.write, many = to.many}, function(res)
          if first and res.error then kopplo.log("The device did not accept the change", v[2], res.error) end
          if first then kopplo.after(1, function() read({v.block}, 1) end) end
        end)
        if v.alive then ask(v, {start = v.alive[1], write = {v.alive[2]}}, function() end) end
      end
      send(true)
      if repeating then kopplo.cancel(repeating) end
      if v.again then repeating = kopplo.every(v.again, send) end
    end
    local function encode(raw, real)
      if v.coil or v.size == 1 or v.single then return {raw & 0xFFFF} end
      local parts, b = {}, string.pack(v.format, real or raw)
      for i = 1, #b, 2 do parts[#parts + 1] = string.unpack(">I2", b, i) end
      if v.low then for i = 1, #parts // 2 do parts[i], parts[#parts + 1 - i] = parts[#parts + 1 - i], parts[i] end end
      return parts
    end
    if v.on then
      a.type = v.write and "switch" or "binary_sensor"
      if v.write then a.on_set = function(on) write(encode(on and v.on or v.off or 0)) end end
    elseif v.map then
      a.type = v.write and "select" or "sensor"
      if v.write then
        a.options = {}
        local numbers = {}
        for n in pairs(v.map) do numbers[#numbers + 1] = n end
        table.sort(numbers)
        for _, n in ipairs(numbers) do a.options[#a.options + 1] = v.map[n] end
        a.on_set = function(text) for n, x in pairs(v.map) do if x == text then return write(encode(n)) end end end
      end
    elseif v.min then
      a.type, a.min, a.max, a.step = "number", v.min, v.max, v.step or 1
      a.on_set = function(x)
        if v.least and x < v.least then x = 0 end
        local raw = v.raw and v.raw(x) or math.floor(x / v.factor + 0.5)
        write(encode(raw, v.kind:sub(1, 1) == "f" and x / v.factor))
      end
    end
    return a
  end
  local FORMAT = {u16 = ">I2", i16 = ">i2", u32 = ">I4", i32 = ">i4", u64 = ">I8", f64 = ">d", f32 = ">f"}
  local list = {}
  for i, v in ipairs(t.values) do if not v.model or v.model == option("model") then
    v.address, v.kind, v.factor = v[5] + (t.shift or 0), v[6] or "u16", v[7] or 1
    if v.kind:sub(-1) == "l" and v.kind ~= "coil" then v.low, v.kind = true, v.kind:sub(1, -2) end
    v.text = v.kind:match("^s%d+$") and true
    v.coil = v.kind == "coil" or v.kind == "bit"
    if v.kind == "bit" then v.input = true elseif v.input == nil then v.input = t.input end
    v.size = v.text and math.tointeger(tonumber(v.kind:sub(2))) or SIZE[v.kind]
    v.format, v.order = FORMAT[v.kind], i
    list[#list + 1] = v
  end end
  local function place(v) return (v.slow and 1 << 40 or 0) + (v.unit or unit) * (1 << 24) + (v.coil and 1 << 21 or 0) + (v.input and 1 << 20 or 0) + v.address end
  table.sort(list, function(a, b) local x, y = place(a), place(b) if x ~= y then return x < y end return a.order < b.order end)
  function blocks_of(all, gap)
    local out = {}
    for _, v in ipairs(all) do
      local b = out[#out]
      local last = b and b[#b]
      if not last or v.address - b.stop > gap or v.address + v.size - b.start > (t.most or 60) or (last.unit or unit) ~= (v.unit or unit) or last.input ~= v.input or last.coil ~= v.coil or last.slow ~= v.slow then
        b = {start = v.address, stop = v.address, slow = v.slow}
        out[#out + 1] = b
      end
      b[#b + 1], v.block = v, b
      b.stop = math.max(b.stop, v.address + v.size)
    end
    return out
  end
  blocks = blocks_of(list, t.gap or 8)
  local answered
  function read(which, i, done)
    local b = which[i]
    if not b then if done then done() end return end
    if b.gone or (done and b.slow and b.read and round % (t.slow or 20) ~= 1) then return read(which, i + 1, done) end
    ask(b[1], {start = b.start, count = b.stop - b.start}, function(res)
      if res.data and #res.data >= (b[1].coil and (b.stop - b.start + 7) // 8 or (b.stop - b.start) * 2) then
        answered, b.read = true, true
        for _, v in ipairs(b) do
          local x = decode(v, res.data, v.address - b.start + 1)
          if x ~= nil then
            if v.on then x = x == v.on or (v.on == true and x ~= 0)
            elseif v.map then x = v.map[x]
            elseif v.scale then x = v.scale(x)
            elseif not v.text then x = x * v.factor
              if x ~= math.floor(x) then x = tonumber(string.format("%.4f", x)) end
            end
          end
          last[v[1]] = x
          show(v[1], x, v.about or about(v))
        end
      elseif res.exception and res.exception <= 3 then      -- this model lacks some of them
        answered = true
        if #b > 1 then
          local parts = blocks_of(b, 0)
          if #parts == 1 then parts = {} for k, v in ipairs(b) do v.block = {v, start = v.address, stop = v.address + v.size, slow = v.slow} parts[k] = v.block end end
          for k, x in ipairs(blocks) do if x == b then table.remove(blocks, k) for n, y in ipairs(parts) do table.insert(blocks, k + n - 1, y) end break end end
          if done then return read(which, i, done) end
        else
          b.gone = true
        end
      elseif done then
        busy = false
        return line.failed(t.who .. " does not answer: %s", res.error or "damaged answer")
      end
      if t.pause then return kopplo.after(t.pause / 1000, function() read(which, i + 1, done) end) end
      read(which, i + 1, done)
    end)
  end
  local function poll()
    if busy then return end
    if wait > 0 then wait = wait - 1 return end
    busy, answered = true, false
    round = round + 1
    wait = line.rest()
    read(blocks, 1, function()
      busy = false
      if not answered then return line.failed(t.who .. " does not answer: %s", "no values") end
      line.ok()
      if t.after then t.after(last) end
    end)
  end
  kopplo.after(1, poll)
  kopplo.every(option("interval") or t.interval or 30, poll)
end
