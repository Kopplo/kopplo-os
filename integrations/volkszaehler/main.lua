--@use web
local host = "http://" .. trim(kopplo.setting("address"))
local n = 0
for name, uuid in kopplo.setting("channels"):gmatch("([^,=]+)=%s*([%x%-]+)") do
  n = n + 1
  local k = key_of(trim(name))
  if n <= 12 then
    poll{who = "Volkszähler", first = n, url = host .. "/middleware.php/data/" .. uuid .. ".json?from=1%20day%20ago&tuples=60", use = function(d)
      local x = d.data
      if type(x) ~= "table" then return tostring(pick(d, "exception.message") or "not understood") end
      local last = type(x.tuples) == "table" and x.tuples[#x.tuples]
      show(k, last and tonumber(last[2]), {name = trim(name), unit = "W", class = "power"})
      show(k .. "_day", tonumber(x.consumption) and tonumber(string.format("%.3f", x.consumption / 1000)), {name = trim(name) .. ", the last 24 hours", unit = "kWh", class = "energy"})
      show(k .. "_highest", tonumber(pick(x, "max.2")), {name = trim(name) .. ", highest", unit = "W", class = "power"})
    end}
  end
end
if n == 0 then kopplo.status("Write each channel as name=UUID") end
