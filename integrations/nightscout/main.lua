--@use web
--@use time
local url = trim(kopplo.setting("url")):gsub("/+$", "")
local token, mmol = trim(option("token") or ""), option("unit") ~= "mg/dL"
local WAY = {TripleUp = "Rising very quickly", DoubleUp = "Rising quickly", SingleUp = "Rising", FortyFiveUp = "Rising slightly", Flat = "Steady", FortyFiveDown = "Falling slightly", SingleDown = "Falling", DoubleDown = "Falling quickly", TripleDown = "Falling very quickly"}
local function say(v) return v and (mmol and math.floor(v / 18.018 * 10 + 0.5) / 10 or math.floor(v + 0.5)) end
poll{who = "Nightscout", denied = "Nightscout wants a token", url = url .. "/api/v1/entries/sgv.json?count=2" .. (token ~= "" and "&token=" .. token or ""), headers = {Accept = "application/json"}, use = function(d)
  if d[1] == nil then return next(d) and "not understood" or "no readings" end
  local x, unit = d[1], mmol and "mmol/L" or "mg/dL"
  if type(x.sgv) ~= "number" then return "not understood" end
  show("sugar", say(x.sgv), {name = "Blood sugar", unit = unit, class = "blood_glucose_concentration"})
  local change = x.delta or (d[2] and type(d[2].sgv) == "number" and x.sgv - d[2].sgv)
  show("change", say(change or nil), {name = "Change", unit = unit})
  show("way", WAY[x.direction] or "Unknown", {name = "Heading"})
  local t = x.date and math.floor(x.date / 1000)
  show("time", t, {name = "Measured", class = "timestamp"})
  show("age", t and kopplo.now() > 1600000000 and math.max(0, (kopplo.now() - t) // 60), {name = "Age of the reading", unit = "min", class = "duration"})
end}
