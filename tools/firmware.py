#!/usr/bin/env python3
"""Describe and sign a built firmware, for the hubs that update over the network.

  firmware.py m5stack_tab5 --key key.pem --key-id 1 -o folder

Reads dist/kopplo-os-<version>-<board>.bin. The folder gets that file and <board>.txt: "KFW1 <key id> <signature>" and,
on the lines after it, the JSON that is signed (ECDSA P-256 with SHA-256, uses openssl). There is no unsigned variant:
a hub installs only what Kopplo has signed.
"""
import argparse, hashlib, json, pathlib, shutil, subprocess, sys

ROOT = pathlib.Path(__file__).resolve().parent.parent

def main():
    a = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    a.add_argument("board")
    a.add_argument("--key", required=True)
    a.add_argument("--key-id", type=int, default=1)
    a.add_argument("--bin", type=pathlib.Path)
    a.add_argument("-o", "--out", type=pathlib.Path, required=True)
    a = a.parse_args()
    version = (ROOT / "version.txt").read_text("utf-8").strip()
    file = a.bin or ROOT / "dist" / f"kopplo-os-{version}-{a.board}.bin"
    data = file.read_bytes()
    # The app description is 32 bytes into the file: a header of 24 bytes and one of 8, then a magic number.
    if data[0] != 0xE9 or data[32:36] != b"\x32\x54\xcd\xab": sys.exit(f"{file} is not a firmware")
    inside = data[48:80].split(b"\0")[0].decode()
    if inside != version: sys.exit(f"{file} holds version {inside}, version.txt says {version}")
    name = f"kopplo-os-{version}-{a.board}.bin"
    body = json.dumps({"board": a.board, "version": version, "size": len(data), "sha256": hashlib.sha256(data).hexdigest(), "file": name}, separators=(",", ":")).encode()
    signature = subprocess.run(["openssl", "dgst", "-sha256", "-sign", a.key], input=body, check=True, stdout=subprocess.PIPE).stdout.hex()
    a.out.mkdir(parents=True, exist_ok=True)
    shutil.copy(file, a.out / name)
    (a.out / f"{a.board}.txt").write_bytes(f"KFW1 {a.key_id} {signature}\n".encode() + body)
    print(f"{name}: {len(data)} bytes")

if __name__ == "__main__":
    main()
