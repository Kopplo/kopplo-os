--@use session
local host = "https://" .. trim(kopplo.setting("address"))
local ask = session{sign_in = function() return {url = host .. "/api/login/Basic", own_certificate = true, json = {username = "customer", password = kopplo.setting("password"), email = "", force_sm_off = false}} end, use = function(d) return d.token, 43200 end}
local function local_ask(r, done) r.own_certificate = true ask(r, done) end
local denied, GRID = "The Powerwall refuses the password", {SystemGridConnected = true, SystemIslandedActive = false, SystemTransitionToGrid = false, SystemTransitionToIsland = false}
poll{who = "The Powerwall", denied = denied, ask = local_ask, url = host .. "/api/meters/aggregates", keys = {battery_power = true, home = true, solar = true, grid = true, charged = true, discharged = true, bought = true, sold = true, solar_energy = true, home_energy = true}, use = function(d)
  if type(d.site) ~= "table" then return "not understood" end
  show_all(d, {{"battery.instant_power", "battery_power", "Battery power, plus is discharging", "W", "power"}, {"load.instant_power", "home", "Power used at home", "W", "power"}, {"solar.instant_power", "solar", "Solar power", "W", "power"}, {"site.instant_power", "grid", "Grid, plus is buying", "W", "power"},
    {"battery.energy_imported", "charged", "Charged in total", "kWh", "energy", 0.001}, {"battery.energy_exported", "discharged", "Discharged in total", "kWh", "energy", 0.001}, {"site.energy_imported", "bought", "Energy from the grid", "kWh", "energy", 0.001}, {"site.energy_exported", "sold", "Energy to the grid", "kWh", "energy", 0.001}, {"solar.energy_exported", "solar_energy", "Solar energy in total", "kWh", "energy", 0.001}, {"load.energy_imported", "home_energy", "Energy used at home", "kWh", "energy", 0.001}})
end}
poll{who = "The Powerwall", denied = denied, ask = local_ask, url = host .. "/api/system_status/soe", first = 3, every = 60, keys = {battery = true}, use = function(d)
  if not tonumber(d.percentage) then return "not understood" end
  -- As Tesla's app counts: the last five percent are kept.
  show("battery", math.max(0, (d.percentage - 5) / 0.95 // 1), {name = "Battery", unit = "%", class = "battery"})
end}
poll{who = "The Powerwall", denied = denied, ask = local_ask, url = host .. "/api/system_status/grid_status", first = 5, keys = {grid_there = true}, use = function(d)
  if d.grid_status == nil then return "not understood" end
  show("grid_there", GRID[d.grid_status], {name = "The grid is there", type = "binary_sensor", class = "power"})
end}
