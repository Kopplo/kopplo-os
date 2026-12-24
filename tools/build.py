#!/usr/bin/env python3
"""Build the firmware for one board. Needs an ESP-IDF 5.5 terminal (idf.py must work).

  python tools/build.py m5stack_tab5

Result: dist/kopplo-os-<version>-<board>.bin       to update over the network or at 0x20000
        dist/kopplo-os-<version>-<board>-full.bin  everything, to flash an empty board at 0x0
"""
import json, os, pathlib, re, shutil, subprocess, sys

root = pathlib.Path(__file__).resolve().parent.parent
boards = sorted(p.stem for p in (root / "boards").glob("*.defaults"))
if len(sys.argv) < 2 or sys.argv[1] not in boards:
    sys.exit("Boards: " + ", ".join(boards))
board, extra = sys.argv[1], sys.argv[2:]
build = root / f"build-{board}"
target = next(l.split('"')[1] for l in (root / f"boards/{board}.defaults").read_text("utf-8").splitlines() if l.startswith("CONFIG_IDF_TARGET="))
# ESP-IDF keeps its first settings for ever; ours should count as soon as they change.
settings = "".join((root / f).read_text("utf-8") for f in ("sdkconfig.defaults", f"boards/{board}.defaults"))
used = build / "defaults.used"
if (build / "sdkconfig").exists() and not (used.exists() and used.read_text("utf-8") == settings):
    (build / "sdkconfig").unlink()
if build.exists():
    used.write_text(settings, "utf-8")
subprocess.run([sys.executable, os.path.join(os.environ["IDF_PATH"], "tools", "idf.py"), "-B", str(build), f"-DSDKCONFIG={build / 'sdkconfig'}",
                f"-DIDF_TARGET={target}", f"-DSDKCONFIG_DEFAULTS=sdkconfig.defaults;boards/{board}.defaults",
                "-DKOPPLO_SCREEN_TEST=0", "-DKOPPLO_TEST_KEY=", "-DKOPPLO_TEST_CRASH=0", "-DKOPPLO_TEST_BLUETOOTH=0",      # CMake remembers them from the last time
                *extra, "build"], cwd=root, check=True)
dist = root / "dist"
dist.mkdir(exist_ok=True)
name = f"kopplo-os-{(root / 'version.txt').read_text().strip()}-{board}"
shutil.copy(build / "kopplo-os.bin", dist / f"{name}.bin")
flash = json.loads((build / "flasher_args.json").read_text())
files = [x for addr, f in sorted(flash["flash_files"].items(), key=lambda t: int(t[0], 16)) for x in (addr, str(build / f))]
subprocess.run([sys.executable, "-m", "esptool", "--chip", target, "merge_bin", "-o", str(dist / f"{name}-full.bin"), *flash["write_flash_args"], *files], check=True)
# The Wi-Fi chip and the screen need the fast memory. When it was nearly full, the hub lost its Wi-Fi: see docs/architecture.md.
MOST_FAST_KB = 230
if int(re.search(r"^CONFIG_SPIRAM_MALLOC_ALWAYSINTERNAL=(\d+)", (build / "sdkconfig").read_text("utf-8"), re.M)[1]) > 64:
    sys.exit("CONFIG_SPIRAM_MALLOC_ALWAYSINTERNAL must be small, otherwise a large home fills the fast memory")
def sizes(form):                                       # newer versions of the tool say "json2", older ones "json"
    r = subprocess.run([sys.executable, "-m", "esp_idf_size", "--format", form, str(build / "kopplo-os.map")], stdout=subprocess.PIPE, stderr=subprocess.DEVNULL)
    return json.loads(r.stdout) if r.returncode == 0 else None
new = sizes("json2")
fast = (next(x["used"] for x in new["layout"] if x["name"] == "DIRAM") if new else sizes("json")["used_diram"]) // 1024
print(f"Fast memory taken from the start: {fast} KB of at most {MOST_FAST_KB}")
if fast > MOST_FAST_KB: sys.exit("This version takes too much of the fast memory")
print("Done:", dist / f"{name}.bin")
