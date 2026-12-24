#!/usr/bin/env python3
"""The documentation of the packages, and the website.

  docs.py                          writes the READMEs around what a person wrote in them, and docs/integrations.md
  docs.py --check                  only checks that every package is documented and the list is up to date
  docs.py --values FILE            also writes the values in the READMEs, or checks them. The file comes from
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
FACTS = re.compile(r"^# (?P<title>[^\n]+)\n.*?^\*\*In Home Assistant:\*\* (?P<ha>.+?)  \n(?:\*\*Compared with:\*\* (?P<than>.+?)  \n)?\*\*Tried on a real device:\*\* (?P<tried>[^\n]+?)(?:  )?\n", re.S | re.M)
# The parts of a README, in the order of Home Assistant's own pages. A person writes those in HAND, this tool the rest.
HAND = ("Prerequisites", "Good to know", "Differences from Home Assistant")

# What the owner can do with it: the first that fits the category and a value that can be changed, or one that is read.
# What an example of the category would not say well.
OWN_IDEA = {
    "brottsplatskartan": "Get a message when there has been a burglary near your home.", "nightscout": "Show the value on the hub's screen in the kitchen, or get a message when readings stop coming.",
    "launch_library": "Get a message an hour before a launch.", "feedreader": "Get a message when something new is written about what interests you.", "openexchangerates": "Follow a currency in the history, and get a message when it is cheap.",
    "twentemilieu": "Get a message the evening before the bin is collected.", "worldtides": "Get a message when it is time to go to the beach or to look after the boat.", "pegel_online": "Get a message when the river rises above a level you choose.",
}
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
        x = out.setdefault((re.sub(r"\b\d\b", "#", n), v["type"]), {"name": n, "unit": v["unit"], "what": what, "last": numbers, "type": v["type"], "class": v.get("class", ""), "periods": v.get("periods", False), "total": "total" in n.lower() or bool(re.search(r"bought|sold|used|produced|energy$", n, re.I))})
        if numbers and numbers[-1] > x["last"][-1]: x["last"] = numbers
    for x in out.values():
        first = re.findall(r"\b\d\b", x["name"])
        if first and x["last"] and int(first[-1]) < x["last"][-1]:
            at = x["name"].rindex(first[-1])
            x["name"] = f"{x['name'][:at + 1]} to {x['last'][-1]}{x['name'][at + 1:]}"
    return list(out.values())

KINDS = [("sensor", "Sensors"), ("binary_sensor", "Binary sensors"), ("switch", "Switches"), ("number", "Numbers"), ("select", "Selects"), ("button", "Buttons"), ("text", "Texts")]
# What on and off mean, by the class of a value.
SAYS = {"battery": "on when it is low", "battery_charging": "on while it charges", "carbon_monoxide": "on when there is gas", "cold": "on when it is too cold", "connectivity": "on while connected", "door": "on when open", "garage_door": "on when open", "gas": "on when there is gas",
        "heat": "on when it is too hot", "light": "on when there is light", "lock": "on when unlocked", "moisture": "on when it is wet", "motion": "on when something moves", "moving": "on while it moves", "occupancy": "on when somebody is there", "opening": "on when open", "plug": "on when plugged in",
        "power": "on when there is power", "presence": "on when at home", "problem": "on when something is wrong", "running": "on while it runs", "safety": "on when it is not safe", "smoke": "on when there is smoke", "sound": "on when there is sound", "tamper": "on when somebody has opened it", "update": "on when there is one", "vibration": "on when it shakes", "window": "on when open"}

def functionality(p, values):
    out = ["What you get depends on the model and on what you have set up. This comes from a test with an example."] if p["type"] == "integration" else []
    all = shown(values)
    for kind, title in KINDS:
        rows = [x for x in all if x["type"] == kind]
        if not rows: continue
        lines = []
        for x in rows[:45]:
            more = x["what"] if kind in ("number", "select") else SAYS.get(x["class"]) if kind == "binary_sensor" else None
            note = " It counts up, for the use of a day or a month." if x["class"] == "energy" and kind == "sensor" and x["total"] else " It also holds the hours to come." if x["periods"] else ""
            unit = f" ({x['unit']})" if x["unit"] and kind != "number" else ""
            lines.append(f"- **{x['name']}**{unit}" + (f": {more}" if more else "") + ("." + note if note else ""))
        if len(rows) > 45: lines.append(f"- and {len(rows) - 45} more")
        out += [f"### {title}", "\n".join(lines)]
    if not any(x["what"] for x in all) and p["type"] == "integration": out.append("This integration only reads. Nothing can be changed with it.")
    return "\n\n".join(out)

# Automations as the owner would make them: category, kind of value, class or name, title, when, then, afterwards. {n} is the name of the value.
MESSAGE = "send a message to your phone, with an integration such as *ntfy* or *Telegram*"
EXAMPLES = [
    ("", "binary_sensor", "moisture", "", "Water where it should not be", "*{n}* turns on", MESSAGE, ""),
    ("", "binary_sensor", "smoke|gas|carbon_monoxide", "", "Smoke or gas", "*{n}* turns on", "turn on the lights, and " + MESSAGE, ""),
    ("", "binary_sensor", "door|window|opening|garage_door", "", "Left open", "*{n}* has been on for 10 minutes", MESSAGE, ""),
    ("", "binary_sensor", "motion|occupancy", "", "Light when somebody comes", "*{n}* turns on, and the sun is down", "turn on a light", "turn it off when nothing has moved for 5 minutes"),
    ("charging", "number", "", r"current|limit", "Charge with the sun", "*Power from the grid* of your meter is below -1,400 W for 2 minutes", "raise *{n}* by a step", "lower it again when power is bought"),
    ("charging", "switch", "", r"charg", "Charge when electricity is cheap", "the electricity price is among the cheapest hours", "turn on *{n}*", "turn it off"),
    ("solar_battery", "select", "", r"mode|work", "Save the battery for the expensive hours", "the electricity price is among the cheapest hours", "set *{n}* to the mode that charges or waits", "set it back to the usual mode"),
    ("solar_battery", "sensor", "battery", "", "Run something on the sun", "*{n}* is above 90 %", "turn on the water heater or the car charger", "turn it off below 60 %"),
    ("solar_battery", "sensor", "power", r"grid", "Use the surplus", "*{n}* is below -1,500 W for 5 minutes", "turn on something that needs much power", "turn it off when power is bought"),
    ("heating|appliance|home", "number|switch", "", r"water|dhw", "Hot water when electricity is cheap", "the electricity price is among the cheapest hours", "raise or turn on *{n}*", "set it back"),
    ("heating", "number|select", "", r"temperature|offset|curve|mode|room|wanted", "Save in the expensive hours", "the electricity price is among the most expensive hours", "lower *{n}* a little", "set it back"),
    ("climate|ventilation", "sensor", "carbon_dioxide", "", "Fresh air when it is needed", "*{n}* is above 1,000 ppm for 5 minutes", "raise the ventilation", "lower it below 800 ppm"),
    ("climate|ventilation", "sensor", "humidity", "", "Dry the bathroom", "*{n}* is above 65 % for 5 minutes", "raise the ventilation", "lower it below 55 %"),
    ("ventilation", "select|number|switch", "", "", "Less air while you are away", "the workday sensor is on and it is 08:00", "lower *{n}*", "raise it at 16:00"),
    ("climate", "switch", "", r"^on$|power|cool", "Cool with the sun", "*Power from the grid* of your meter is below -1,000 W for 5 minutes, and the room is warm", "turn on *{n}*", "turn it off when power is bought"),
    ("energy_price", "sensor", "", r"price", "Run things in the cheap hours", "*{n}* is among the cheapest hours of the day", "turn on the water heater, the car charger or the dishwasher", "turn it off"),
    ("meter|energy", "sensor", "current", "", "Look after the main fuse", "*{n}* is above 16 A for 30 seconds", "lower the car charger or turn off the water heater", "turn it on again when there is room"),
    ("meter|energy", "sensor", "power", "", "Notice what uses much", "*{n}* is above 8,000 W for 10 minutes", MESSAGE, ""),
    ("weather", "sensor", "wind_speed", "", "Roll in the awning", "*{n}* is above 10 m/s", "close the awning", ""),
    ("weather", "sensor", "temperature", "", "Watch out for frost", "*{n}* is below 2 °C", MESSAGE, ""),
    ("light|home", "switch", "light", "", "Light at dusk", "the sun sets", "turn on *{n}*", "turn it off at 23:00"),
    ("light", "switch", "", "", "Light at dusk", "the sun sets", "turn on *{n}*", "turn it off at 23:00"),
    ("media", "switch", "", r"^on$", "Everything off at night", "it is 23:30", "turn off *{n}*", ""),
    ("media", "number", "", r"volume", "Quieter in the evening", "it is 21:00", "set *{n}* to 20 %", ""),
    ("network", "binary_sensor", "connectivity", "", "Told when something is down", "*{n}* has been off for 5 minutes", MESSAGE, ""),
    ("network", "sensor", "temperature", "", "Too warm", "*{n}* is above 70 °C for 5 minutes", MESSAGE, ""),
    ("water", "sensor", "", r"flow", "Water that never stops", "*{n}* has been above 0 for an hour", MESSAGE, ""),
    ("garden", "switch", "", "", "No watering in the rain", "the rain expected today is more than 5 mm", "turn off *{n}*", ""),
    ("security", "sensor|switch", "", r"lock|state|door", "All off when you leave", "*{n}* shows that the home is locked", "turn off the lights and lower the heating", ""),
    ("car", "sensor", "battery", "", "Full enough", "*{n}* is above 80 %", "stop the charger", ""),
    ("", "binary_sensor", "problem", "", "Told when something is wrong", "*{n}* turns on", MESSAGE, ""),
    ("", "sensor", "battery", "", "Told when a battery runs low", "*{n}* is below 15 %", MESSAGE, ""),
]

def examples(p, values):
    if p["type"] == "addon": return None
    all, out, used = shown(values), [], set()
    if p["id"] in OWN_IDEA: out.append(OWN_IDEA[p["id"]])
    for c, changes, names, idea in IDEAS if not out else ():
        if c == p["category"] and any(re.search(names, x["name"], re.I) for x in all if (x["what"] is not None) == changes):
            out.append(idea)
            break
    made = []
    for c, kinds, cls, name, title, when, then, after in EXAMPLES:
        if c and not re.fullmatch(c, p["category"]) or title in used or len(made) == 2: continue
        x = next((x for x in all if re.fullmatch(kinds, x["type"]) and (not cls or re.fullmatch(cls, x["class"])) and re.search(name, x["name"], re.I)), None)
        if not x: continue
        used.add(title)
        say = lambda s: s.replace("{n}", x["name"])
        made.append(f"### {title}\n\n- **When** {say(when)}\n- **Then** {say(then)}" + (f"\n- **Afterwards** {say(after)}" if after else ""))
    if made: out.append("You make these under **Automations** on the hub's page, or ask your AI to make them.")
    return "\n\n".join(out + made)

def supported(p):
    """What stands before the colon in the description is what it works with."""
    who, colon, _ = p["description"].partition(": ")
    if p["type"] == "addon" or not colon or p["permissions"].get("hosts") and not p["permissions"].get("lan"): return None
    return who + "."

FILL = {"interval": "How often the values are read.", "address": "The IP address, such as `192.168.1.50`, or the name on the home network. Let the router always give the device the same address.", "password": "Kept on the hub only, and never shown again.",
        "unit": "The number of the device on Modbus. Change it only when the device has another one.", "rtu": "Turn this on when the device has RS485 and is reached through an adapter that passes the bytes on as they are (Modbus RTU over TCP).",
        "port": "Change it only when the device or the program uses another one.", "latitude": "Filled in from the hub's own place.", "longitude": "Filled in from the hub's own place.", "user": "The one you sign in with.", "url": "With `http://` or `https://` in front, and the port if there is one.",
        "allow_unlock": "Off from the start: then the hub can lock but never unlock.", "allow_open": "Off from the start: then the hub can close but never open.", "allow_start": "Off from the start: then the hub can turn it off but never on.", "allow_control": "Off from the start: then it is only shown."}

def configuration(p):
    m, kind = p, "integration" if p["type"] == "integration" else "add-on"
    steps = [f"On the hub's page or its screen, open **{'Integrations' if kind == 'integration' else 'Add-ons'}** and press **Add {kind}**.", f"Search for **{p['name']}** and press **Add**."]
    if p.get("discover"): steps.append("Devices that the hub finds on the home network are offered by themselves; then the address is filled in.")
    if p.get("settings"): steps.append("Fill in what is asked for below and save.")
    out = ["\n".join(f"{i}. {s}" for i, s in enumerate(steps, 1))]
    lines = []
    for s in p.get("settings", []):
        if s["type"] == "entity": about = "A value of another integration, chosen from a list."
        elif s["key"] == "password" or s["type"] == "secret": about = FILL["password"]
        elif s["key"] == "address" and "commas" in s["label"]: about = "IP addresses or names on the home network."
        elif s["key"] == "allow_control" and s["type"] != "bool": about = ""
        else: about = FILL.get(s["key"], "")
        if s["type"] == "select": about += (" " if about else "") + "One of: " + ", ".join(map(str, s["options"][:15])) + (" and more" if len(s["options"]) > 15 else "") + "."
        d = s.get("default")
        if s["type"] == "number" and "min" in s and "max" in s and s["key"] not in ("latitude", "longitude", "port"): about += (" " if about else "") + f"From {s['min']:g} to {s['max']:g}" + (f", {d:g} from the start." if d is not None else ".")
        elif d not in (None, "", False) and s["type"] != "bool": about += (" " if about else "") + f"`{d}` from the start."
        elif s["type"] == "bool" and not s["key"].startswith("allow_"): about += (" " if about else "") + ("On" if d else "Off") + " from the start."
        elif not s.get("required") and s["type"] in ("text", "secret", "entity"): about += (" " if about else "") + "Can be left empty."
        lines.append(f"- **{s['label']}**" + (f": {about}" if about else ""))
    if lines: out += ["### Settings", "\n".join(lines)]
    out.append("Everything can be changed later, without adding it again." + (f" For one more, press **Add another** on its card." if kind == "integration" and p.get("settings") else ""))
    return "\n\n".join(out)

def way(p, code):
    """How the values come: asked for, told by the device, or worked out on the hub."""
    if p["type"] == "addon": return "hub"
    if re.search(r"--@use wire\b|kopplo\.(listen|webhook|bluetooth)\b|websocket = ", code): return "push"
    if p["category"] == "notification" or "kopplo.offer" in code: return "send"
    return "poll" if re.search(r"--@use|kopplo\.(http|modbus|connect)", code) else "hub"

def updates(p, code):
    s = next((s for s in p.get("settings", []) if s["key"] == "interval"), None)
    how, where = way(p, code), "the service" if p["way"] == "internet" else "the device"
    if how == "hub": return "The values are worked out on the hub, as soon as something they depend on changes."
    if how == "send": return "Nothing is read. A message is sent when an automation asks for it."
    every = f"every {s['default']:g} seconds unless you choose otherwise" if s and s.get("default") else "at a pace that suits it"
    text = f"The hub keeps a connection open, and {where} tells about changes at once." + (f" To be sure, it also asks {every}." if s else "") if how == "push" else f"The hub asks {where} for new values {every}."
    return text + (" What you change is sent at once, and the values are read again right after." if p["changes"] else "") + f" When {where} does not answer, the hub asks less and less often until it does, and shows the values as unavailable instead of old ones."

def trouble(p, code):
    out, secret = [], [s for s in p.get("settings", []) if s["type"] == "secret" and s.get("required")]
    home, modbus = p["way"] != "internet", "registers{" in code or "kopplo.modbus" in code
    if p["type"] == "addon": return "\n\n".join(["### A value is missing", "Look at the card of the add-on: it says which value it waits for. An add-on shows nothing while the value it was given is unavailable.", LOG])
    if home and p["permissions"].get("lan"):
        steps = ["Check that it is on, and on the same network as the hub. A guest network is often kept apart.", "Compare the address with the one in your router."]
        if modbus: steps.append("Many devices only take one Modbus connection at a time. Turn off other programs that read it.")
        out += ["### The device does not answer", "\n".join(f"{i}. {x}" for i, x in enumerate(steps, 1))]
    elif p["way"] == "internet": out += ["### The service does not answer", "Check in a browser that the service works. After several failures the hub waits longer between its tries, so it may take some minutes to come back."]
    if secret: out += ["### The login is refused", "Type " + " and ".join(f"*{s['label']}*" for s in secret[:2]) + " again in the settings. A space at the end or a key that has run out is the usual reason."]
    return "\n\n".join(out + [LOG])
LOG = "### Find a fault\n\nOpen **Settings, Log, Find a fault** and choose this one. For half an hour the hub writes down what is asked and answered, without passwords. The log can be saved as a file and sent with a report."

def readme(p, text, values, wrong):
    """The whole README again: what a person wrote, and around it what the manifest, the code and the test tell."""
    f, code = FACTS.match(text), (ROOT / p["path"] / "main.lua").read_text("utf-8")
    parts = dict(re.findall(r"^## ([^\n]+)\n\n(.*?)\n*(?=^## |\Z)", text, re.S | re.M))
    for old, new in (("Before you start", "Prerequisites"), ("Compared with Home Assistant", "Differences from Home Assistant")):
        if old in parts: parts[new] = parts.pop(old)
    for x in ("Prerequisites", "Differences from Home Assistant"):
        if not parts.get(x): wrong.append(f"{p['path']}/README.md: \"{x}\" is missing")
    p["changes"] = any(x["change"] for x in values) if values is not None else "This integration only reads." not in text
    how = {"push": "changes come at once", "poll": "read now and then", "send": "only sends", "hub": "worked out there"}[way(p, code)]
    out = [f"# {f['title']}", p["description"], f"**In Home Assistant:** {f['ha']}  \n" + (f"**Compared with:** {f['than']}  \n" if f["than"] else "") + f"**Tried on a real device:** {f['tried']}  \n**Category:** {CATEGORIES[p['category']]}  \n**Reached:** {WAYS[p['way']] if p['type'] == 'integration' else 'On the hub'}, {how}"]
    made = {"Supported devices": supported(p), "Configuration": configuration(p), "Data updates": updates(p, code), "Troubleshooting": trouble(p, code),
            "Supported functionality": functionality(p, values) if values is not None else parts.get("Supported functionality"), "Examples": examples(p, values) if values is not None else parts.get("Examples"),
            "Removing": f"Open **{'Integrations' if p['type'] == 'integration' else 'Add-ons'}**, choose **{p['name']}** and press **Remove**. Its values disappear from the home page; automations that use them stop until you choose others.{'' if p['type'] == 'addon' else ' Nothing is changed in the device or the account.'}"}
    for x in ("Supported devices", "Prerequisites", "Configuration", "Supported functionality", "Examples", "Data updates", "Good to know", "Differences from Home Assistant", "Troubleshooting", "Removing"):
        body = parts.get(x) if x in HAND else made[x]
        if body: out.append(f"## {x}\n\n{body}")
    return "\n\n".join(out) + "\n"

def packages(wrong, values=None, write=False):
    out = []
    for kind in ("integrations", "addons"):
        for folder in sorted(p for p in (ROOT / kind).iterdir() if p.is_dir()):
            m = json.loads((folder / "manifest.json").read_text("utf-8"))
            readme_file = folder / "README.md"
            text = readme_file.read_text("utf-8") if readme_file.is_file() else ""
            f = FACTS.match(text)
            if not f or not f["than"] and not f["ha"].startswith("no counterpart"):
                wrong.append(f"{kind}/{folder.name}/README.md: is missing, or does not begin as docs/packages.md describes")
                continue
            rights = m.setdefault("permissions", {})
            home, internet = rights.get("lan") or rights.get("bluetooth"), rights.get("hosts") or rights.get("own")
            m |= f.groupdict() | {"path": f"{kind}/{folder.name}", "way": "both" if home and internet else "internet" if internet else "home"}
            made = readme(m, text, (values or {}).get(m["id"]), wrong)
            if made != text:
                if write: readme_file.write_text(made, "utf-8")
                else: wrong.append(f"{kind}/{folder.name}/README.md is out of date: run python3 tools/docs.py, with --values when the values have changed")
            m["body"] = made[made.index("\n## ") + 1:]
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
        body = f"<h1>{e(p['title'])}</h1>\n<p class=\"lead\">{e(p['description'])}</p>\n" + '<table class="facts">' + "".join(f"<tr><th>{a}</th><td>{b}</td></tr>" for a, b in facts) + "</table>" + text(p["body"], p["path"], up)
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
