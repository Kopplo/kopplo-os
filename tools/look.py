#!/usr/bin/env python3
"""The web page with the numbers of the simulated home, for looking at it and for pictures.

  mkdir -p /tmp/dump && DUMP=/tmp/dump HOME_DAYS=8 <build>/kopplo_tests "whole home"
  python3 tools/look.py /tmp/dump [port]          then open http://127.0.0.1:8090

Nothing can be changed: what the page sends is shown here and answered with "ok".
"""
import http.server
import json
import pathlib
import sys
import urllib.parse

ROOT = pathlib.Path(__file__).resolve().parent.parent
DUMP = pathlib.Path(sys.argv[1])


class Page(http.server.BaseHTTPRequestHandler):
    def answer(self, body, kind="application/json", code=200):
        self.send_response(code)
        self.send_header("Content-Type", kind)
        self.send_header("Content-Length", str(len(body)))
        self.end_headers()
        self.wfile.write(body)

    def do_GET(self):
        path = urllib.parse.unquote(self.path)
        if not path.startswith("/api/"):
            return self.answer((ROOT / "web" / "index.html").read_bytes(), "text/html; charset=utf-8")
        name = path[5:]
        if name.startswith("live?"):
            name = "live?4294967295"
        file = DUMP / (name + ".json")
        if name == "hub":
            hub = json.loads(file.read_bytes())
            hub.update(ready=True, setup=False, name="Home")
            return self.answer(json.dumps(hub).encode())
        if "/" in name or not file.is_file():
            return self.answer(b'{"error":"Not in the dump"}', code=404)
        self.answer(file.read_bytes())

    def other(self):
        body = self.rfile.read(int(self.headers.get("Content-Length") or 0))
        print(self.command, self.path, body.decode(errors="replace")[:2000], flush=True)
        self.answer(b'{"ok":true}')

    do_POST = do_PUT = do_DELETE = other

    def log_message(self, *args):
        pass


if __name__ == "__main__":
    port = int(sys.argv[2]) if len(sys.argv) > 2 else 8090
    http.server.ThreadingHTTPServer(("127.0.0.1", port), Page).serve_forever()
