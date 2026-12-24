--@use several
local repo = trim(kopplo.setting("repository")):gsub("^https?://github%.com/", ""):gsub("[^%w%-_./]", ""):gsub("/+$", "")
local head, key = {Accept = "application/vnd.github+json"}, trim(option("key") or "")
if key ~= "" then head.Authorization = "Bearer " .. key end
local function ask(path) return {url = "https://api.github.com/repos/" .. repo .. path, headers = head, max_body = 262144} end
poll{who = "GitHub", denied = "GitHub refuses the token, or was asked too often", ask = several(request), request = function() return {list = {ask(""), ask("/releases/latest"), ask("/commits?per_page=1"), {url = "https://api.github.com/search/issues?per_page=1&q=type:pr+state:open+repo:" .. repo, headers = head}}} end, use = function(d)
  local r = d[1]
  if not r.full_name then return "not understood" end
  show("version", d[2].tag_name, {name = "Newest version"})
  show("commit", pick(d[3][1], "commit.message") and d[3][1].commit.message:match("^[^\n]*"):sub(1, 120), {name = "Newest change"})
  show("stars", r.stargazers_count, {name = "Stars"})
  local pulls = d[4].total_count
  show("pulls", pulls, {name = "Open pull requests"})
  show("issues", r.open_issues_count and r.open_issues_count - (pulls or 0), {name = pulls and "Open issues" or "Open issues and pull requests"})
  show("forks", r.forks_count, {name = "Forks"})
  show("watchers", r.subscribers_count, {name = "Watchers"})
end}
