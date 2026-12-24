--@use web
local url = trim(kopplo.setting("url")):gsub("/+$", "")
local KIND = {Temperatures = {"°C", "temperature"}, Load = {"%"}, Powers = {"W", "power"}, Fans = {"rpm"}}
poll{who = "The computer", url = url .. "/data.json", max_body = 262144, use = function(d)
  if type(d.Children) ~= "table" then return "not understood" end
  local n, seen = 0, {}
  local function walk(node, hardware, kind)
    for _, c in ipairs(type(node.Children) == "table" and node.Children or {}) do
      if KIND[node.Text] and c.Value and c.Value ~= "" then
        -- Numbers come as text in the way of the computer's language: "55,0 °C".
        local v = tonumber(((tostring(c.Value):match("%-?[%d.,]+") or ""):gsub(",", ".")))
        local k = ((hardware or "pc") .. "_" .. node.Text:sub(1, 1) .. "_" .. c.Text):lower():gsub("[^%w]+", "_"):gsub("_$", "")
        if #k > 32 then k = k:sub(-32):gsub("^[^_]*_", "") end
        k = k:gsub("^[^%a]+", "")
        if v and n < 80 and not seen[k] then
          n, seen[k] = n + 1, true
          show(k, v, {name = c.Text .. (node.Text == "Load" and " load" or ""), unit = KIND[node.Text][1], class = KIND[node.Text][2], device = {id = (hardware or "pc"):lower():gsub("[^%w]+", "_"):sub(1, 32), name = hardware or "Computer"}})
        end
      else walk(c, KIND[c.Text] and hardware or type(c.Children) == "table" and #c.Children > 0 and not ({Voltages = 1, Clocks = 1, Throughput = 1, Data = 1, Controls = 1, Levels = 1, Factors = 1, Currents = 1})[c.Text] and c.Text or hardware) end
    end
  end
  walk(d)
  if n == 0 then return "not understood" end
end}
