#!/usr/bin/env python3
"""Runs the real core on your computer, with the real web page: for developing packages
and the page without a board.

  python3 simulator/simulator.py            builds, then opens http://localhost:8080

http://127.0.0.1:8080 is the same hub as seen from its setup Wi-Fi.

With --screen, http://localhost:8080/screen is the hub's own screen; the mouse is the finger. The
first time this takes a few minutes, to fetch and build LVGL.
"""
import array, base64, http.server, json, pathlib, struct, subprocess, sys, threading, urllib.error, urllib.request, zlib

ROOT = pathlib.Path(__file__).resolve().parent.parent
BUILD = ROOT / "build-simulator"
sys.path.insert(0, str(ROOT / "tools"))
import pack, page

MCP_HEADERS = {"authorization": "Authorization", "mcp_version": "MCP-Protocol-Version", "mcp_method": "Mcp-Method", "mcp_name": "Mcp-Name"}

class NoRedirect(urllib.request.HTTPRedirectHandler):
    def redirect_request(self, *a): return None

divert = None                          # tools/devices.py: sends a question to a simulated device instead, gives (url, headers)

def fetch(r):
    url, more = divert(r["url"]) if divert else (r["url"], {})
    req = urllib.request.Request(url, method=r["method"], headers={"User-Agent": "KopploOS", **r["headers"], **more},
                                 data=base64.b64decode(r["body"]) or None)
    opener = urllib.request.build_opener(NoRedirect, *([urllib.request.ProxyHandler({})] if divert else []))
    try:
        with opener.open(req, timeout=r["timeout"]) as a:
            status, body, head = a.status, a.read(r["max_body"] + 1), a.headers
    except urllib.error.HTTPError as e:
        status, body, head = e.code, e.read(r["max_body"] + 1), e.headers
    except Exception as e:
        return {"status": 0, "body": [], "error": str(e)}
    if len(body) > r["max_body"]:
        return {"status": 0, "body": [], "error": "the answer is too large"}
    return {"status": status, "body": [base64.b64encode(body[i:i + 45000]).decode() for i in range(0, len(body), 45000)], "error": "", "headers": {k: "\n".join(head.get_all(k)) for k in r["keep"] if head.get(k)}}

def png(width, height, rgb565):
    """The picture as a PNG file, made with nothing but Python."""
    a = array.array("H", rgb565)
    red, green, blue = ([x * 255 // top for x in range(top + 1)] for top in (31, 63, 31))
    out = bytearray(3 * len(a))
    out[0::3] = bytes(red[p >> 11] for p in a)
    out[1::3] = bytes(green[p >> 5 & 63] for p in a)
    out[2::3] = bytes(blue[p & 31] for p in a)
    rows = b"".join(b"\0" + out[y * width * 3:(y + 1) * width * 3] for y in range(height))
    part = lambda kind, data: struct.pack(">I", len(data)) + kind + data + struct.pack(">I", zlib.crc32(kind + data))
    return b"\x89PNG\r\n\x1a\n" + part(b"IHDR", struct.pack(">2I5B", width, height, 8, 2, 0, 0, 0)) + part(b"IDAT", zlib.compress(rows, 1)) + part(b"IEND", b"")

SCREEN = """<!DOCTYPE html><meta charset="utf-8"><title>Kopplo OS screen</title><body style="margin:0;background:#333"><img id="i" draggable="false" style="display:block;margin:2vh auto;max-width:96vw;max-height:96vh;touch-action:none">
<script>const i = document.getElementById('i'); let down = false;
const touch = e => { const r = i.getBoundingClientRect(); fetch(`/screen/touch?${+down},${Math.round((e.clientX - r.left) / r.width * i.naturalWidth)},${Math.round((e.clientY - r.top) / r.height * i.naturalHeight)}`); };
i.onpointerdown = e => { down = true; touch(e); }; i.onpointermove = e => down && touch(e); onpointerup = e => { if (down) { down = false; touch(e); } };
(async () => { for (;;) { const r = await fetch('/screen/picture.png'), u = URL.createObjectURL(await r.blob()), light = r.headers.get('X-Light'); await new Promise(f => { i.onload = i.onerror = f; i.src = u; }); URL.revokeObjectURL(u); i.style.filter = `brightness(${light > 0 ? .3 + light / 140 : 0})`; await new Promise(f => setTimeout(f, 80)); } })();
</script>"""

class Hub:
    """Talks JSON lines with the C++ program."""
    def __init__(self, data, env=None):
        parts, digests = pack.shipped()
        folder = pathlib.Path(data).parent / "packages"
        folder.mkdir(exist_ok=True)
        for name, d in parts.items(): (folder / f"{name}.json").write_bytes(d)
        self.p = subprocess.Popen([BUILD / "kopplo_simulator", data, digests, page.screen()], stdin=subprocess.PIPE, stdout=subprocess.PIPE, stderr=None if env is None else subprocess.DEVNULL, text=True, env=env)
        self.lock, self.waiting, self.n = threading.Lock(), {}, 0
        threading.Thread(target=self.read, daemon=True).start()

    def send(self, d):
        with self.lock:
            self.p.stdin.write(json.dumps(d) + "\n")
            self.p.stdin.flush()

    def read(self):
        for line in self.p.stdout:
            d = json.loads(line)
            if d["kind"] == "http":
                threading.Thread(target=lambda d=d: self.send({"kind": "http", "id": d["id"], **fetch(d)}), daemon=True).start()
            else:
                w = self.waiting.pop(d["id"])
                w[1] = d
                w[0].set()

    def call(self, d):
        with self.lock:
            self.n += 1
            n = self.n
        w = self.waiting[n] = [threading.Event(), None]
        self.send({"kind": "api", **d, "id": n})
        if not w[0].wait(20):
            raise TimeoutError
        w[1]["body"] = b"".join(base64.b64decode(x) for x in w[1].get("body") or []).decode()
        return w[1]

class Web(http.server.BaseHTTPRequestHandler):
    def log_message(self, *a): pass

    def handle_one(self):
        length = int(self.headers.get("Content-Length") or 0)
        body = self.rfile.read(length).decode()
        host = self.headers.get("Host") or ""
        if self.path in ("/api/hello", "/packages.json") or self.path.startswith("/packages/"):
            data = b'{"kopplo":true,"home":true}' if self.path == "/api/hello" else pack.shipped()[0].get(self.path[10:-5] if self.path.startswith("/packages/") else "index", b"{}")
            self.send_response(200)
            self.send_header("Content-Type", "application/json")
            if self.path == "/api/hello": self.send_header("Access-Control-Allow-Origin", "*")
        elif WITH_SCREEN and self.path == "/screen":
            data = SCREEN.encode()
            self.send_response(200)
            self.send_header("Content-Type", "text/html; charset=utf-8")
        elif WITH_SCREEN and self.path.startswith("/screen/"):
            down, x, y = map(int, self.path.split("?")[1].split(",")) if "?" in self.path else (0, None, None)
            a = hub.call({"kind": "screen", "down": bool(down), "x": x, "y": y, "picture": x is None})
            data = png(a["width"], a["height"], base64.b64decode(a["picture"])) if x is None else b""
            self.send_response(200)
            self.send_header("Content-Type", "image/png")
            self.send_header("X-Light", a["light"])
        elif not self.path.startswith(("/api/", "/mcp")):
            data = page.build()
            self.send_response(200)
            self.send_header("Content-Type", "text/html; charset=utf-8")
        else:
            token = next((c.split("=", 1)[1] for c in (self.headers.get("Cookie") or "").split("; ") if c.startswith("kopplo=")), "")
            a = hub.call({"method": self.command, "path": self.path, "body": body, "token": token, "host": host,
                          "origin": self.headers.get("Origin") or "", **{k: self.headers.get(h) or "" for k, h in MCP_HEADERS.items()}, "setup_network": host.startswith("127.")})
            data = a["body"].encode()
            self.send_response(a["status"])
            self.send_header("Content-Type", "application/json")
            if a["new_token"] or a["clear_token"]:
                self.send_header("Set-Cookie", f"kopplo={a['new_token']}; Path=/; HttpOnly; SameSite=Strict")
        self.send_header("Content-Length", str(len(data)))
        self.end_headers()
        self.wfile.write(data)
    do_GET = do_POST = do_PUT = do_DELETE = handle_one

WITH_SCREEN = "--screen" in sys.argv

def build():
    subprocess.run(["cmake", "-S", ROOT / "simulator", "-B", BUILD, "-DCMAKE_BUILD_TYPE=Release", f"-DSCREEN={'ON' if WITH_SCREEN else 'OFF'}"], check=True, stdout=subprocess.DEVNULL)
    subprocess.run(["cmake", "--build", BUILD, "-j"], check=True, stdout=subprocess.DEVNULL)

if __name__ == "__main__":
    arguments = [a for a in sys.argv[1:] if a != "--screen"]
    data = pathlib.Path(arguments[0] if arguments else BUILD / "data")
    build()
    data.mkdir(parents=True, exist_ok=True)
    hub = Hub(data)
    print("Kopplo OS simulator: http://localhost:8080", flush=True)
    http.server.ThreadingHTTPServer(("127.0.0.1", 8080), Web).serve_forever()
