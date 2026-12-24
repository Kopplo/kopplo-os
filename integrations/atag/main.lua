--@use web
local host = "http://" .. trim(kopplo.setting("address")) .. ":10000/"
-- The thermostat knows its users by such a number. The hub always gives the same one.
local ME = "4B-4F-50-50-4C-4F"
local account, paired, again = {user_account = "", mac_address = ME}, false, nil
local MODES = {"Manual", "Automatic", "Vacation", "Extend", "Fireplace"}
local function number(list, text) for i, v in ipairs(list) do if v == text then return i end end end
local function change(control, name) order({url = host .. "update", json = {update_message = {seqnr = 0, account_auth = account, control = control, configuration = kopplo.json_decode('{}')}}}, name, again) end
local function pair()
  request({url = host .. "pair", json = {pair_message = {seqnr = 0, account_auth = account, accounts = {entries = {{user_account = "", mac_address = ME, device_name = "Kopplo", account_type = 0}}}}}}, function(d)
    if pick(d or {}, "pair_reply.acc_status") == 2 then paired = true kopplo.after(2, again) end
  end)
end
again = poll{who = "The Atag One", request = function() return {url = host .. "retrieve", json = {retrieve_message = {seqnr = 0, account_auth = account, info = 71}}} end, use = function(d)
  local x = d.retrieve_reply
  if type(x) ~= "table" then return "not understood" end
  if x.acc_status and x.acc_status ~= 2 then
    if not paired then pair() end
    return "press Yes on the thermostat to let the hub in"
  end
  local r, c, f = x.report or {}, x.control or {}, x.configuration or {}
  show_all(r, {{"room_temp", "room", "Room temperature", "°C", "temperature"}, {"outside_temp", "outside", "Outside temperature", "°C", "temperature"}, {"tout_avg", "outside_mean", "Outside, mean", "°C", "temperature"}, {"dhw_water_temp", "hot_water", "Hot water", "°C", "temperature"},
    {"ch_water_temp", "flow", "Flow temperature", "°C", "temperature"}, {"ch_return_temp", "return_temp", "Return temperature", "°C", "temperature"}, {"ch_water_pres", "pressure", "Water pressure", "bar", "pressure"}, {"burning_hours", "hours", "Burning hours", "h", "duration"}, {"details.rel_mod_level", "flame", "Flame", "%"}})
  local s = math.floor(tonumber(r.boiler_status) or 0)
  show("burner", s & 8 == 8, {name = "Burner", type = "binary_sensor", class = "running"})
  show("heating", s & 2 == 2, {name = "Heating", type = "binary_sensor", class = "running"})
  show("tapping", s & 4 == 4, {name = "Making hot water", type = "binary_sensor", class = "running"})
  show("target", c.ch_mode_temp, {name = "Wanted temperature", unit = "°C", class = "temperature", type = "number", min = 4, max = 27, step = 0.5, on_set = function(v) change({ch_mode_temp = v}, "Wanted temperature") end})
  show("mode", MODES[c.ch_mode], {name = "Mode", type = "select", options = {"Manual", "Automatic", "Extend", "Fireplace"}, on_set = function(v) change({ch_mode = number(MODES, v)}, "Mode") end})
  show("control", c.ch_control_mode == 0 and "Weather" or "Room", {name = "Controlled by"})
  show("water_target", c.dhw_temp_setp, {name = "Wanted hot water", unit = "°C", class = "temperature", type = "number", min = tonumber(f.dhw_min_set) or 40, max = tonumber(f.dhw_max_set) or 65, step = 1, on_set = function(v) change({dhw_temp_setp = math.floor(v)}, "Wanted hot water") end})
end}
