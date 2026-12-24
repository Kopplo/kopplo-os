--@use web
local host = "http://" .. trim(kopplo.setting("address"))
local again
local function send(name, value) order({url = host .. "/" .. name, headers = {["Content-Type"] = "application/x-www-form-urlencoded"}, body = "value=" .. value}, name, again) end
again = poll{who = "The light", url = host .. "/all", max_body = 32768, use = function(d)
  if type(d[1]) ~= "table" then return "not understood" end
  for _, f in ipairs(d) do
    if f.name == "power" then show("power", f.value == 1 or f.value == true, {name = "Light", type = "switch", on_set = function(on) send("power", on and 1 or 0) end})
    elseif f.name == "brightness" and type(f.value) == "number" then
      show("brightness", math.floor(f.value / 2.55 + 0.5), {name = "Brightness", type = "number", unit = "%", min = 1, max = 100, step = 1, on_set = function(v) send("brightness", math.max(1, math.floor(v * 2.55 + 0.5))) end})
    elseif f.name == "pattern" and type(f.options) == "table" and type(f.value) == "number" then
      show("pattern", f.options[math.floor(f.value) + 1], {name = "Pattern", type = "select", options = f.options, on_set = function(v)
        for i, o in ipairs(f.options) do if o == v then send("pattern", i - 1) end end
      end})
    end
  end
end}
