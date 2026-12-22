#!/usr/bin/env python3
"""The hub's web page as one compressed file, with all languages in it.

  page.py out.html.gz   used by the firmware build and the simulator
  page.py --texts                 every text that can be translated, as JSON
  page.py --check                 check web/lang/*.json
"""
import gzip, json, pathlib, re, sys

WEB = pathlib.Path(__file__).resolve().parent.parent / "web"

def texts(page):
    found = re.findall(r"\bt\('((?:[^'\\]|\\.)*)'", page)
    for name in ("CATEGORIES", "states", "WIFI_ERRORS"):
        found += re.findall(r"'([A-Z][^']*)'", re.search(rf"const {name} = \{{(.*?)\}};", page).group(1))
    found += re.findall(r'<span>([^<]+)</span></button>', page)
    return sorted(set(found))

def languages(page):
    known, out, wrong = set(texts(page)), {}, []
    for p in sorted((WEB / "lang").glob("*.json")):
        d = json.loads(p.read_text("utf-8"))
        if not re.fullmatch("[a-z]{2}(-[A-Z]{2})?", p.stem): wrong.append(f"{p.name}: not a language code")
        for k, v in d.items():
            if k not in known: wrong.append(f"{p.name}: this text is no longer used: {k!r}")
            elif sorted(re.findall(r"\{\d\}", k)) != sorted(re.findall(r"\{\d\}", v)): wrong.append(f"{p.name}: the {{0}} places differ in {k!r}")
        out[p.stem] = d
    if wrong: sys.exit("\n".join(wrong))
    return out

def build():
    page = (WEB / "index.html").read_text("utf-8")
    inside = json.dumps(languages(page), ensure_ascii=False, separators=(",", ":"))[1:-1].replace("</", "<\\/")
    assert "/*LANGUAGES*/" in page
    return page.replace("/*LANGUAGES*/", inside).encode()

if __name__ == "__main__":
    if sys.argv[1:] == ["--texts"]:
        print(json.dumps({x: "" for x in texts((WEB / "index.html").read_text("utf-8"))}, indent=1, ensure_ascii=False))
    elif sys.argv[1:] == ["--check"]:
        print(len(build()), "bytes")
    elif len(sys.argv) == 2:
        pathlib.Path(sys.argv[1]).write_bytes(gzip.compress(build(), 9, mtime=0))
    else:
        sys.exit(__doc__)
