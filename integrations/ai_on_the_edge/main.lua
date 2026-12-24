--@use web
local host = "http://" .. trim(kopplo.setting("address"))
local kind = kopplo.setting("kind")
local unit, class = kind == "electricity" and "kWh" or "m³", kind == "electricity" and "energy" or kind
poll{who = "The camera", url = host .. "/json", use = function(d)
  local any
  for name, x in pairs(d) do
    if type(x) == "table" and x.value ~= nil then
      any = true
      local k, more = key_of(name), name ~= "main" and " (" .. name .. ")" or ""
      show(k, tonumber(x.value), {name = "Meter reading" .. more, unit = unit, class = class})
      show(k .. "_rate", tonumber(x.rate), {name = "Change per minute" .. more, unit = unit .. "/min"})
      show(k .. "_well", tostring(x.error or ""):lower():find("^no error") ~= nil or x.error == "", {name = "Read well" .. more, type = "binary_sensor"})
    end
  end
  if not any then return "not understood" end
end}
