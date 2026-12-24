--@use web
local base, head = "http://" .. trim(kopplo.setting("address")) .. ":8080/rpc/", {name = "opend", pass = "opend"}
local kind, again, on
local API = {["SP-2W-EU"] = "Plug.GetData", ["P1-2W"] = "P1.JsonData", ["P1-2WR"] = "P1.JsonData", ["gl meter"] = "Meter.JsonData"}
again = poll{who = "The device", request = function() return {url = base .. (kind or "Sys.GetConfig"), headers = head} end, use = function(d)
  if not kind then
    local t = pick(d, "device.type") or d.type
    kind = API[t]
    if not kind then return t and "this model is not known: " .. t or "not understood" end
    kopplo.after(1, again)
    return
  end
  if kind == "P1.JsonData" then
    if not d.total_act_power then return "not understood" end
    show("grid", math.floor((d.total_act_power - (d.total_act_ret_power or 0)) * 1000 + 0.5), {name = "Power from the grid", unit = "W", class = "power"})
    show("bought", (d.total_act_energy_LT or 0) + (d.total_act_energy_NT or 0), {name = "Bought in total", unit = "kWh", class = "energy"})
    show("sold", (d.total_act_ret_energy_LT or 0) + (d.total_act_ret_energy_NT or 0), {name = "Sold in total", unit = "kWh", class = "energy"})
    if d.total_gas and d.total_gas > 0 then show("gas", d.total_gas, {name = "Gas", unit = "m³", class = "gas"}) end
    for i, p in ipairs{"a", "b", "c"} do
      show("voltage_" .. i, d[p .. "_voltage"], {name = "Voltage " .. i, unit = "V", class = "voltage"})
      show("current_" .. i, d[p .. "_current"], {name = "Current " .. i, unit = "A", class = "current"})
    end
    return
  end
  if d.voltage == nil then return "not understood" end
  d.power, d.current = d.power or d.activepower, d.current or d.electric_current
  d.bought, d.sold = d.positive_active_energy or d.total_act_energy, d.reverse_active_energy or d.total_act_ret_energy
  show_all(d, {{"power", "power", "Power", "W", "power"}, {"voltage", "voltage", "Voltage", "V", "voltage"}, {"current", "current", "Current", "A", "current"}, {"powerfactor", "factor", "Power factor"}, {"frequency", "frequency", "Frequency", "Hz", "frequency"},
    {"bought", "bought", "Used in total", "kWh", "energy"}, {"sold", "sold", "Sent back in total", "kWh", "energy"}})
  if kind == "Plug.GetData" then request({url = base .. "Plug.GetStatus", headers = head}, function(s)
    if s and s.switch_status then show("on", s.switch_status == "on", {name = "On", type = "switch", class = "outlet", on_set = function(v) order({url = base .. "Plug.SetStatus?config=%7B%22switch_status%22%3A%22" .. (v and "on" or "off") .. "%22%7D", method = "POST", headers = head}, "On", again) end}) end
  end) end
end}
