--@use web
--@use time
local base, headers = "https://api.amber.com.au/v1/", {Authorization = "Bearer " .. trim(kopplo.setting("token"))}
local site
local NAMES = {general = {"price", "Electricity price"}, feedIn = {"price_sell", "Price for sold power"}, controlledLoad = {"price_controlled", "Price, controlled load"}}
local WORDS = {extremelyLow = "Extremely low", veryLow = "Very low", low = "Low", neutral = "Neutral", high = "High", spike = "Spike"}
local ask
ask = poll{who = "Amber", denied = "Amber refuses the token", max_body = 131072, request = function() return {url = base .. (site and "sites/" .. site .. "/prices/current?next=48&resolution=30" or "sites"), headers = headers, max_body = 131072} end, use = function(d)
  if not site then
    for _, s in ipairs(d) do if s.status == "active" and s.id then site = s.id break end end
    if not site then return "no active home in the account" end
    kopplo.after(1, ask)
    return
  end
  local series, any = {}, false
  for _, x in ipairs(d) do
    local n, a, b, p = NAMES[x.channelType], epoch(x.startTime), epoch(x.endTime), tonumber(x.perKwh)
    if n and a and b and p then
      p = p / 100
      if x.channelType == "feedIn" then p = -p end          -- Amber counts what you get as less than nothing
      p = tonumber(string.format("%.5f", p))
      series[n[1]] = series[n[1]] or {}
      table.insert(series[n[1]], {a // 60 * 60, b, p})
      if x.type == "CurrentInterval" then
        any = true
        show(n[1], p, {name = n[2], unit = "AUD/kWh", class = "monetary"})
        if x.channelType == "general" then
          show("renewable", tonumber(x.renewables), {name = "Renewable now", unit = "%"})
          show("level", WORDS[x.descriptor] or tostring(x.descriptor), {name = "Price level", type = "sensor"})
          show("spike", x.spikeStatus == "spike", {name = "Price spike", type = "binary_sensor", class = "problem"})
        end
      end
    end
  end
  if not any then return "not understood" end
  for k, l in pairs(series) do table.sort(l, function(a, b) return a[1] < b[1] end) kopplo.series(k, l) end
end}
