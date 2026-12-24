#!/usr/bin/env python3
"""The documentation of the packages, and the website.

  docs.py                          writes docs/integrations.md from the manifests and READMEs
  docs.py --check                  only checks that every package is documented and the list is up to date
  docs.py --values FILE            also writes "What you get" in the READMEs, or checks it. The file comes from
                                   VALUES=FILE ./build-tests/kopplo_tests package, and tells what each package shows
  docs.py --site FOLDER [--values FILE]
                                   the website, as plain files. Needs "pip install markdown"
"""
import argparse, collections, html, json, pathlib, re, shutil, sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
REPO = "https://github.com/Kopplo/kopplo-os"
CATEGORIES = {"heating": "Heat pumps and heating", "ventilation": "Ventilation", "climate": "Air conditioning and indoor air", "solar_battery": "Solar and batteries",
              "charging": "Car chargers", "car": "Cars and fuel", "energy_price": "Electricity prices", "meter": "Meters", "energy": "Energy", "weather": "Weather and air",
              "light": "Lights", "home": "Plugs, sensors and bridges", "appliance": "Appliances and printers", "water": "Water", "garden": "Garden and pool", "security": "Locks and alarms",
              "media": "Music and TV", "network": "Network and computers", "calendar": "Calendars and lists", "travel": "Travel", "notification": "Messages", "helper": "Helpers", "other": "Other"}
WAYS = {"home": "At home", "internet": "Internet", "both": "At home and internet"}
DOCS = {"start": "Get started", "integrations": None, "packages": "Write a package", "architecture": "How it works inside", "ai": "AI access", "releases": "Releases", "roadmap": "What comes later"}
FACTS = re.compile(r"^# (?P<title>.+)\n\n\*\*In Home Assistant:\*\* (?P<ha>.+?)  \n(?:\*\*Compared with:\*\* (?P<than>.+?)  \n)?\*\*Tried on a real device:\*\* (?P<tried>[^\n]+)\n\n(?:## What you get\n\n(?P<get>.+?)\n\n)?(?P<body>## Before you start\n.+\n## Compared with Home Assistant\n.+)", re.S)

# What the owner can do with it: the first that fits the category and a value that can be changed, or one that is read.
IDEAS = [
    ("charging", True, r"current|power|limit", "Let an automation set the charging current from the solar surplus, or charge only when electricity is cheap."),
    ("charging", True, r"", "Let an automation start charging when electricity is cheap, or when the sun gives more than the house needs."),
    ("charging", False, r"", "See what the car takes beside the rest of the house, and get a message when it is full."),
    ("heating", True, r"hot water|tap water", "Heat the water when electricity is cheapest, and lower the heating while you are away."),
    ("heating", True, r"", "Lower the heating in the expensive hours, or while you are away."),
    ("heating", False, r"", "Follow temperatures in the history, and get a message when something is not as it should be."),
    ("ventilation", True, r"", "Air more when the humidity or the carbon dioxide rises, and less while you are away."),
    ("ventilation", False, r"", "Follow the air and its temperatures in the history."),
    ("climate", True, r"", "Cool with solar power, and turn it down when nobody is at home."),
    ("climate", False, r"humidity|dioxide|co2|pm|°?temperature", "Start the ventilation when the air gets bad, or get a message about it."),
    ("solar_battery", True, r"", "Charge the battery in the cheap hours and use it in the expensive ones."),
    ("solar_battery", False, r"grid|battery", "Start the car charger or the water heater when the sun gives more than the house needs."),
    ("solar_battery", False, r"", "Compare the days in the history, and start something when the sun shines."),
    ("energy_price", False, r"", "Run the heat pump, the car charger or the dishwasher in the cheapest hours. The add-on *Cheapest hours* picks them."),
    ("meter", False, r"power|current", "Keep the house below its main fuse, and use what the sun gives instead of selling it."),
    ("meter", False, r"", "Follow the use day by day in the history."),
    ("weather", False, r"wind|rain|warning|precipitation", "Roll in the awning when it blows, or leave out the watering when it rains."),
    ("weather", False, r"", "Prepare the heating for the cold, or air when the air outside is good."),
    ("light", True, r"", "Light up at sunset, or when a door opens."),
    ("home", True, r"", "Turn things on by time, price or another value."),
    ("car", False, r"battery|charge", "Charge until the car has what it needs, at the cheapest time."),
    ("car", False, r"", "Get a message when the price is right, or when something is due."),
    ("appliance", False, r"", "Get a message when the machine is ready."),
    ("water", False, r"", "Get a message when water runs that should not."),
    ("garden", True, r"", "Leave out the watering when rain is on its way, or send the mower home."),
    ("security", False, r"", "Lower the heating and turn off the lights when the house is locked."),
    ("media", True, r"", "Turn everything off with one automation at night."),
    ("network", False, r"", "Get a message when something is down."),
    ("calendar", False, r"", "Get a message the evening before."),
    ("travel", False, r"", "See on the wall when it is time to leave."),
]

def shown(values):
    """The values with their unit and what they can be set to. Names that differ only in a number are told once."""
    out = collections.OrderedDict()
    for v in values:
        n = v["name"][:1].upper() + v["name"][1:]
        what = None
        if v["change"]:
            what = {"switch": "on and off", "button": "press", "select": ", ".join(map(str, v.get("options", []))), "text": "a text"}.get(v["type"])
            if what is None: what = f"{v['min']:g} to {v['max']:g} {v['unit']}".strip() if "min" in v and "max" in v else "yes"
        numbers = [int(x) for x in re.findall(r"\b\d\b", n)]
        x = out.setdefault((re.sub(r"\b\d\b", "#", n), what is not None), {"name": n, "unit": v["unit"], "what": what, "last": numbers})
        if numbers and numbers[-1] > x["last"][-1]: x["last"] = numbers
    for x in out.values():
        first = re.findall(r"\b\d\b", x["name"])
        if first and x["last"] and int(first[-1]) < x["last"][-1]:
            at = x["name"].rindex(first[-1])
            x["name"] = f"{x['name'][:at + 1]} to {x['last'][-1]}{x['name'][at + 1:]}"
    return list(out.values())

def what_you_get(p, values):
    all, lines = shown(values), []
    read, change = [x for x in all if x["what"] is None], [x for x in all if x["what"]]
    if read:
        many = [x["name"] + (f" ({x['unit']})" if x["unit"] else "") for x in read]
        lines.append("**You can read:** " + ", ".join(many[:45]) + (f" and {len(many) - 45} more" if len(many) > 45 else "") + ".")
    if change:
        many = [x["name"] + (f" ({x['what']})" if len(x["what"]) < 120 else "") for x in change]
        lines.append("**You can change:** " + ", ".join(many[:45]) + (f" and {len(many) - 45} more" if len(many) > 45 else "") + ".")
    elif p["category"] != "notification": lines.append("It only reads; nothing can be changed.")
    for c, changes, names, idea in IDEAS:
        if c == p["category"] and any(re.search(names, x["name"], re.I) for x in (change if changes else read)):
            lines.append("**An idea:** " + idea)
            break
    return "\n\n".join(lines + ["The list comes from a test with an example. Yours may show more or less, depending on the model."])

def packages(wrong, values=None, write=False):
    out = []
    for kind in ("integrations", "addons"):
        for folder in sorted(p for p in (ROOT / kind).iterdir() if p.is_dir()):
            m = json.loads((folder / "manifest.json").read_text("utf-8"))
            readme = folder / "README.md"
            text = readme.read_text("utf-8") if readme.is_file() else ""
            f = FACTS.match(text)
            if f and values is not None and m["id"] in values:
                made = what_you_get(m, values[m["id"]])
                if made != f["get"] and write:
                    text = text.replace(f"## What you get\n\n{f['get']}\n\n", "", 1) if f["get"] else text
                    text = text.replace("## Before you start\n", f"## What you get\n\n{made}\n\n## Before you start\n", 1)
                    readme.write_text(text, "utf-8")
                    f = FACTS.match(text)
                elif made != f["get"]: wrong.append(f"{kind}/{folder.name}/README.md: \"What you get\" is out of date, run docs.py with --values")
            if not f or not f["than"] and not f["ha"].startswith("no counterpart"):
                wrong.append(f"{kind}/{folder.name}/README.md: is missing, or is not in the order that docs/packages.md describes")
                continue
            rights = m.get("permissions", {})
            home, internet = rights.get("lan") or rights.get("bluetooth"), rights.get("hosts") or rights.get("own")
            m |= f.groupdict() | {"path": f"{kind}/{folder.name}", "way": "both" if home and internet else "internet" if internet else "home"}
            out.append(m)
    return out

def catalog(all):
    lines = ["# Integrations", "", "<!-- Written by tools/docs.py. Change the package's manifest or README instead. -->", "",
             f"{sum(p['type'] == 'integration' for p in all)} integrations and {sum(p['type'] == 'addon' for p in all)} add-ons. Every name leads to what you need before you start and how it compares with Home Assistant. "
             "Most have only been tested against a simulated device; the last column says which have been tried on a real one."]
    for c, title in CATEGORIES.items():
        rows = sorted((p for p in all if p["category"] == c), key=lambda p: p["name"].lower())
        if rows: lines += ["", f"## {title}", "", "| Name | Reached | In Home Assistant | Tried on a real device |", "|---|---|---|---|"]
        lines += [f"| [{p['name']}](../{p['path']}/README.md) | {WAYS[p['way']]} | {p['ha']} | {p['tried']} |" for p in rows]
    return "\n".join(lines) + "\n"

# ---------------------------------------------------------------- the website

def page(out, path, title, body, active="", about=""):
    """path is the folder of the page; the links are relative, so that the site works at any address."""
    up = "../" * len([x for x in path.split("/") if x])
    menu = [("", "Kopplo OS"), ("integrations/", "Integrations"), ("docs/start/", "Get started"), ("docs/", "Documentation"), ("contribute/", "Contribute")]
    links = "".join(f'<a href="{up + a or "./"}"{" aria-current=page" if a and a == active else ""}>{t}</a>' for a, t in menu)
    folder = out / path
    folder.mkdir(parents=True, exist_ok=True)
    (folder / "index.html").write_text(f"""<!doctype html>
<html lang="en">
<meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1">
<title>{html.escape(title)}</title><meta name="description" content="{html.escape(about or title)}">
<link rel="stylesheet" href="{up}style.css">
<link rel="icon" href="data:image/svg+xml,%3Csvg xmlns='http://www.w3.org/2000/svg' viewBox='0 0 32 32'%3E%3Crect width='32' height='32' rx='8' fill='%230b7285'/%3E%3Cpath d='M11 7v18M21 7l-9 9 9 9' stroke='%23fff' stroke-width='3.5' fill='none' stroke-linecap='round' stroke-linejoin='round'/%3E%3C/svg%3E">
<header><div>{links}<a href="{REPO}">GitHub</a></div></header>
<main>
{body}
</main>
<footer>Kopplo OS is open source under the Apache 2.0 license and is not affiliated with the brands its packages work with. Kopplo is a name of Mexior AB.</footer>
</html>
""", "utf-8")

def table(head, rows):
    row = lambda tag, r: "<tr>" + "".join(f"<{tag}>{x}</{tag}>" for x in r) + "</tr>"
    return f'<div class="scroll"><table>{row("th", head)}{"".join(row("td", r) for r in rows)}</table></div>'

def website(out, all, values):
    import markdown
    e = html.escape
    if out.exists(): shutil.rmtree(out)
    out.mkdir(parents=True)
    for f in ("style.css", "catalog.js"): shutil.copy(ROOT / "site" / f, out)
    shutil.copytree(ROOT / "docs/images", out / "images")

    def text(md, place, up):
        """place: the folder of the file in the repository, up: from the page to the start of the site."""
        def link(m):
            to = m[1]
            if re.match(r"\w+:|#", to): return m[0]
            to, _, part = to.partition("#")
            path = (ROOT / place / to).resolve().relative_to(ROOT).as_posix()
            part = "#" + part if part else ""
            if (d := re.fullmatch(r"docs/(\w+)\.md", path)) and d[1] in DOCS: return f"]({up}{'integrations/' if d[1] == 'integrations' else f'docs/{d[1]}/'}{part})"
            if path.startswith("docs/images/"): return f"]({up}{path[5:]})"
            if p := re.fullmatch(r"(integrations|addons)/(\w+)/README\.md", path): return f"]({up}integrations/{p[2]}/{part})"
            if path == "CONTRIBUTING.md": return f"]({up}contribute/{part})"
            return f"]({REPO}/blob/main/{path}{part})"
        made = markdown.markdown(re.sub(r"\]\(([^)\s]+)\)", link, md), extensions=["tables", "fenced_code", "sane_lists", "toc"])
        return made.replace("<table>", '<div class="scroll"><table>').replace("</table>", "</table></div>")

    names = {c: t for c, t in CATEGORIES.items() if any(p["category"] == c for p in all)}
    integrations = [p for p in all if p["type"] == "integration"]
    body = (ROOT / "site/index.html").read_text("utf-8")
    for k, v in {"integrations": len(integrations), "local": sum(p["way"] == "home" for p in integrations), "repo": REPO}.items(): body = body.replace("{" + k + "}", str(v))
    page(out, "", "Kopplo OS, a small hub for heating, charging and solar", body, about="An open source hub on a small board for heat pumps, car chargers, solar power and electricity prices.")

    # The searchable list works without JavaScript too: then everything is shown.
    countries = sorted({c for p in all for c in p.get("countries", [])})
    option = lambda pairs: "".join(f'<option value="{v}">{e(t)}</option>' for v, t in pairs)
    cards = "".join(f'<li data-category="{p["category"]}" data-countries="{" ".join(p.get("countries", []))}" data-way="{p["way"]}" data-words="{e(p["id"] + " " + p["title"] + " " + names[p["category"]])}">'
                    f'<a class="card" href="{p["id"]}/"><b>{e(p["name"])}</b><span>{e(p["description"])}</span><small>{e(names[p["category"]])}{" · tried on a real device" if p["tried"] != "not yet" else ""}</small></a></li>'
                    for p in sorted(all, key=lambda p: p["name"].lower()))
    page(out, "integrations", "Integrations for Kopplo OS", f"""<h1>Integrations</h1>
<p class="lead">What Kopplo OS works with. Add them on the hub, under Integrations.</p>
<form class="find" id="find" hidden><label>Search<input name="text" type="search" placeholder="Brand, device or word" autocomplete="off"></label>
<label>Kind<select name="category"><option value="">All</option>{option(names.items())}</select></label>
<label>Country<select name="country"><option value="">All</option>{option((c, c) for c in countries)}</select></label>
<label>Reached<select name="way"><option value="">Any way</option>{option(WAYS.items())}</select></label></form>
<p class="dim" id="count" role="status"></p>
<ul class="cards" id="list">{cards}</ul>
<script src="../catalog.js"></script>""", "integrations/", "All integrations of Kopplo OS, with search.")

    for p in all:
        rights, up = p.get("permissions", {}), "../../"
        may = [f"contact {', '.join(rights['hosts'])}"] if rights.get("hosts") else []
        if rights.get("own"): may.append("contact the address you write yourself")
        if rights.get("lan"): may.append("contact devices on the home network")
        if rights.get("bluetooth"): may.append("listen to Bluetooth sensors nearby")
        if rights.get("read"): may.append("read values of other packages")
        if rights.get("control"): may.append("change values of other packages")
        place = f"integrations/{p['id']}"
        facts = [("Kind", e(CATEGORIES[p["category"]])), ("In Home Assistant", text(p["ha"], p["path"], up)[3:-4]), *([("Compared with", text(p["than"], p["path"], up)[3:-4])] if p["than"] else []), ("Tried on a real device", text(p["tried"], p["path"], up)[3:-4]),
                 ("Reached", WAYS[p["way"]]), ("Countries", ", ".join(p.get("countries", [])) or "All"), ("May", e("; ".join(may)) or "nothing outside the hub"),
                 ("Memory", f"at most {p.get('memory_kb', 128)} KB of the hub's large memory"), ("Version", e(p["version"]))]
        rows = [[e(x["name"]), e(x["unit"]), e(x["what"] or "–")] for x in shown(values.get(p["id"], []))]
        idea = re.search(r"^\*\*An idea:\*\*.+$", p["get"] or "", re.M)
        get = "<h2>What you get</h2>" + (text(idea[0], p["path"], up) if idea else "") + table(["Value", "Unit", "Can be changed"], rows) + "<p class=dim>From a test with an example. Yours may show more or less, depending on the model.</p>" if rows else ""
        body = f"<h1>{e(p['title'])}</h1>\n<p class=\"lead\">{e(p['description'])}</p>\n" + '<table class="facts">' + "".join(f"<tr><th>{a}</th><td>{b}</td></tr>" for a, b in facts) + "</table>" + get + text(p["body"], p["path"], up)
        if p.get("settings"):
            body += "<h2>What you fill in</h2><ul>" + "".join(f"<li>{e(s['label'])}{'' if s.get('required') else ' <span class=dim>(can be left as it is)</span>'}</li>" for s in p["settings"]) + "</ul>"
        body += f'<h2>More</h2><ul><li><a href="{REPO}/tree/main/{p["path"]}">The code of this package</a></li><li><a href="{REPO}/issues/new/choose">Say how it works for you, or report a fault</a></li><li><a href="{REPO}/edit/main/{p["path"]}/README.md">Improve this page</a></li></ul>'
        page(out, place, f"{p['title']} and Kopplo OS", body, "integrations/", p["description"])

    for d, title in DOCS.items():
        if title: page(out, f"docs/{d}", f"{title}, Kopplo OS", text((ROOT / f"docs/{d}.md").read_text("utf-8"), "docs", "../../"), "docs/start/" if d == "start" else "docs/")
    intro = {"start": "From the box to the first integration.", "packages": "The manifest, the Lua functions and the tests, with examples.", "architecture": "Threads, memory, history and the limits of a package.",
             "ai": "Connect Claude, Gemini and others through MCP.", "releases": "How a version is built, signed and sent to the hubs.", "roadmap": "Which standards work, and what is planned."}
    page(out, "docs", "Documentation, Kopplo OS", "<h1>Documentation</h1><ul class=cards>" + "".join(f'<li><a class="card" href="{d}/"><b>{t}</b><span>{intro[d]}</span></a></li>' for d, t in DOCS.items() if t) + "</ul>", "docs/")
    page(out, "contribute", "Contribute to Kopplo OS", text((ROOT / "CONTRIBUTING.md").read_text("utf-8"), ".", "../"), "contribute/")
    (out / ".nojekyll").write_text("")

    # Every link inside the site must lead somewhere.
    lost = []
    for f in out.rglob("index.html"):
        for to in re.findall(r'(?:href|src)="([^"#]+)', f.read_text("utf-8")):
            if not re.match(r"\w+:", to):
                x = (f.parent / to).resolve()
                if not (x.is_file() or (x / "index.html").is_file()): lost.append(f"{f.relative_to(out)}: {to}")
    if lost: sys.exit("Links that lead nowhere:\n" + "\n".join(lost))

def main():
    a = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    a.add_argument("--check", action="store_true")
    a.add_argument("--site", metavar="FOLDER")
    a.add_argument("--values", metavar="FILE")
    a = a.parse_args()
    wrong = []
    lines = pathlib.Path(a.values).read_text("utf-8").splitlines() if a.values else []
    values = {k: v for l in lines for k, v in (json.loads(l) or {}).items()}
    all = packages(wrong, values, not a.check)
    made, file = catalog(all), ROOT / "docs/integrations.md"
    if a.check:
        if not file.is_file() or file.read_text("utf-8") != made: wrong.append("docs/integrations.md is out of date: run python3 tools/docs.py")
    else: file.write_text(made, "utf-8")
    if wrong: sys.exit("\n".join(wrong))
    if a.site:
        website(pathlib.Path(a.site), all, values)
    print(f"{len(all)} packages are documented")

if __name__ == "__main__":
    main()
