#!/usr/bin/env python3
"""Turn a package folder into one .kpkg file.

  pack.py packages/open_meteo -o dist                      unsigned ("own" package)
  pack.py packages/* -o dist --key key.pem --key-id 1      signed (ECDSA P-256, uses openssl)
"""
import argparse, json, pathlib, subprocess, sys

def pack(folder, key, key_id):
    folder = pathlib.Path(folder)
    manifest = json.loads((folder / "manifest.json").read_text("utf-8"))
    if manifest["id"] != folder.name:
        sys.exit(f"{folder}: the folder name and the id differ")
    body = json.dumps({"manifest": manifest, "code": (folder / "main.lua").read_text("utf-8")},
                      ensure_ascii=False, separators=(",", ":")).encode()
    sig = "-"
    if key:
        sig = subprocess.run(["openssl", "dgst", "-sha256", "-sign", key], input=body, check=True,
                             stdout=subprocess.PIPE).stdout.hex()
    return manifest, f"KPKG1 {key_id if key else 0} {sig}\n".encode() + body

if __name__ == "__main__":
    a = argparse.ArgumentParser()
    a.add_argument("folders", nargs="+")
    a.add_argument("-o", "--out", default="dist")
    a.add_argument("--key")
    a.add_argument("--key-id", type=int, default=1)
    a = a.parse_args()
    out = pathlib.Path(a.out)
    out.mkdir(parents=True, exist_ok=True)
    index = []
    for f in a.folders:
        m, data = pack(f, a.key, a.key_id)
        (out / f"{m['id']}.kpkg").write_bytes(data)
        index.append({k: m[k] for k in ("id", "type", "name", "version", "description") if k in m} | {"file": f"{m['id']}.kpkg", "size": len(data)})
        print(f"{m['id']} {m['version']}: {len(data)} bytes")
    (out / "index.json").write_text(json.dumps({"packages": index}, ensure_ascii=False, indent=1) + "\n", "utf-8")
