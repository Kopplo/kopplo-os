--@use xml
--@use time
local word = trim(option("word") or ""):lower()
local MONTH = {Jan = 1, Feb = 2, Mar = 3, Apr = 4, May = 5, Jun = 6, Jul = 7, Aug = 8, Sep = 9, Oct = 10, Nov = 11, Dec = 12}
local function when(s)
  if not s then return nil end
  local d, m, y, h, min = s:match("(%d+) (%a%a%a)%a* (%d%d%d%d) (%d+):(%d+)")
  if not d or not MONTH[m] then return epoch(s) end
  local t = epoch(("%s-%02d-%02dT%02d:%s:00Z"):format(y, MONTH[m], tonumber(d), tonumber(h), min))
  local sign, zh, zm = s:match("([+-])(%d%d)(%d%d)%s*$")
  if t and sign then t = t - (sign == "+" and 1 or -1) * (tonumber(zh) * 3600 + tonumber(zm) * 60) end
  return t
end
local function text(x, name)
  local s = tag(x, name)
  return s and trim((s:gsub("<!%[CDATA%[(.-)%]%]>", "%1"):gsub("<[^>]*>", "")))
end
poll{who = "The feed", ask = plain, url = trim(kopplo.setting("url")), max_body = 262144, use = function(d)
  local kind = d.s:find("<entry", 1, true) and "entry" or "item"
  if not d.s:find("<rss", 1, true) and not d.s:find("<feed", 1, true) and not d.s:find("<rdf:RDF", 1, true) then return "this is not a feed" end
  local n, best = 0, nil
  for x in each(d.s, kind) do
    local title = text(x, "title") or ""
    if word == "" or title:lower():find(word, 1, true) then
      n = n + 1
      local t = when(tag(x, "pubDate") or tag(x, "published") or tag(x, "updated") or tag(x, "dc:date"))
      if not best or (t and best.t and t > best.t) then best = {t = t, title = title, link = text(x, "link") or x:match('<link[^>]-href="([^"]+)"')} end
    end
    if n >= 200 then break end
  end
  best = best or {}
  show("title", best.title and best.title:sub(1, 250) or "None", {name = "Newest"})
  show("link", best.link and best.link:sub(1, 250), {name = "Link"})
  show("time", best.t, {name = "Written", class = "timestamp"})
  show("count", n, {name = "In the feed"})
end}
