--@use web
local host = "http://" .. trim(kopplo.setting("address"))
local head, again = {TOKEN = trim(kopplo.setting("token"))}, nil
local function set(name, value, what) order({url = host .. "/json", headers = head, json = {version = "0.1", data = {type = "set", name = name, value = value}}}, what, again) end
again = poll{who = "The Tailwind", denied = "The Tailwind refuses the key", request = function() return {url = host .. "/json", headers = head, json = {version = "0.1", data = {type = "get", name = "dev_st"}}} end, use = function(d)
  if d.result ~= "OK" then return tostring(d.info or "not understood") end
  for i = 1, 3 do
    local x = pick(d, "data.door" .. i)
    if x then
      local k, about = "door" .. i .. "_", {id = "door" .. i, name = "Door " .. i}
      show(k .. "open", x.status == "open", {name = "Open", type = "switch", class = "garage_door", device = about, on_set = function(v)
        if v and not option("allow_open") then kopplo.log("Opening is not allowed in the settings of this integration") return again() end
        set("door_op", {door_idx = x.index, cmd = v and "open" or "close"}, "Door " .. i)
      end})
      show(k .. "locked_out", x.lockup == 1, {name = "Locked out", type = "binary_sensor", class = "problem", device = about})
    end
  end
  show("led", d.led_brightness, {name = "Status light", unit = "%", type = "number", min = 0, max = 100, step = 1, on_set = function(v) set("status_led", {brightness = math.floor(v)}, "Status light") end})
  show("night", d.night_mode_en == 1, {name = "Night mode", type = "binary_sensor"})
end}
