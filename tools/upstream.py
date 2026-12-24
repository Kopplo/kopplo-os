#!/usr/bin/env python3
"""What has changed in the Home Assistant integrations that ours were compared with.

  upstream.py                      writes a list for GitHub, or nothing when all is as it was
  upstream.py --seen ID [ID ...]   after you have read the changes and updated ours: notes in its README that it was compared with today's version

Every README says "Compared with". A workflow runs this once a week and keeps the list in one issue.
Set GH_TOKEN, or GitHub answers only 60 questions an hour.
"""
import argparse, collections, json, os, pathlib, re, urllib.error, urllib.parse, urllib.request

ROOT = pathlib.Path(__file__).resolve().parent.parent
CORE = "home-assistant/core"
LINE = re.compile(r"^\*\*Compared with:\*\* .+?  $", re.M)
# Files that say nothing about how the device is spoken to.
QUIET = ("strings.json", "icons.json", "quality_scale.yaml", "diagnostics.py", "translations", "brand", "conditions.yaml", "triggers.yaml")

def ask(path):
    head = {"Accept": "application/vnd.github+json", "User-Agent": "kopplo-os"}
    if os.environ.get("GH_TOKEN"): head["Authorization"] = "Bearer " + os.environ["GH_TOKEN"]
    with urllib.request.urlopen(urllib.request.Request("https://api.github.com/" + path, headers=head), timeout=30) as r: return json.load(r)

def tree(ref, folder):
    return {x["path"]: x["sha"] for x in ask(f"repos/{CORE}/git/trees/{ref}:{urllib.parse.quote(folder, safe='')}")["tree"]}

def followed():
    for kind in ("integrations", "addons"):
        for file in sorted((ROOT / kind).glob("*/README.md")):
            head = file.read_text("utf-8").split("\n## ")[0]
            core = re.search(r"home-assistant\.io/integrations/(\w+)", head)
            other = re.search(r"\]\(https://github\.com/([\w.-]+/[\w.-]+)\)", head)
            version = re.search(r"\*\*Compared with:\*\* Home Assistant ([\d.]+)", head)
            commit = re.search(r"\*\*Compared with:\*\* .*\(`(\w+)`\)", head)
            if core and version: yield file.parent.name, file, "core", core[1], version[1]
            elif other and commit: yield file.parent.name, file, "other", other[1], commit[1]

def changes():
    newest = ask(f"repos/{CORE}/releases/latest")["tag_name"]
    folders, lines, problems = {}, collections.OrderedDict(core=[], other=[]), []
    at = lambda ref: folders.setdefault(ref, tree(ref, "homeassistant/components"))
    asked = {}
    for id, _, kind, name, seen in followed():
        try:
            if kind == "core":
                if at(seen).get(name) == at(newest).get(name): continue
                if name not in at(newest):
                    lines["core"].append(f"- [ ] **{id}**: `{name}` is no longer in Home Assistant {newest}")
                    continue
                if (name, seen) not in asked:
                    old, new = (tree(ref, "homeassistant/components/" + name) for ref in (seen, newest))
                    asked[name, seen] = sorted(f for f in old.keys() | new.keys() if old.get(f) != new.get(f) and f not in QUIET)
                if files := asked[name, seen]:
                    lines["core"].append(f"- [ ] **{id}**: [{name}](https://github.com/{CORE}/commits/{newest}/homeassistant/components/{name}), compared with {seen}. Changed: {', '.join(files[:8])}{' and more' if len(files) > 8 else ''}")
            else:
                if name not in asked: asked[name] = ask(f"repos/{name}/commits?per_page=1")[0]["sha"]
                if not asked[name].startswith(seen): lines["other"].append(f"- [ ] **{id}**: [{name}](https://github.com/{name}/compare/{seen}...{asked[name][:7]})")
        except (urllib.error.URLError, KeyError, IndexError) as e: problems.append(f"- {id}: {name} could not be read ({e})")
    if not any(lines.values()) and not problems: return ""
    text = [f"The integrations below have changed in Home Assistant since ours were compared with them. The newest version is {newest}.",
            "Look at the changes, update ours when it matters (new values, a changed address, a fault that was fixed), and run `python3 tools/upstream.py --seen ID`. The list is made again every Monday."]
    for kind, title in (("core", "In Home Assistant itself"), ("other", "From the community")):
        if lines[kind]: text += ["", f"## {title}", "", *lines[kind]]
    if problems: text += ["", "## Could not be read", "", *problems]
    return "\n".join(text)[:60000] + "\n"

def seen(ids):
    all = {id: rest for id, *rest in followed()}
    for id in ids:
        file, kind, name, _ = all[id]
        if kind == "core": line = f"**Compared with:** Home Assistant {ask(f'repos/{CORE}/releases/latest')['tag_name']}  "
        else:
            try: version = "version " + ask(f"repos/{name}/releases/latest")["tag_name"].lstrip("v")
            except urllib.error.HTTPError: version = "the newest version"
            line = f"**Compared with:** {version} (`{ask(f'repos/{name}/commits?per_page=1')[0]['sha'][:7]}`)  "
        file.write_text(LINE.sub(lambda _: line, file.read_text("utf-8"), 1), "utf-8")
        print(id, line)

if __name__ == "__main__":
    a = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    a.add_argument("--seen", nargs="+", metavar="ID")
    a = a.parse_args()
    if a.seen: seen(a.seen)
    else: print(changes(), end="")
