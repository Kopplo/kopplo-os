-- Shows values, and tells the owner when the device is away. Used by the other shared parts, too.
-- show(key, value, about): declares the value the first time there is one, so that a device only shows what it has.
-- about: {name=, unit=, class=, type=, device=, min=, max=, step=, options=, on_set=}
local shown = {}
local function show(key, value, about)
  if value == nil and not shown[key] then return end
  if not shown[key] then
    about.key = key
    kopplo.entity(about)
    shown[key] = true
  end
  kopplo.update(key, value)
end
-- One for each thing that is asked: ok() after an answer, failed(text, ...) after none. The third time in a row the
-- owner is told and the values are unavailable; `at_once` is for what does not pass by itself, such as a wrong password.
local troubles = {}
local function contact(keys)
  local c, fails = {}, 0
  local function tell()
    for _, t in ipairs(troubles) do if t.text then return kopplo.status(table.unpack(t.text)) end end
    kopplo.status()
  end
  troubles[#troubles + 1] = c
  function c.ok()
    fails = 0
    if c.text then c.text = nil tell() end
  end
  function c.failed(...)
    fails = fails + 1
    if fails < 3 and not c.at_once then return end
    c.text, c.at_once = {...}, nil
    tell()
    for key in pairs(keys or shown) do if shown[key] then kopplo.update(key, nil) end end
  end
  function c.now(...) c.at_once = true c.failed(...) end
  function c.count() return fails end
  -- How many rounds to leave out: a device that has been away for long is asked less often.
  function c.rest() return fails < 5 and 0 or math.min(fails // 5, 5) end
  return c
end
-- A setting that a package may lack.
local function option(key)
  local ok, v = pcall(kopplo.setting, key)
  if ok then return v end
end
local function trim(s) return (tostring(s or ""):gsub("^%s+", ""):gsub("%s+$", "")) end
-- A serial number or a name as a part of a key: small letters, digits and _, beginning with a letter.
local function key_of(s) return (tostring(s):lower():gsub("[^a-z0-9]+", "_"):gsub("^([^a-z])", "n%1")) end
