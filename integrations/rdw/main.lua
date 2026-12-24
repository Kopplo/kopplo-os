--@use web
--@use time
local plate = trim(kopplo.setting("plate")):upper():gsub("[^%w]", "")
poll{who = "RDW", every = 43200, url = "https://opendata.rdw.nl/resource/m9d7-ebf2.json?kenteken=" .. plate, use = function(d)
  local x = d[1]
  if type(x) ~= "table" then return "no such number plate" end
  local word = {Ja = true, Nee = false}
  show("model", (x.merk or "") .. " " .. (x.handelsbenaming or ""), {name = "Car", type = "sensor"})
  local y, m, day = tostring(x.vervaldatum_apk or ""):match("^(%d%d%d%d)(%d%d)(%d%d)$")
  if y then
    show("apk", y .. "-" .. m .. "-" .. day, {name = "APK valid until", type = "sensor"})
    show("apk_days", (epoch(y .. "-" .. m .. "-" .. day .. "T00:00:00") - kopplo.now()) // 86400 + 1, {name = "Days until the APK is due", unit = "d", class = "duration"})
  end
  show("insured", word[x.wam_verzekerd], {name = "Insured", type = "binary_sensor"})
  show("recall", word[x.openstaande_terugroepactie_indicator], {name = "Open recall", type = "binary_sensor", class = "problem"})
end}
