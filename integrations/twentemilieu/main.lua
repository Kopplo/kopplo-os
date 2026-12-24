--@use web
--@use time
local base, company, address = "https://twentemilieuapi.ximmio.com/api/", "8d97bb56-5afd-4cbc-a651-b4f7314264b4", nil
local BINS = {["0"] = {"rest", "Rest"}, ["1"] = {"organic", "Organic"}, ["2"] = {"paper", "Paper"}, ["6"] = {"tree", "Christmas tree"}, ["10"] = {"packages", "Packages"}}
local again
again = poll{who = "Twente Milieu", request = function()
  if not address then return {url = base .. "FetchAdress", json = {companyCode = company, postCode = trim(kopplo.setting("postcode")):gsub("%s", ""):upper(), houseNumber = trim(kopplo.setting("number")), houseLetter = trim(option("letter") or "")}} end
  return {url = base .. "GetCalendar", json = {companyCode = company, uniqueAddressID = address, startDate = stamp(kopplo.now()):sub(1, 10), endDate = stamp(kopplo.now() + 90 * 86400):sub(1, 10)}}
end, use = function(d)
  if type(d.dataList) ~= "table" then return "not understood" end
  if not address then
    address = pick(d, "dataList.1.UniqueId")
    if not address then return "the address is not found" end
    kopplo.after(2, again)
    return
  end
  local today, first = math.floor(kopplo.now() / 86400), nil
  for _, x in ipairs(d.dataList) do
    local bin, best = BINS[tostring(x.pickupType and math.floor(tonumber(x.pickupType) or -1))], nil
    for _, t in ipairs(type(x.pickupDates) == "table" and x.pickupDates or {}) do
      local e = epoch(t)
      if e and e // 86400 >= today and (not best or e < best) then best = e end
    end
    if bin and best then
      local days = math.floor(best / 86400) - today
      show(bin[1], days, {name = bin[2] .. ": days left", unit = "d", class = "duration"})
      show(bin[1] .. "_date", stamp(best):sub(1, 10), {name = bin[2] .. ": next day"})
      if not first or days < first.days then first = {days = days, name = bin[2]} end
    end
  end
  show("next", first and first.name or "None", {name = "Next bin"})
  show("next_days", first and first.days, {name = "Days to the next bin", unit = "d", class = "duration"})
  show("tomorrow", first ~= nil and first.days == 1, {name = "Put out a bin tonight", type = "binary_sensor"})
end}
