--@use contact
local net = trim(kopplo.setting("address")):match("^(%d+%.%d+%.%d+)%.%d+")
if not net then return kopplo.status("The address is not right") end
local any = false
for part in (kopplo.setting("devices") .. ","):gmatch("([^,]+),") do
  local name, mac = part:match("^%s*(.-)%s*=%s*([%x:%-]+)%s*$")
  mac = (mac or ""):gsub("[^%x]", "")
  if #mac == 12 then
    any = true
    show(key_of(mac), true, {name = name, type = "button", on_set = function()
      local bytes = mac:gsub("%x%x", function(x) return string.char(tonumber(x, 16)) end)
      local link
      link = kopplo.connect({host = net .. ".255", port = 9, udp = true}, function(event)
        if event ~= "open" then return end
        for i = 0, 2 do kopplo.after(i, function() kopplo.send(link, ("\xFF"):rep(6) .. bytes:rep(16), 0) end) end
        kopplo.after(3, function() kopplo.disconnect(link) end)
      end)
    end})
  else kopplo.status("Not understood: %s", part) end
end
if not any then kopplo.status("Write a name, = and the MAC address") end
