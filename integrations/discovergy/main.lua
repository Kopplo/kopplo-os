--@use web
local headers = {Authorization = "Basic " .. kopplo.base64(trim(kopplo.setting("user")) .. ":" .. kopplo.setting("password"))}
local base, known = "https://api.inexogy.com/public/v1/", {}
local GAS = {{"volume", "gas", "Gas", "m³", "gas", 1e-10}, {"energy", "gas_energy", "Energy of the gas", "kWh", "energy", 1e-10}}
local POWER = {{"power", "power", "Power, plus is buying", "W", "power", 0.001}, {"energy", "energy", "Energy from the grid", "kWh", "energy", 1e-10}, {"energyOut", "energy_out", "Energy to the grid", "kWh", "energy", 1e-10}}
for i = 1, 3 do POWER[#POWER + 1] = {"power" .. i, "power_l" .. i, "Power L" .. i, "W", "power", 0.001} POWER[#POWER + 1] = {"voltage" .. i, "voltage_l" .. i, "Voltage L" .. i, "V", "voltage", 0.001} end
local function meter(x, n)
  local k = key_of("m" .. tostring(x.serialNumber or x.meterId):sub(-6)) .. "_"
  local about = {id = k:sub(1, -2), name = x.measurementType == "GAS" and "Gas meter" or "Electricity meter", model = x.type}
  poll{who = "inexogy", denied = "inexogy refuses the login", first = 2 + n * 2, url = base .. "last_reading?meterId=" .. x.meterId, headers = headers, use = function(d)
    if type(d.values) ~= "table" then return "not understood" end
    show_all(d.values, x.measurementType == "GAS" and GAS or POWER, k, about)
  end}
end
poll{who = "inexogy", denied = "inexogy refuses the login", every = 3600, keys = {}, url = base .. "meters", headers = headers, use = function(d)
  local n = 0
  for _, x in ipairs(d) do if type(x) == "table" and x.meterId and x.type ~= "RLM" and not known[x.meterId] then known[x.meterId], n = true, n + 1 meter(x, n) end end
end}
