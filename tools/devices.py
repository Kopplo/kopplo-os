#!/usr/bin/env python3
"""Simulated devices on a real network: this program is the device, and the hub talks to it as it would to the real one.

  python3 tools/devices.py --check                      every integration against its simulated device
  python3 tools/devices.py --check --only shelly,deye   some of them
  python3 tools/devices.py --check --recorded folder    against device files from tools/recorded.py --make folder
  python3 tools/devices.py --at 192.168.1.10 shelly     is a Shelly at this computer's own address, until Ctrl-C,
                                                        for a hub that runs on a board

A device is described by integrations/<id>/test.json, see docs/packages.md: what it answers to HTTP, its Modbus registers,
what it says on a connection of its own, a Bluetooth signal or a charger that calls the hub. Here they are given real doors:
HTTP (also with a password), Modbus TCP and RTU over TCP, TCP, UDP, WebSocket, ESPHome, MQTT and OCPP.

--check starts the hub's real core (simulator/), adds the packages through the hub's own web interface, compares every value,
changes what can be changed and looks at what the device got. Each device has an address of its own in 10.77.0.0/16 on this
computer only; that needs Linux and root. A service on the internet is a device here too: nothing leaves this computer.
"""
import argparse, base64, collections, hashlib, http.server, json, os, pathlib, re, secrets, shutil, socket, socketserver, struct, subprocess, sys, tempfile, threading, time, urllib.parse

ROOT = pathlib.Path(__file__).resolve().parent.parent
sys.path[:0] = [str(ROOT / "simulator"), str(ROOT / "tools")]
import pack

PRIVATE = re.compile(r"\b(?:192\.168|10\.\d+|172\.(?:1[6-9]|2\d|3[01]))\.\d+\.\d+\b")


class Device:
    """One device file. `heard` is what the hub has sent to it."""
    def __init__(self, id, test, at, name=""):
        self.id, self.name = id, name
        text = json.dumps(test)
        self.test = json.loads(PRIVATE.sub(lambda m: at(m.group()), text) if at else text)
        self.heard, self.missing, self.nonces, self.servers = [], [], {}, []
        self.registers = {}
        for table in ("coils", "discrete_inputs", "registers", "input_registers"):
            self.registers[table] = {int(a) + i: v for a, l in self.test.get(table, {}).items() for i, v in enumerate(l)}
        self.kept = dict(self.test.get("mqtt", {}))

    def bytes(self, text): return bytes.fromhex(text) if self.test.get("hex") else text.encode()

    def answer(self, method, url, body, headers):
        """Status, body and headers for a question over HTTP."""
        address = urllib.parse.urlsplit(url).hostname
        password = self.test.get("login", {}).get(address)
        if password and not url.endswith("/shelly") and not self.allowed(address, password, method, url, headers):
            self.nonces[address] = secrets.token_hex(8)
            return 401, b"", {"WWW-Authenticate": f'Digest qop="auth", realm="{address}", nonce="{self.nonces[address]}", algorithm=SHA-256'}
        self.heard.append(("http", method, url, body))
        for a in self.test.get("answers", []):
            if not url.startswith(a["url"]) or method != a.get("method", "GET") or a.get("asks", "").encode() not in body: continue
            out = bytes.fromhex(a["hex"]) if "hex" in a else a["body"].encode() if isinstance(a.get("body"), str) else json.dumps(a.get("body")).encode()
            return a.get("status", 200), out, a.get("headers", {})
        self.missing.append(f"{method} {url}")
        return 404, b"", {}

    def allowed(self, address, password, method, url, headers):
        """The login of Shelly's second generation and others: only who knows the password can count this out."""
        got = dict(re.findall(r'(\w+)="?([^",]+)"?', headers.get("Authorization") or ""))
        if got.get("nonce") != self.nonces.get(address): return False
        def mix(*x): return hashlib.sha256(":".join(x).encode()).hexdigest()
        where = urllib.parse.urlsplit(url)
        path = where.path + ("?" + where.query if where.query else "")
        return got.get("uri") == path and got.get("response") == mix(mix("admin", address, password), got["nonce"], got.get("nc", ""), got.get("cnonce", ""), "auth", mix(method, path))

    def modbus(self, unit, data):
        """The answer to a question about registers, without unit and checksum."""
        function = data[0]
        refuse = lambda code: bytes([function | 0x80, code])
        if self.test.get("unit") not in (None, unit): return refuse(11)
        start, count = struct.unpack(">HH", data[1:5])
        if function in (5, 6, 15, 16):
            values = [count] if function in (5, 6) else list(struct.unpack(f">{count}H", data[6:])) if function == 16 else [data[6 + i // 8] >> i % 8 & 1 for i in range(count)]
            for i, v in enumerate(values): self.heard.append(("register", start + i, (v != 0) * 1 if function == 5 else v))
            return data[:5]
        table = self.registers[{1: "coils", 2: "discrete_inputs", 3: "registers", 4: "input_registers"}[function]]
        if not any(start + i in table for i in range(count)): return refuse(2)
        values = [table.get(start + i, 0) & 0xFFFF for i in range(count)]
        if function < 3: out = bytes(sum((values[i + n] != 0) << n for n in range(8) if i + n < count) for i in range(0, count, 8))
        else: out = struct.pack(f">{count}H", *values)
        return bytes([function, len(out)]) + out

    def said(self, data, kind=0):
        """What comes back on a connection of its own: a list of (kind, bytes), and whether the device then hangs up."""
        self.heard.append(("told", kind, data))
        if "esphome" in self.test: return [(k, bytes.fromhex(b)) for k, b in self.test["esphome"].get(str(kind), [])], False
        # Several questions may arrive as one piece: the next one begins after the end of a line.
        told, at, talk = [], 0, [(self.bytes(k), self.bytes(v)) for k, v in self.test.get("talk", {}).items()]
        while at < len(data):
            begin, out = next(((k, v) for k, v in talk if data.startswith(k, at)), (b"", b""))
            if out: told.append((kind, out))
            if kind: break
            if self.test.get("hex"):
                if not begin: break
                at += len(begin)
                continue
            end = re.compile(rb"[\r\n]+").search(data, at + len(begin))
            at = end.end() if end else len(data)
        return told, bool(told) and self.test.get("closes", False)


def crc(data):
    c = 0xFFFF
    for b in data:
        c ^= b
        for _ in range(8): c = c >> 1 ^ (0xA001 if c & 1 else 0)
    return struct.pack("<H", c)


class Room(socketserver.ThreadingTCPServer):
    allow_reuse_address, daemon_threads, request_queue_size = True, True, 32
    def handle_error(self, request, address): pass


def door(kind, device):
    """A handler for one door of a device."""
    class Door(socketserver.BaseRequestHandler):
        def exactly(self, n):
            out = b""
            while len(out) < n:
                more = self.request.recv(n - len(out))
                if not more: raise ConnectionError
                out += more
            return out

        def handle(self):
            try: getattr(self, kind)()
            except (ConnectionError, TimeoutError, OSError): pass

        def modbus(self):
            while True:
                number, _, size = struct.unpack(">HHH", self.exactly(6))
                unit, *data = self.exactly(size)
                out = device.modbus(unit, bytes(data))
                self.request.sendall(struct.pack(">HHHB", number, 0, len(out) + 1, unit) + out)

        def rtu(self):
            while True:
                head = self.exactly(7)
                rest = 1 if head[1] < 15 else head[6] + 2
                data = head + self.exactly(rest)
                if crc(data[:-2]) != data[-2:]: raise ConnectionError
                out = data[:1] + device.modbus(data[0], data[1:-2])
                self.request.sendall(out + crc(out))

        def tcp(self):
            if "mqtt" in device.test: return self.mqtt()
            self.request.sendall(device.test.get("stream", "").encode())
            while data := self.request.recv(65536):
                out, ends = device.said(data)
                for _, b in out: self.request.sendall(b)
                if ends: return

        def esphome(self):
            def number():
                n = shift = 0
                while True:
                    b = self.exactly(1)[0]
                    n |= (b & 127) << shift
                    shift += 7
                    if b < 128: return n
            def packed(n):
                out = b""
                while True:
                    out += bytes([n & 127 | (128 if n > 127 else 0)])
                    n >>= 7
                    if not n: return out
            while True:
                if self.exactly(1) != b"\0": raise ConnectionError      # without encryption
                size, kind = number(), number()
                for k, b in device.said(self.exactly(size), kind)[0]: self.request.sendall(b"\0" + packed(len(b)) + packed(k) + b)

        def websocket(self):
            head = b""
            while b"\r\n\r\n" not in head: head += self.exactly(1)
            key = re.search(rb"(?i)sec-websocket-key: *(\S+)", head).group(1)
            accept = base64.b64encode(hashlib.sha1(key + b"258EAFA5-E914-47DA-95CA-C5AB0DC85B11").digest())
            self.request.sendall(b"HTTP/1.1 101 Switching Protocols\r\nUpgrade: websocket\r\nConnection: Upgrade\r\nSec-WebSocket-Accept: " + accept + b"\r\n\r\n")
            while True:
                kind, data = read_frame(self.exactly)
                if kind == 8: return
                if kind == 9: self.request.sendall(frame(10, data))
                elif kind < 3:
                    for _, b in device.said(data, kind)[0]: self.request.sendall(frame(1, b))

        def mqtt(self):
            text = lambda b: struct.pack(">H", len(b)) + b
            def packet(first, b):
                n, size = len(b), b""
                while True:
                    size += bytes([n & 127 | (128 if n > 127 else 0)])
                    n >>= 7
                    if not n: break
                self.request.sendall(bytes([first]) + size + b)
            while True:
                first, n, shift = self.exactly(1)[0], 0, 0
                while True:
                    b = self.exactly(1)[0]
                    n |= (b & 127) << shift
                    shift += 7
                    if b < 128: break
                b = self.exactly(n)
                if first >> 4 == 1: packet(0x20, b"\0\0")
                elif first >> 4 == 12: packet(0xD0, b"")
                elif first >> 4 == 3:
                    size = struct.unpack(">H", b[:2])[0]
                    device.heard.append(("published", b[2:2 + size].decode(), b[2 + size + (2 if first & 6 else 0):].decode()))
                elif first >> 4 == 8:
                    at, wanted = 2, []
                    while at < len(b):
                        size = struct.unpack(">H", b[at:at + 2])[0]
                        wanted.append(b[at + 2:at + 2 + size].decode())
                        at += 3 + size
                    packet(0x90, b[:2] + bytes(len(wanted)))
                    for w in wanted:
                        like = re.compile("^" + re.escape(w).replace(r"\+", "[^/]*").replace("/\\#", "(/.*)?").replace("\\#", ".*") + "$")
                        for topic, v in device.kept.items():
                            if like.match(topic): packet(0x31, text(topic.encode()) + (v if isinstance(v, str) else json.dumps(v)).encode())
    return Door


def frame(kind, data, masked=False):
    n = len(data)
    size = bytes([n]) if n < 126 else b"\x7e" + struct.pack(">H", n) if n < 65536 else b"\x7f" + struct.pack(">Q", n)
    if not masked: return bytes([0x80 | kind]) + size + data
    mask = secrets.token_bytes(4)
    return bytes([0x80 | kind, size[0] | 0x80]) + size[1:] + mask + bytes(b ^ mask[i % 4] for i, b in enumerate(data))


def read_frame(exactly):
    first, n = exactly(2)
    masked, n = n & 128, n & 127
    if n == 126: n = struct.unpack(">H", exactly(2))[0]
    elif n == 127: n = struct.unpack(">Q", exactly(8))[0]
    mask = exactly(4) if masked else b"\0\0\0\0"
    return first & 15, bytes(b ^ mask[i % 4] for i, b in enumerate(exactly(n)))


def web(find):
    """A web server; find(url) gives the device and the address that its file knows."""
    class Web(http.server.BaseHTTPRequestHandler):
        protocol_version = "HTTP/1.1"
        def log_message(self, *a): pass
        def any(self):
            body = self.rfile.read(int(self.headers.get("Content-Length") or 0))
            device, url = find(self.headers.get("X-Device-Url"), self.path)
            status, out, more = device.answer(self.command, url, body, self.headers)
            self.send_response(status)
            for k, v in more.items():
                for one in v.split("\n"): self.send_header(k, one)
            self.send_header("Content-Length", str(len(out)))
            self.end_headers()
            self.wfile.write(out)
        do_GET = do_POST = do_PUT = do_DELETE = do_PATCH = any
    return Web


class Charger(threading.Thread):
    """A charger that calls the hub and speaks OCPP, "visitor" in the device file."""
    def __init__(self, device, hub, port):
        super().__init__(daemon=True)
        self.device, self.hub, self.port, self.n, self.transaction, self.stop = device, hub, port, 0, 4711, False
    def say(self, messages):
        for action, content in messages:
            self.n += 1
            content = {k: self.transaction if k == "transactionId" and v == -1 else v for k, v in content.items()}
            self.s.sendall(frame(1, json.dumps([2, f"v{self.n}", action, content]).encode(), True))
            time.sleep(.05)
    def run(self):
        v = self.device.test["visitor"]
        while not self.stop:
            try:
                self.s = socket.create_connection((self.hub, self.port), 2)
                self.s.settimeout(120)
                self.s.sendall(f"GET {v['path']} HTTP/1.1\r\nHost: {self.hub}\r\nUpgrade: websocket\r\nConnection: Upgrade\r\nSec-WebSocket-Key: a29wcGxvLXNpbXVsYXRlZA==\r\nSec-WebSocket-Version: 13\r\nSec-WebSocket-Protocol: ocpp1.6\r\n\r\n".encode())
                def exactly(n):
                    out = b""
                    while len(out) < n:
                        more = self.s.recv(n - len(out))
                        if not more: raise ConnectionError
                        out += more
                    return out
                head = b""
                while b"\r\n\r\n" not in head: head += exactly(1)
                if b" 101 " not in head: raise ConnectionError
                self.say(v["says"])
                while True:
                    kind, data = read_frame(exactly)
                    if kind == 9: self.s.sendall(frame(10, data, True))
                    if kind != 1: continue
                    m = json.loads(data)
                    if m[0] == 3 and isinstance(m[2].get("transactionId"), int): self.transaction = m[2]["transactionId"]
                    if m[0] != 2: continue
                    self.device.heard.append(("published", m[2], json.dumps(m[3])))
                    self.s.sendall(frame(1, json.dumps([3, m[1], v.get("answers", {}).get(m[2], {"status": "Accepted"})]).encode(), True))
                    self.say(v.get("after", {}).get(m[2], []))
            except OSError: time.sleep(1)


def advert(x):
    """A Bluetooth signal as the radio chip gives it to the hub."""
    data, number = bytes.fromhex(x.get("data", "")), x.get("service", x.get("company", 0))
    parts = b"\2\1\6" + bytes([len(data) + 3, 0xFF if "company" in x else 0x16]) + struct.pack("<H", number) + data
    if x.get("name"): parts += bytes([len(x["name"]) + 1, 9]) + x["name"].encode()
    return bytes([4, 62, 12 + len(parts), 2, 1, 0, 0]) + bytes.fromhex(x["address"])[::-1] + bytes([len(parts)]) + parts + struct.pack("b", x.get("rssi", -60))


def doors(program, files):
    """Asks the hub's test program which doors the packages will knock on: {id: [(kind, host, port, unit)]}."""
    out = collections.defaultdict(list)
    ids = sorted(files)
    with tempfile.TemporaryDirectory() as folder:
        for id, test in files.items(): pathlib.Path(folder, f"{id}.x.json").write_text(json.dumps(test))
        parts = [ids[i::4] for i in range(4) if ids[i::4]]
        running = [subprocess.Popen([program, "package"], env={**os.environ, "RECORDED": folder, "DOORS": "1", "ONLY": ",".join(p)}, stdout=subprocess.PIPE, text=True) for p in parts]
        for r in running:
            for line in r.communicate()[0].splitlines():
                if line.startswith("DOOR\t"):
                    _, id, kind, host, port, *unit = line.split("\t")
                    out[id].append((kind, host, int(port)))
    return out


def open_doors(device, wanted, at, everywhere=""):
    """Starts the servers of a device. at: the address in the file to the one here."""
    done = set()
    for a in device.test.get("answers", []):
        u = urllib.parse.urlsplit(a["url"])
        if not PRIVATE.fullmatch(u.hostname or "") : continue
        where = (everywhere or u.hostname, u.port or (443 if u.scheme == "https" else 80))
        if where in done: continue
        done.add(where)
        base = f"{u.scheme}://{u.netloc}"
        s = http.server.ThreadingHTTPServer(where, web(lambda _, path, base=base: (device, base + path)))
        s.daemon_threads = True
        device.servers.append(s)
    for kind, host, port in wanted:
        if kind == "listen" or not PRIVATE.fullmatch(host): continue
        where = (everywhere or (at(host) if at else host), port)
        if (kind, *where) in done or where in done and kind != "udp": continue
        done.add((kind, *where))
        if kind == "udp":
            class Post(socketserver.BaseRequestHandler):
                def handle(self):
                    for _, b in device.said(self.request[0])[0]: self.request[1].sendto(b, self.client_address)
            s = socketserver.ThreadingUDPServer(where, Post)
        else: s = Room(where, door(kind, device))
        device.servers.append(s)
    for s in device.servers: threading.Thread(target=s.serve_forever, args=(.2,), daemon=True).start()


def shut(device):
    for s in device.servers: s.shutdown(); s.server_close()


def own_network():
    """10.77.0.0/16 belongs to this computer, and to nobody else."""
    import fcntl
    with socket.socket(socket.AF_INET, socket.SOCK_DGRAM) as s:
        name = b"lo:77".ljust(16, b"\0")
        for what, address in ((0x8916, "10.77.0.1"), (0x891C, "255.255.0.0")):
            fcntl.ioctl(s, what, name + struct.pack("HH4s8x", socket.AF_INET, 0, socket.inet_aton(address)))


def same(want, got):
    if isinstance(want, bool) or isinstance(got, bool) or want is None: return want is got
    if isinstance(want, (int, float)): return isinstance(got, (int, float)) and abs(want - got) <= max(abs(want) * 1e-5, 1e-3)
    return want == got


class Hub:
    """The hub's real core as a program, spoken to as the web page does."""
    def __init__(self, folder, start=0, zone="UTC0"):
        import simulator
        self.simulator, self.cloud = simulator, {}
        env = {**os.environ, "KOPPLO_AIR": "1", **({"KOPPLO_START": str(start)} if start else {})}
        data = pathlib.Path(folder) / "data"
        data.mkdir(parents=True)
        self.hub = simulator.Hub(data, env)
        self.token = self.hub.call({"method": "POST", "path": "/api/setup", "body": '{"password":"a simulated home"}', "host": "192.168.1.2"})["new_token"]
        self.ask("PUT", "/api/hub", {"name": "Simulated", "country": "SE", "time_zone": zone})
    def ask(self, method, path, body=None):
        a = self.hub.call({"method": method, "path": path, "body": body if isinstance(body, str) else json.dumps(body) if body is not None else "", "token": self.token, "host": "192.168.1.2"})
        try: out = json.loads(a["body"] or "null")
        except ValueError: out = a["body"]
        return a["status"], out
    def add(self, id):
        folder = next(ROOT / g / id for g in ("integrations", "addons") if (ROOT / g / id).is_dir())
        m, code, words, _ = pack.load(folder)
        return self.ask("POST", "/api/packages?own=1", pack.pack(m, code, words, None, 0).decode())
    def values(self):
        status, out = self.ask("GET", "/api/entities")
        if status != 200 or out is None: sys.exit(f"The hub gives no values: {status} {out}")
        return {e["id"]: e for e in out}
    def air(self, packet): self.hub.send({"kind": "air", "id": 0, "packet": base64.b64encode(packet).decode()})
    def stop(self):
        self.hub.p.stdin.close()
        self.hub.p.wait(5)


def got_it(device, before, x):
    """Whether the device was told what a change should tell it. An empty text: yes."""
    heard = device.heard[before:]
    def is_in(want, text):
        try: d = json.loads(text)
        except ValueError: return False
        return isinstance(d, dict) and all(k in d and (d[k] == v or same(v, d[k])) for k, v in want.items())
    if w := x.get("sends"):
        for h in heard:
            if h[0] != "http" or h[1] != w.get("method", "POST") or not h[2].startswith(w["url"]): continue
            if not w.get("body") or (h[3] == w["body"].encode() if isinstance(w["body"], str) else is_in(w["body"], h[3])):
                if "hex" not in w or h[3] == bytes.fromhex(w["hex"]): return ""
        return f"wanted {json.dumps(w)[:160]}, got {[h[1:] for h in heard if h[0] == 'http' and (h[1] != 'GET' or w.get('method') == 'GET')][:3]}"
    if w := x.get("tells"): return "" if any(h[0] == "told" and h[1] == w[0] and h[2] == bytes.fromhex(w[1]) for h in heard) else "was not told"
    if w := x.get("text"): return "" if any(h[0] == "told" and device.bytes(w) in h[2] for h in heard) else f"was not told {w[:60]}"
    if w := x.get("says"): return "" if any(h[0] == "told" and is_in(w, h[2]) or h[0] == "published" and is_in(w, h[2]) for h in heard) else "was not told"
    for topic, w in x.get("publishes", {}).items():
        if not any(h[0] == "published" and h[1] == topic and (h[2] == w if isinstance(w, str) else is_in(w, h[2]) if isinstance(w, dict) else json.loads(h[2]) == w) for h in heard): return f"{topic} was not published"
    written = {h[1]: h[2] for h in heard if h[0] == "register"}
    for a, l in x.get("writes", {}).items():
        for i, v in enumerate(l):
            if written.get(int(a) + i) != v & 0xFFFF: return f"register {int(a) + i} is {written.get(int(a) + i)}, not {v}"
    return ""


def main():
    p = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    p.add_argument("ids", nargs="*")
    p.add_argument("--check", action="store_true")
    p.add_argument("--only", default="")
    p.add_argument("--recorded", help="a folder of device files, id.model.json")
    p.add_argument("--at", help="this computer's address on the home network")
    p.add_argument("--size", type=int, default=24, help="how many packages in one hub")
    p.add_argument("--part", default="0/1", help="1/3: the second third of the work")
    p.add_argument("--program", default=str(ROOT / "build-tests/kopplo_tests"))
    o = p.parse_args()
    only = set(filter(None, o.only.split(","))) | set(o.ids)
    files = []                                             # (id, model, test)
    if o.recorded:
        for f in sorted(pathlib.Path(o.recorded).glob("*.json")):
            id, model = f.stem.split(".", 1)
            files.append((id, model, json.loads(f.read_text())))
    else:
        for f in sorted(ROOT.glob("integrations/*/test.json")): files.append((f.parent.name, "", json.loads(f.read_text())))
    files = [f for f in files if not only or f[0] in only]
    if o.at:
        for id, model, test in files:
            device = Device(id, test, lambda a: o.at)
            open_doors(device, doors(o.program, {id: test})[id], None, "0.0.0.0")
            print(f"{id} {model}: settings {json.dumps(device.test.get('settings', {}))}", flush=True)
        try:
            while True: time.sleep(1)
        except KeyboardInterrupt: return
    sys.exit(check(files, o))


NOT_HERE = {"knx": "speaks KNXnet/IP, only in the test program", "others": "needs values of other packages", "calls": "a webhook"}


def check(files, o):
    own_network()
    import simulator
    simulator.build()
    skipped = [f[0] for f in files if any(k in f[2] for k in NOT_HERE) or "random" in f[2]]
    files = [f for f in files if f[0] not in skipped]
    # One hub has one clock and one time zone, and a package once.
    rounds = []
    for f in files:
        kind = (f[2].get("now", 1798027200), f[2].get("time_zone", "UTC0"))
        for r in rounds:
            if r[0] == kind and len(r[1]) < o.size and f[0] not in [x[0] for x in r[1]] and sum("talk" in x[2] or "stream" in x[2] or "esphome" in x[2] for x in r[1]) < 10: r[1].append(f); break
        else: rounds.append((kind, [f]))
    part, of = map(int, o.part.split("/"))
    failed = checked = devices = later = 0
    for number, ((now, zone), members) in enumerate(rounds):
        if number % of != part: continue
        bad = collections.defaultdict(list)
        wanted = doors(o.program, {id: t for id, _, t in members})
        place = {}
        made = []
        for i, (id, model, test) in enumerate(members):
            net = part % 3 * 80 + i + 1
            at = lambda a, net=net: f"10.77.{net}.{a.rsplit('.', 1)[1]}"
            d = Device(id, test, at, model)
            for a in d.test.get("answers", []):
                h = urllib.parse.urlsplit(a["url"]).hostname
                if not PRIVATE.fullmatch(h or ""): place.setdefault(h, {})[d] = 1
            open_doors(d, wanted[id], at)
            made.append(d)
        def service(url):                                  # two packages may ask the same service
            all = list(place[urllib.parse.urlsplit(url).hostname])
            return next((d for d in all if any(url.startswith(a["url"]) for a in d.test["answers"])), all[0])
        cloud = http.server.ThreadingHTTPServer(("127.0.0.1", 0), web(lambda url, path: (service(url), url)))
        threading.Thread(target=cloud.serve_forever, args=(.2,), daemon=True).start()
        def divert(url):
            u = urllib.parse.urlsplit(url)
            if u.hostname in place: return f"http://127.0.0.1:{cloud.server_address[1]}{u.path or '/'}", {"X-Device-Url": url}
            if (u.hostname or "").startswith("10.77."): return f"http://{u.hostname}:{u.port or (443 if u.scheme == 'https' else 80)}{u.path or '/'}{'?' + u.query if u.query else ''}", {}
            return "http://127.0.0.1:9/", {}                # nothing leaves this computer
        simulator.divert = divert
        folder = tempfile.mkdtemp()
        hub = Hub(folder, now, zone)
        try:
            for d in made:
                status, out = hub.add(d.id)
                if status == 200: status, out = hub.ask("PUT", f"/api/packages/{d.id}/settings", d.test.get("settings", {}))
                if status != 200: bad[d].append(f"cannot be added: {out}")
                if "visitor" in d.test: d.charger = Charger(d, "127.0.0.1", 9000); d.charger.start()
            def wait(left, seconds):
                """Until everything is as wanted, or the time is out."""
                end = time.time() + seconds
                while True:
                    for d in made:
                        for x in d.test.get("bluetooth", []): hub.air(advert(x))
                    time.sleep(1)
                    v = hub.values()
                    left = [x for x in left if not same(x[2], v.get(x[1], {}).get("value"))]
                    if not left or time.time() > end: return left, v
            most = max(d.test.get("seconds", 40) for d in made)
            left, v = wait([(d, f"{d.id}.{k}", w) for d in made for k, w in d.test.get("expect", {}).items()], min(90, max(25, most + 15)))
            for d, key, w in left:
                if d.test.get("seconds", 0) > 75: later += 1      # it asks for this only after some minutes; the test program has a faster clock
                else: bad[d].append(f"{key} is {v[key]['value'] if key in v else 'missing'}, not {w}")
            checked += sum(len(d.test.get("expect", {})) for d in made)
            # What can be changed: one change for each package at a time, all packages together.
            changes = [list(d.test.get("changes", [])) for d in made]
            while any(changes):
                asked = []
                for d, l in zip(made, changes):
                    if not l: continue
                    x = l.pop(0)
                    before = len(d.heard)
                    status, out = hub.ask("PUT", f"/api/entities/{d.id}.{x['set']}", {"value": x.get("to")})
                    if status != 200: bad[d].append(f"changing {x['set']}: {out}")
                    else: asked.append((d, before, x))
                    checked += 1
                for again in (False, True):
                    end = time.time() + 7
                    while asked and time.time() < end:
                        time.sleep(.2)
                        asked = [a for a in asked if got_it(*a)]
                    # The device still says what it said before, and the hub may have used the change before this one: once more.
                    for d, _, x in [] if again else asked: hub.ask("PUT", f"/api/entities/{d.id}.{x['set']}", {"value": x.get("to")})
                for d, before, x in asked: bad[d].append(f"changing {x['set']}: {got_it(d, before, x)}")
            time.sleep(1)
            used = hub.ask("GET", "/api/resources")[1]["packages"]
            print(f"a hub with {len(made)} packages: {sum(r['memory'] for r in used) // 1024} KB, the largest {max(used, key=lambda r: r['memory'])['id']}, {sum(r['cpu'] for r in used):.1f} % of this computer's time")
            for r in used:
                if r["errors"]: bad[next(d for d in made if d.id == r["id"])].append(f"{r['errors']} errors in the program")
            for d in made:
                devices += 1
                print(("FAILED " if bad[d] else "ok     ") + d.id + (f" {d.name}" if d.name else "") + "".join(f"\n         {b}" for b in bad[d][:6]) + (f"\n         not answered: {d.missing[:3]}" if bad[d] and d.missing else ""), flush=True)
                failed += bool(bad[d])
        finally:
            hub.stop()
            cloud.shutdown()
            for d in made: shut(d); getattr(d, "charger", d).stop = True
            shutil.rmtree(folder, ignore_errors=True)
    print(f"{devices} simulated devices on the network, {checked} values and changes checked, {failed} failed" + (f"; {later} values come later than this waits" if later else "") + (f"; not here: {', '.join(sorted(set(skipped)))}" if skipped and part == 0 else ""))
    return 1 if failed else 0


if __name__ == "__main__": main()
