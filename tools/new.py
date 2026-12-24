#!/usr/bin/env python3
"""Start a new package:  new.py integration my_meter "My meter"   or   new.py addon ..."""
import json, pathlib, re, sys

if len(sys.argv) != 4 or sys.argv[1] not in ("integration", "addon") or not re.fullmatch("[a-z][a-z0-9_]{1,31}", sys.argv[2]):
    sys.exit(__doc__)
kind, id, name = sys.argv[1:]
root = pathlib.Path(__file__).resolve().parent.parent
if any((root / g / id).exists() for g in ("integrations", "addons")):
    sys.exit(f"{id} exists already")
folder = root / (kind + "s") / id
folder.mkdir(parents=True)
write = lambda f, d: (folder / f).write_text(d if isinstance(d, str) else json.dumps(d, indent=2, ensure_ascii=False) + "\n", "utf-8")
write("manifest.json", {"id": id, "type": kind, "name": name, "version": "1.0.0", "description": "What it does, in one or two sentences.", "category": "other",
                        "countries": [], "license": "Apache-2.0", "source": "", "memory_kb": 128, "permissions": {}, "settings": []})
write("main.lua", 'kopplo.entity{key = "value", name = "Value"}\n\nkopplo.after(1, function()\n  kopplo.update("value", 1)\nend)\n')
write("test.json", {"now": 1798027200, "settings": {}, "answers": [], "expect": {"value": 1}})
write("README.md", f"""# {name}

**In Home Assistant:** [Name](https://www.home-assistant.io/integrations/name/)  
**Compared with:** Home Assistant 2026.12  
**Tried on a real device:** not yet

## Prerequisites

What the owner has to turn on in the device, or where to find the address or the key.

## Differences from Home Assistant

What is the same, what is left out and why.
""")
print(f"Made {folder.relative_to(root)}. Next: docs/packages.md")
