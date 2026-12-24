-- Words from a machine turned into words for people, and lists to choose from.
-- said("SMART_HUMIDITY") and said("smartHumidity") give "Smart humidity".
local function said(s)
  s = tostring(s):gsub("(%l)(%u)", "%1 %2"):gsub("[_%.]+", " "):lower()
  return (s:gsub("^%l", string.upper))
end
-- choice({"LOW", "HIGH"}): a list to show, and a table from what is shown back to what the machine wants.
local function choice(list)
  local options, back = {}, {}
  for _, x in ipairs(list) do
    local t = said(x)
    if back[t] == nil then options[#options + 1], back[t] = t, x end
  end
  return options, back
end
