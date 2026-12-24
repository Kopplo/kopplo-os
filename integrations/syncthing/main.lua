--@use several
local url = trim(kopplo.setting("url")):gsub("/+$", "")
local head, folders, again = {["X-API-Key"] = trim(kopplo.setting("key"))}, nil, nil
local function enc(s) return (s:gsub("[^%w%-_.~]", function(c) return string.format("%%%02X", c:byte()) end)) end
again = poll{who = "Syncthing", denied = "Syncthing refuses the key", ask = several(request), request = function()
  if not folders then return {list = {{url = url .. "/rest/config/folders", headers = head}}} end
  local list = {{url = url .. "/rest/system/status", headers = head}}
  for i, f in ipairs(folders) do list[i + 1] = {url = url .. "/rest/db/status?folder=" .. enc(f.id), headers = head} end
  return {list = list}
end, use = function(d)
  if not folders then
    if #d[1] == 0 and next(d[1]) then return "not understood" end
    folders = {}
    for _, f in ipairs(d[1]) do if f.id and #folders < 12 then folders[#folders + 1] = {id = f.id, name = f.label ~= "" and f.label or f.id, paused = f.paused} end end
    return kopplo.after(1, again)
  end
  if not d[1].uptime then return "not understood" end
  show("uptime", math.floor(d[1].uptime / 3600), {name = "Running for", unit = "h", class = "duration"})
  for i, f in ipairs(folders) do
    local s, k, about = d[i + 1], "f" .. i .. "_", {id = "f" .. i, name = f.name}
    if s.state or f.paused then
      show(k .. "state", f.paused and "Paused" or tostring(s.state):gsub("^%l", string.upper):gsub("%-", " "), {name = "State", device = about})
      show_all(s, {{"needBytes", "left", "Left to fetch", "MB", "data_size", 1e-6}, {"globalBytes", "size", "Size", "GB", "data_size", 1e-9}, {"globalFiles", "files", "Files"}, {"errors", "errors", "Errors"}}, k, about)
    end
  end
end}
