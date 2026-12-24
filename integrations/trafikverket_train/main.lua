--@use departures
local key = trim(kopplo.setting("key"))
local function esc(s) return (tostring(s):gsub("[&<>'\"]", {["&"] = "&amp;", ["<"] = "&lt;", [">"] = "&gt;", ["'"] = "&apos;", ['"'] = "&quot;"})) end
local function query(what, filter, fields)
  local o = {}
  for f in fields:gmatch("%S+") do o[#o + 1] = "<INCLUDE>" .. f .. "</INCLUDE>" end
  return {url = "https://api.trafikinfo.trafikverket.se/v2/data.json", method = "POST", headers = {["Content-Type"] = "text/xml"}, body = "<REQUEST><LOGIN authenticationkey='" .. esc(key) .. "'/><QUERY " .. what .. "><FILTER>" .. filter .. "</FILTER>" .. table.concat(o) .. "</QUERY></REQUEST>"}
end
local places = {{trim(kopplo.setting("from"))}, {trim(kopplo.setting("to"))}}
local ask
ask = poll{who = "Trafikverket", denied = "Trafikverket refuses the key", request = function()
  for _, p in ipairs(places) do
    if not p.sign then return query("objecttype='TrainStation' namespace='rail.infrastructure' schemaversion='1.5'", "<OR><EQ name='AdvertisedLocationName' value='" .. esc(p[1]) .. "'/><EQ name='OfficialLocationName' value='" .. esc(p[1]) .. "'/></OR><EQ name='Advertised' value='true'/>", "AdvertisedLocationName LocationSignature") end
  end
  return query("objecttype='TrainAnnouncement' namespace='rail.trafficinfo' schemaversion='2.0' orderby='AdvertisedTimeAtLocation' limit='12'",
    "<EQ name='ActivityType' value='Avgang'/><EQ name='Advertised' value='true'/><EQ name='LocationSignature' value='" .. places[1].sign .. "'/><OR><EQ name='ViaToLocation.LocationName' value='" .. places[2].sign .. "'/><EQ name='ToLocation.LocationName' value='" .. places[2].sign .. "'/></OR>"
    .. "<GT name='AdvertisedTimeAtLocation' value='$dateadd(-00:30:00)'/><LT name='AdvertisedTimeAtLocation' value='$dateadd(0.12:00:00)'/>", "AdvertisedTimeAtLocation EstimatedTimeAtLocation TimeAtLocation Canceled Deviation OtherInformation ProductInformation TrackAtLocation AdvertisedTrainIdent")
end, use = function(d)
  local r = pick(d, "RESPONSE.RESULT.1")
  if type(r) ~= "table" then return "not understood" end
  if r.ERROR then return tostring(pick(r, "ERROR.MESSAGE") or "not understood") end
  for _, p in ipairs(places) do
    if not p.sign then
      local s = pick(r, "TrainStation.1")
      if type(s) ~= "table" then return "no station called " .. p[1] end
      p.sign, p.name = s.LocationSignature, s.AdvertisedLocationName
      kopplo.after(1, ask)
      return
    end
  end
  local list, told = {}, nil
  local function text(l)
    local o = {}
    for _, x in ipairs(type(l) == "table" and l or {}) do o[#o + 1] = type(x) == "table" and x.Description or tostring(x) end
    return table.concat(o, ". ")
  end
  local first, all = kopplo.now() + kopplo.setting("walk") * 60, type(r.TrainAnnouncement) == "table" and r.TrainAnnouncement or {}
  for _, x in ipairs(all) do
    local planned = epoch(x.AdvertisedTimeAtLocation)
    local at = epoch(x.EstimatedTimeAtLocation) or planned
    if not x.TimeAtLocation and at then
      list[#list + 1] = {at = at, planned = planned, line = text(x.ProductInformation):match("^[^.]*") .. " " .. tostring(x.AdvertisedTrainIdent or ""), to = places[2].name, platform = x.TrackAtLocation, cancelled = x.Canceled == true}
      if not told and at >= first then told = x end
    end
  end
  board(list, places[1].name)
  -- Also a cancelled train is told about, since it is the one you meant to take.
  show("cancelled", told and told.Canceled == true or false, {name = "The next planned train is cancelled", type = "binary_sensor", class = "problem"})
  local note = told and (text(told.Deviation) .. ". " .. text(told.OtherInformation)):gsub("^[. ]+", ""):gsub("[. ]+$", "") or ""
  show("note", note, {name = "What Trafikverket says", type = "sensor"})
end}
