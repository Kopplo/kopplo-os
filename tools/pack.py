#!/usr/bin/env python3
"""Check package folders and turn each into one .kpkg file, with an index for the hub's page.

  pack.py                                          all of integrations/ and addons/, unsigned, to dist/
  pack.py integrations/open_meteo -o dist          one package
  pack.py --key key.pem --key-id 1                 signed (ECDSA P-256, uses openssl)
  pack.py --bundle folder                          packages.json.gz and digests.txt for the firmware
  pack.py --check                                  only check
"""
import argparse, gzip, hashlib, json, pathlib, re, subprocess, sys

ROOT = pathlib.Path(__file__).resolve().parent.parent
FOLDERS = {"integrations": "integration", "addons": "addon"}
CATEGORIES = {"energy_price", "weather", "heating", "ventilation", "charging", "solar_battery", "meter", "energy", "light", "home", "climate", "notification", "other"}
MANIFEST = {"id", "type", "name", "version", "description", "category", "countries", "maintainers", "license", "source", "api", "memory_kb", "permissions", "settings", "discover"}
FILES = {"manifest.json", "main.lua", "test.json", "README.md", "translations"}

def problems(folder, m, words, code):
    if m.get("id") != folder.name: yield "the folder name and the id differ"
    if m.get("type") != FOLDERS.get(folder.parent.name): yield "the type does not belong in this folder"
    for k in ("name", "version", "description", "category", "license"):
        if not m.get(k): yield f"'{k}' is missing"
    if m.get("category") not in CATEGORIES: yield f"category must be one of {', '.join(sorted(CATEGORIES))}"
    if set(m) - MANIFEST: yield f"unknown in the manifest: {', '.join(sorted(set(m) - MANIFEST))}"
    for c in m.get("countries", []):
        if not re.fullmatch("[A-Z]{2}", c): yield f"country '{c}' is not a two letter code"
    for x in m.get("discover", []):
        if not re.fullmatch(r"_[\w-]+\._(tcp|udp)(:.+)?|GET /\S* \S+", x): yield f"discover: '{x}' is not like _name._tcp, _name._tcp:beginning or GET /path key"
    if m.get("discover") and not any(s.get("suggest") in ("address", "addresses") for s in m.get("settings", [])): yield "discover needs a setting with suggest: address or addresses"
    if not (folder / "test.json").is_file(): yield "test.json is missing"
    extra = {p.name for p in folder.iterdir()} - FILES
    if extra: yield f"does not belong here: {', '.join(sorted(extra))}"
    # Everything that can be translated: manifest texts, names of values and status texts.
    known = {m.get("name"), m.get("description")} | {s.get("label") for s in m.get("settings", [])}
    known |= set(re.findall(r'\bname\s*=\s*"((?:[^"\\]|\\.)*)"', code)) | set(re.findall(r'\bstatus\(\s*"((?:[^"\\]|\\.)*)"', code))
    for lang, w in words.items():
        if not re.fullmatch("[a-z]{2}(-[A-Z]{2})?", lang): yield f"'{lang}' is not a language code"
        for k, v in w.items():
            if k not in known: yield f"translations/{lang}.json: this text is no longer used: {k!r}"
            elif not isinstance(v, str) or k.count("%s") != v.count("%s"): yield f"translations/{lang}.json: %s does not match in {k!r}"

def use(code, done=None):
    """Puts the parts from shared/ in the place of the lines "--@use name", each of them once and without its remarks."""
    done = set() if done is None else done
    def part(m):
        if m[1] in done: return ""
        done.add(m[1])
        text = (ROOT / "shared" / f"{m[1]}.lua").read_text("utf-8")
        return use(re.sub(r"(?m)^[ \t]*--(?!@use ).*\n", "", text), done).rstrip("\n")
    return re.sub(r"(?m)^--@use (\w+)$", part, code)

def load(folder):
    folder = pathlib.Path(folder).resolve()
    m = json.loads((folder / "manifest.json").read_text("utf-8"))
    code = use((folder / "main.lua").read_text("utf-8"))
    words = {p.stem: json.loads(p.read_text("utf-8")) for p in sorted((folder / "translations").glob("*.json"))}
    return m, code, words, list(problems(folder, m, words, code))

def pack(m, code, words, key, key_id):
    d = {"manifest": m, "code": code}
    if words: d["translations"] = words
    body = json.dumps(d, ensure_ascii=False, separators=(",", ":")).encode()
    sig = "-"
    if key:
        sig = subprocess.run(["openssl", "dgst", "-sha256", "-sign", key], input=body, check=True, stdout=subprocess.PIPE).stdout.hex()
    return f"KPKG1 {key_id if key else 0} {sig}\n".encode() + body

def entry(m, words):
    """What the hub's page needs to list a package."""
    e = {k: m[k] for k in ("id", "type", "name", "version", "description", "category")} | {"countries": m.get("countries", [])}
    texts = {l: {k: w[k] for k in (m["name"], m["description"]) if k in w} for l, w in words.items()}
    for k in ("discover", "permissions", "api"):
        if m.get(k): e[k] = m[k]
    return e | ({"translations": texts} if texts else {})

def bundle(done):
    """All packages in one JSON, and the digests by which the hub knows them again."""
    files = [(m, words, pack(m, code, words, None, 0)) for m, code, words in done]
    data = {"format": 1, "packages": [entry(m, words) | {"content": d.decode()} for m, words, d in files]}
    return json.dumps(data, ensure_ascii=False, separators=(",", ":")).encode(), "".join(hashlib.sha256(d).hexdigest() + "\n" for _, _, d in files)

def shipped():
    return bundle([load(p)[:3] for g in FOLDERS for p in sorted((ROOT / g).iterdir()) if p.is_dir()])

def main():
    a = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    a.add_argument("folders", nargs="*")
    a.add_argument("-o", "--out", default="dist")
    a.add_argument("--key")
    a.add_argument("--key-id", type=int, default=1)
    a.add_argument("--check", action="store_true")
    a.add_argument("--bundle", metavar="FOLDER")
    a = a.parse_args()
    folders = a.folders or sorted(p for g in FOLDERS for p in (ROOT / g).iterdir() if p.is_dir())
    bad, seen, done = 0, {}, []
    for f in folders:
        try:
            m, code, words, wrong = load(f)
        except (OSError, ValueError) as e:
            m, wrong = {}, [str(e)]
        if m.get("id") in seen: wrong.append(f"the id is also used by {seen[m['id']]}")
        seen[m.get("id")] = f
        for w in wrong: print(f"{f}: {w}", file=sys.stderr)
        bad += len(wrong)
        if not wrong: done.append((m, code, words))
    if bad: sys.exit(1)
    print(f"{len(done)} packages are in order")
    if a.check: return
    if a.bundle:
        files, digests = bundle(done)
        out = pathlib.Path(a.bundle)
        (out / "packages.json.gz").write_bytes(gzip.compress(files, 9, mtime=0))
        (out / "digests.txt").write_text(digests)
        return
    out = pathlib.Path(a.out)
    out.mkdir(parents=True, exist_ok=True)
    index = []
    for m, code, words in done:
        data = pack(m, code, words, a.key, a.key_id)
        (out / f"{m['id']}.kpkg").write_bytes(data)
        index.append(entry(m, words) | {"file": f"{m['id']}.kpkg", "size": len(data)})
        print(f"{m['id']} {m['version']}: {len(data)} bytes")
    if not a.folders:
        (out / "index.json").write_text(json.dumps({"format": 1, "packages": index}, ensure_ascii=False, indent=1) + "\n", "utf-8")

if __name__ == "__main__":
    main()
