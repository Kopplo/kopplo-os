#!/usr/bin/env python3
"""Tests the integrations against what real devices have answered.

The tests in integrations/<id>/test.json were written together with the integration, so both can hold the same mistake.
Home Assistant's own tests hold answers that owners have recorded from their devices (Apache 2.0). tests/recorded.json
says which recording belongs to which question. This program fetches them (they are not kept here), makes one simulated
device of each, and the test program runs the integration against it.

  python3 tools/recorded.py                       all of them
  python3 tools/recorded.py --only wled,shelly    some of them
  python3 tools/recorded.py --show --only wled    also prints every value that the integration shows
  python3 tools/recorded.py --make folder         only makes the device files (tools/devices.py can be such a device)

It needs the test program: cmake -B build-tests tests && cmake --build build-tests
"""
import argparse, concurrent.futures, copy, json, os, pathlib, re, subprocess, sys, tempfile, urllib.request

ROOT = pathlib.Path(__file__).resolve().parent.parent
LIST = json.loads((ROOT / "tests/recorded.json").read_text())


def text(cache, source, id, file):
    """One recording, as text. source: a folder with Home Assistant's tests/components, or nothing: from GitHub."""
    path = pathlib.PurePosixPath(id) / "fixtures" / file
    if source: return (pathlib.Path(source) / path).read_text()
    kept = cache / LIST["version"] / path
    if not kept.exists():
        url = f"https://raw.githubusercontent.com/home-assistant/core/{LIST['version']}/tests/components/{path}"
        with urllib.request.urlopen(url, timeout=30) as r: data = r.read()
        kept.parent.mkdir(parents=True, exist_ok=True)
        kept.write_bytes(data)
    return kept.read_text()


def body(get, what):
    """what: "file.json", or {"file": ..., "pick": "a/b", "wrap": "data"}, or {"body": ...} for the little that nobody recorded."""
    if isinstance(what, str): what = {"file": what}
    if "file" not in what: return what["body"]
    data = get(what["file"])
    if not what["file"].endswith(".json"): return data
    data = json.loads(data)
    for key in filter(None, what.get("pick", "").split("/")): data = data[int(key) if isinstance(data, list) else key]
    for key in reversed(list(filter(None, what.get("wrap", "").split("/")))): data = [data] if key == "[]" else {key: data}
    return data


def device(get, one):
    """The simulated device: the integration's own test with the recorded answers in front of its own."""
    folder = ROOT / "integrations" / one["id"]
    test = json.loads((folder / "test.json").read_text())
    for key in ("expect", "expect_periods", "changes", "fine"): test.pop(key, None)
    test["settings"] = {**test.get("settings", {}), **one.get("settings", {})}
    for key in ("now", "seconds", "time_zone"):
        if key in one: test[key] = one[key]
    home = next((re.match(r"https?://[^/]+", a["url"]).group() for a in test.get("answers", [])), "")
    answers = []
    for ask, what in one["answers"].items():
        method, _, url = ask.rpartition(" ")
        method, _, asks = method.partition(" ")
        a = {"url": url if url.startswith("http") else home + url, "body": body(get, what)}
        if method: a["method"] = method
        if asks: a["asks"] = asks
        answers.append(a)
    test["answers"] = answers + ([] if one.get("alone") else test.get("answers", []))
    test["expect"] = one.get("expect", {})
    return test


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("--only", default="", help="ids of integrations, with commas")
    p.add_argument("--show", action="store_true", help="print the values")
    p.add_argument("--make", help="make the device files in this folder and stop")
    p.add_argument("--source", help="Home Assistant's tests/components, if you have it")
    p.add_argument("--program", default=str(ROOT / "build-tests/kopplo_tests"))
    p.add_argument("--cache", default=str(ROOT / "build-tests/recorded"))
    o = p.parse_args()
    only = set(filter(None, o.only.split(",")))
    chosen = [d for d in LIST["devices"] if not only or d["id"] in only]
    if not chosen: sys.exit("nothing chosen")
    cache = pathlib.Path(o.cache)
    wanted = {(d["id"], w if isinstance(w, str) else w["file"]) for d in chosen for w in d["answers"].values() if isinstance(w, str) or "file" in w}
    with concurrent.futures.ThreadPoolExecutor(8) as pool: got = dict(zip(wanted, pool.map(lambda w: text(cache, o.source, *w), wanted)))
    with tempfile.TemporaryDirectory() as temporary:
        folder = pathlib.Path(o.make or temporary)
        folder.mkdir(parents=True, exist_ok=True)
        for d in chosen:
            name = re.sub(r"[^A-Za-z0-9]+", "-", d["name"]).strip("-")
            (folder / f"{d['id']}.{name}.json").write_text(json.dumps(device(lambda f: got[d["id"], f], d)))
        if o.make: return print(f"{len(chosen)} devices in {folder}")
        ids = sorted({d["id"] for d in chosen})
        parts = [ids[i::3] for i in range(3) if ids[i::3]]
        env = {**os.environ, "RECORDED": str(folder), **({"SHOW": "1"} if o.show else {})}
        running = [subprocess.Popen([o.program, "package"], env={**env, "ONLY": ",".join(x)}, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True) for x in parts]
        bad = 0
        for r in running:
            for line in r.communicate()[0].splitlines():
                if "FAILED" in line or "\t" in line: print(line)
            bad |= r.returncode
        print(f"{len(chosen)} recorded devices of {len(ids)} integrations: " + ("something failed" if bad else "all right"))
        sys.exit(1 if bad else 0)


if __name__ == "__main__": main()
