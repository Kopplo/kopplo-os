--@use xml
local host, port, path = trim(kopplo.setting("address")), math.floor(kopplo.setting("port")), kopplo.setting("path")
local WANTED = {"printer-make-and-model", "printer-state", "printer-state-reasons", "printer-up-time", "printer-impressions-completed", "marker-names", "marker-types", "marker-levels", "marker-low-levels"}
local function part(tag, name, value) return string.char(tag) .. string.pack(">s2s2", name, value) end
local question = {string.pack(">BBHIB", 2, 0, 11, 1, 1), part(0x47, "attributes-charset", "utf-8"), part(0x48, "attributes-natural-language", "en"), part(0x45, "printer-uri", "ipp://" .. host .. ":" .. port .. path)}
for i, w in ipairs(WANTED) do question[#question + 1] = part(0x44, i == 1 and "requested-attributes" or "", w) end
question = table.concat(question) .. "\3"
-- After eight bytes comes: a kind, the length of the name, the name, the length of the value, the value. Kinds below 16 begin a new group.
local function read(s)
  local d, at, name = {}, 9, nil
  while at <= #s do
    local tag = s:byte(at)
    at = at + 1
    if tag == 3 then break end
    if tag > 15 then
      local ok, n, v, to = pcall(string.unpack, ">s2s2", s, at)
      if not ok then return nil end
      at = to
      if n ~= "" then name = n d[n] = {} end
      if name then
        if (tag == 0x21 or tag == 0x23) and #v == 4 then v = string.unpack(">i4", v) end
        d[name][#d[name] + 1] = v
      end
    end
  end
  return d
end
local STATE = {[3] = "Ready", [4] = "Printing", [5] = "Stopped"}
poll{who = "The printer", ask = plain, request = function() return {url = "http://" .. host .. ":" .. port .. path, method = "POST", headers = {["Content-Type"] = "application/ipp"}, body = question} end, use = function(x)
  local d = #x.s > 8 and read(x.s)
  if not d or not d["printer-state"] then return "not understood" end
  local function first(k) return d[k] and d[k][1] end
  show("state", STATE[first("printer-state")] or "Unknown", {name = "State"})
  local why = {}
  for _, r in ipairs(d["printer-state-reasons"] or {}) do
    r = tostring(r)
    if r ~= "none" then why[#why + 1] = (r:gsub("%-report$", ""):gsub("%-warning$", ""):gsub("%-error$", ""):gsub("%-", " ")) end
  end
  show("reason", #why > 0 and table.concat(why, ", "):sub(1, 120) or "None", {name = "What is wrong"})
  show("model", first("printer-make-and-model"), {name = "Model"})
  show("pages", first("printer-impressions-completed"), {name = "Pages printed"})
  local names, seen = d["marker-names"] or {}, {}
  for i, level in ipairs(d["marker-levels"] or {}) do
    -- Below zero: the printer does not know how much is left.
    local name = tostring(names[i] or "Ink " .. i):sub(1, 40)
    local k = ("ink_" .. name:lower():gsub("[^%w]+", "_"):gsub("_$", "")):sub(1, 28)
    if seen[k] then k = k .. "_" .. i end
    seen[k] = true
    if type(level) == "number" and level >= 0 and level <= 100 then show(k, level, {name = name, unit = "%"}) else show(k, nil, {}) end
  end
end}
