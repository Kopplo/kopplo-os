--@use web
local STATE = {[0] = "Offline", "Online", "Busy", "Away", "Snooze", "Wants to trade", "Wants to play"}
local ids = trim(kopplo.setting("players")):gsub("[^%d,]", "")
poll{who = "Steam", denied = "Steam refuses the key", url = "https://api.steampowered.com/ISteamUser/GetPlayerSummaries/v2/?key=" .. trim(kopplo.setting("key")):gsub("%W", "") .. "&steamids=" .. ids, use = function(d)
  local list = pick(d, "response.players")
  if type(list) ~= "table" then return "not understood" end
  if #list == 0 then return "nobody with these numbers was found" end
  for _, p in ipairs(list) do
    if p.steamid then
      local k = "p" .. p.steamid
      local dev = {id = k, name = p.personaname or p.steamid}
      show(k .. "_state", STATE[p.personastate] or "Unknown", {name = "State", device = dev})
      show(k .. "_game", p.gameextrainfo or "None", {name = "Plays", device = dev})
    end
  end
end}
