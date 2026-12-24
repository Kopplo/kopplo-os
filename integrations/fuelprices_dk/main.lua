--@use web
local ids = {}
for id in kopplo.setting("stations"):gmatch("%d+") do ids[#ids + 1] = id end
poll{who = "fuelprices.dk", denied = "fuelprices.dk refuses the key", url = "https://fuelprices.dk/api/v1/stations/bulk?station_ids=" .. table.concat(ids, ","), headers = {["X-API-KEY"] = trim(kopplo.setting("key"))}, use = function(d)
  local n = 0
  for _, s in ipairs(d) do
    if type(s.station) == "table" and type(s.prices) == "table" then
      n = n + 1
      local k = "s" .. math.floor(s.station.id)
      local about = {id = k, name = (pick(s, "company.company") or "") .. " " .. (s.station.name or "")}
      for fuel, price in pairs(s.prices) do
        if tonumber(price) then show(k .. "_" .. key_of(fuel), tonumber(price), {name = fuel, unit = "DKK/" .. ((pick(s, "price_units") or {})[fuel] == "kr/kWh" and "kWh" or "L"), class = "monetary", device = about}) end
      end
    end
  end
  if n == 0 then return "not understood" end
end}
