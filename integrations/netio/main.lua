--@use web
local host = "http://" .. trim(kopplo.setting("address"))
local user, again = trim(kopplo.setting("user") or ""), nil
local head = user ~= "" and {Authorization = "Basic " .. kopplo.base64(user .. ":" .. (kopplo.setting("password") or ""))} or nil
again = poll{who = "The NETIO", denied = "The NETIO refuses the login", url = host .. "/netio.json", headers = head, use = function(d)
  if type(d.Outputs) ~= "table" then return "not understood" end
  show_all(d, {{"GlobalMeasure.Voltage", "voltage", "Voltage", "V", "voltage"}, {"GlobalMeasure.TotalLoad", "power", "Power", "W", "power"}, {"GlobalMeasure.TotalEnergy", "energy", "Energy", "kWh", "energy", 0.001}, {"GlobalMeasure.TotalCurrent", "current", "Current", "A", "current", 0.001}})
  for _, x in ipairs(d.Outputs) do
    local id = math.floor(x.ID or 0)
    local k, about = "o" .. id .. "_", {id = "o" .. id, name = x.Name or "Output " .. id}
    show(k .. "on", x.State == 1, {name = "On", type = "switch", device = about, on_set = function(v) order({url = host .. "/netio.json", headers = head, json = {Outputs = {{ID = id, Action = v and 1 or 0}}}}, about.name, again) end})
    show(k .. "restart", true, {name = "Off and on again", type = "button", device = about, on_set = function() order({url = host .. "/netio.json", headers = head, json = {Outputs = {{ID = id, Action = 2}}}}, about.name, again) end})
    show_all(x, {{"Load", "power", "Power", "W", "power"}, {"Current", "current", "Current", "A", "current", 0.001}, {"Energy", "energy", "Energy", "kWh", "energy", 0.001}}, k, about)
  end
end}
