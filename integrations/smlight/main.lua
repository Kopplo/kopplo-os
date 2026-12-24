--@use web
local base, head, again = "http://" .. trim(kopplo.setting("address")), nil, nil
if trim(option("user") or "") ~= "" then head = {Authorization = "Basic " .. kopplo.base64(trim(option("user")) .. ":" .. (option("password") or ""))} end
again = poll{who = "The adapter", url = base .. "/ha_sensors", headers = head, use = function(d)
  local s = type(d.Sensors) == "table" and d.Sensors or d
  if s.esp32_temp == nil then return "not understood" end
  show_all(s, {{"esp32_temp", "temperature", "Temperature", "°C", "temperature"}, {"zb_temp", "zigbee", "Temperature of the Zigbee chip", "°C", "temperature"}, {"zb_temp2", "zigbee_2", "Temperature of the second chip", "°C", "temperature"}, {"ram_usage", "memory", "Memory used", "kB", "data_size"}, {"fs_used", "storage", "Storage used", "kB", "data_size"}, {"uptime", "uptime", "Running for", "h", "duration", 1 / 3600}, {"socket_uptime", "socket", "Connected to the program for", "h", "duration", 1 / 3600},
    {"ethernet", "cable", "Cable", nil, "connectivity", type = "binary_sensor"}, {"wifi_connected", "wifi", "Wi-Fi", nil, "connectivity", type = "binary_sensor"}, {"vpn_status", "vpn", "VPN", nil, "connectivity", type = "binary_sensor"}})
  show("in_use", (tonumber(s.socket_uptime) or 0) > 0, {name = "Used by a program", type = "binary_sensor", class = "connectivity"})
  for _, b in ipairs{{"restart", "Restart", 3}, {"restart_zigbee", "Restart the Zigbee chip", 1}} do
    show(b[1], true, {name = b[2], type = "button", class = "restart", on_set = function() order({url = base .. "/api2?action=4&cmd=" .. b[3], headers = head}, b[2], again) end})
  end
end}
