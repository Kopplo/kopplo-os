# Write a package

A package is a folder in `integrations/` or `addons/`, with the same name as the package's id. Nothing else in the repository has to change: the tests, the release and the list on the hub's page find it by themselves.

```
integrations/my_meter/
  manifest.json        what it is, what it may do, its settings
  main.lua             the code
  test.json            how it is tested without the device
  translations/sv.json optional, one file per language
  README.md            what the owner needs to know, see below
```

Start one with `python3 tools/new.py integration my_meter "My meter"`.

## manifest.json

```json
{
  "id": "my_meter",
  "type": "integration",
  "name": "My meter",
  "version": "1.0.0",
  "description": "One or two sentences for the owner.",
  "category": "meter",
  "countries": [],
  "maintainers": ["github-name"],
  "license": "Apache-2.0",
  "source": "Where the protocol is described",
  "memory_kb": 128,
  "permissions": { "hosts": ["api.example.com"], "lan": true, "read": ["open_meteo.*"], "control": [] },
  "discover": ["_my-meter._tcp"],
  "settings": [
    { "key": "address", "label": "Address of the meter", "type": "text", "required": true },
    { "key": "token", "label": "Token", "type": "secret" },
    { "key": "limit", "label": "Limit (A)", "type": "number", "min": 6, "max": 32, "default": 16 }
  ]
}
```

- `type`: `integration`, `addon` or `script`. A script is a small program of the owner's own and is shown in the Lab.
- `category`: `heating`, `ventilation`, `climate`, `solar_battery`, `charging`, `car` (cars and fuel), `energy_price`, `meter`, `energy`, `weather`, `light`, `home` (plugs, sensors and bridges), `appliance`, `water`, `garden`, `security`, `media`, `network`, `calendar`, `travel`, `notification`, `helper` or `other`. The owner looks in these when adding.
- `countries`: two letter codes when it only works in some countries. Empty means everywhere.
- All texts are in English. `id` and `key` never change, because other packages and the owner's rules depend on them.
- `discover`: how the hub recognises the device on the home network, by the mDNS service it announces: `_hue._tcp`, or `_http._tcp:shelly` when only the ones whose name begins so belong to you. The owner then sees it under "Found on your network". One setting needs `suggest` with `address`, or `addresses` for a list with commas. For devices that announce nothing there is `GET /shelly mac`: when the owner presses "Search the network", the hub asks every address for `/shelly`, and whoever answers with JSON that has `mac` in it is yours.
- `api`: 7 when it uses the permission `own`, `keep` of `http`, `"hex"` of `hash` or `base64` back again, 6 when it uses `hash`, `aes`, `random`, `own_certificate` of `http` or `pause` of `modbus`, 5 when it uses `listen`, `webhook`, `bluetooth`, `offer`, or `udp` or `websocket` of `connect`, 4 when it uses `rtu` of `modbus`, or `connect`, 3 when it uses `device` in `entity`, 2 when it uses `bits = "coil"` with `write`, or `many`, of `modbus`; older versions of Kopplo OS then refuse it. Otherwise 1, or left out.
- `memory_kb`: 48 to 1024. The simulator shows how much is really used; leave a third free.
- `hosts`: exact names on the internet, https only. `own`: settings in which the owner writes an https address, such as `["url"]` for the link to a calendar; the host in it may be contacted (needs `api` 7). `lan`: private addresses on the home network. `bluetooth`: listen to sensors nearby.
- `read` and `control`: values of other packages, as `package.key`, `package.*` or `*`. Control includes read.
- Setting types: `text`, `secret`, `number`, `bool`, `select` (with `options`) and `entity` (another package's value; `class` limits the list, such as `monetary`). The hub makes the form.
- `suggest`: `latitude`, `longitude`, `country`, `address`, `addresses`, or `offer` when the package itself finds what can be chosen, see `offer` below. The hub fills it in from the owner's home or from what it has found on the network. When the hub can fill in everything, the owner is not asked at all. For a `select` with `country`, the options that contain the country's code come first. A secret can never be read back on the page.

The owner sees the permissions before installing. Ask for as little as you can.

## main.lua

Lua 5.4. The file runs once when the package starts: after installation, after a change of settings and when the hub starts.

```lua
kopplo.entity{key = "power", name = "Power", unit = "W", class = "power"}

kopplo.every(30, function()
  kopplo.http({url = "http://" .. kopplo.setting("address") .. "/status"}, function(res)
    local d = res.status == 200 and kopplo.json_decode(res.body)
    if not d then
      kopplo.status("The meter does not answer")
      return kopplo.update("power", nil)
    end
    kopplo.status()
    kopplo.update("power", d.power)
  end)
end)
```

| Function | What it does |
|---|---|
| `entity{key, name, device, type, unit, class, min, max, step, options, on_set}` | Declares a value. When the package handles several devices, `device = {id, name, model, room}` says which one it belongs to; `room` only when the device itself knows its room or floor, and the owner can change it. Each gets its own card, room and name, so the value's own name is only "Power". The `id` never changes; use the serial number, not the address. With `on_set = function(value)` the owner can change it. `unit` and `class` follow Home Assistant's names. |
| `update(key, value)` | Sets it: number, text, true or false. `nil` means unavailable. |
| `series(key, {{start, end, value}, ...})` | Prices or a forecast. Times are in seconds since 1970, in order. |
| `setting(key)` | The owner's setting, or its default |
| `status(text, ...)` | Shows a problem to the owner; each `%s` is filled in with the next value. Without text: all is well. |
| `http({url, method, headers, body, timeout, max_body}, function(res))` | `res.status`, `res.body`. With `keep = {"set-cookie"}`, up to four names in small letters, these headers of the answer are in `res.headers`. Status 0 means no answer, see `res.error`. At most 2 at a time, and 60 a minute, or 180 to an address at home; what is more gets status 0 and the error `too many requests at once` a second later. Redirects are not followed. |
| `modbus({host, port, unit, start, count, input, bits, timeout, settle}, function(res))` | Reads registers with Modbus TCP, with permission `lan`. `res.data` is a text for `string.unpack`, two bytes for each register; otherwise `res.error`, and `res.exception` when the device refused. `input = true` reads input registers, `bits = "coil"` or `"input"` single bits. `write = {1, 2}` writes from `start`, with `bits = "coil"` single bits; `many = true` uses the function for several registers for one as well. The connection stays open and is shared. `settle` is a pause after connecting. `rtu = true` is for an RS485 adapter that passes on the bytes as they are, which Home Assistant calls "RTU over TCP"; such adapters often use port 8899 or 502. |
| `connect({host, port, esphome, key}, function(event, data, type))` | Opens a connection that stays open, with permission `lan`, and gives its number. `event` is `"open"`, `"data"` or `"closed"`, then with the reason in `data`. It is not opened again by itself: wait longer each time. Bytes come as they come, in pieces of any size. `esphome = true` speaks ESPHome's native API: whole messages with a `type`, encrypted when there is a `key`; pings are answered for you. At most 8 at a time. |
| `connect` with `udp = true`, or `websocket = "/path"` and `protocol` | The same with UDP, one packet at a time, or as a WebSocket: whole messages, `type` 1 for text and 2 for bytes. |
| `listen({port, websocket, protocol}, function(number, event, data, type))` | Lets devices at home connect to the hub, with permission `lan`. Ports from 1024. Every visitor has its own number; with a WebSocket the `data` of `"open"` is the path, the address and the login, on a line each. At most 4 visitors. `"closed"` with the number that `listen` gave means that the port cannot be used. |
| `send(number, data, type)`, `disconnect(number)` | `send` gives `false` when it is not open. |
| `webhook(function(body, query, method))` | Gives the package an address of its own that devices can call without logging in. The owner sees it on the package's card. It stays the same until the package is removed. At most 240 calls a minute of 16 KB. |
| `bluetooth({services, companies}, function(ad))` | Hears what sensors call out, with permission `bluetooth`: `ad.address`, `name`, `rssi`, `data`, and `service` or `company`, whichever matched, such as `services = {0xFCD2}`. The same values are told again after 30 seconds at the earliest. `ad` is `nil` when this hub cannot hear Bluetooth. Neighbours have sensors, too: `offer` what you hear, and let the owner choose. |
| `offer(key, {{id, label}, ...})` | What the owner can tick for the text setting `key`. The setting then holds the chosen ones with commas between them. |
| `keep(key, text)`, `kept(key)` | Remembers something small through a restart, such as the key a device gave when pairing. Not shown, not in a backup, gone when the package is removed. |
| `hash(kind, text, [key], ["hex"])`, `aes({mode, key, iv, open, pad, also}, text)`, `random(count)` | For devices that want what they are told signed or locked. `kind` is `md5`, `sha1` or `sha256`, with a `key` as HMAC; `"hex"` gives it as text. `mode` is `ecb`, `cbc`, `ctr` or `gcm`; `open = true` unlocks and gives `nil` when the key is wrong. Everything is bytes. |
| `base64(text, [back])` | For a login with `Authorization: Basic`. With `true` it goes from base64 to bytes, or gives `nil`. |
| `every(seconds, fn)`, `after(seconds, fn)`, `cancel(id)` | Timers |
| `now()`, `time([seconds])` | The time, and as local `year, month, day, hour, min, sec, wday` (1 is Monday) with `midnight` and `tomorrow`. Both are `nil` until the clock is set. |
| `json_decode(text)`, `json_encode(value)`, `log(...)` | |
| `get(id)`, `get_series(id)`, `on_change(id, fn)` | Another package's value, with permission `read` |
| `set(id, value)` | Changes it, with permission `control`. Gives `true`, or `false` and the reason. |

All are in the table `kopplo`. The standard `string`, `table`, `math` and `utf8` are there; files, the operating system, `require` and `load` are not.

## Shared parts

Most integrations need no more than a table. A line `--@use name` puts one of the parts from [`shared/`](../shared) in its place when the package is made, so the package is still one file. The top of each part says how it is used.

| Part | For |
|---|---|
| `registers` | A device with Modbus: a table with name, unit, address and kind of each value. Reads neighbours together, leaves out what the model lacks, and writes. See `growatt`, `heidelberg` |
| `web` | A device or service that answers with JSON: `poll`, `show_all`, `order` for changes. See `openevse`, `wled` |
| `session` | A service that wants a user name and a password first and gives a token. See `wallbox` |
| `prices` | Electricity prices for today and tomorrow. See `nordpool` |
| `digest` | A login where the device first asks a riddle, as printers and Shelly devices with a password do. See `prusalink` |
| `wire` | A connection that stays open, over TCP, UDP or WebSocket, with lines and a new try when it is lost. See `denon_avr` |
| `once` | One question over TCP or UDP. See `nut`. Leave out `send` when the device speaks first |
| `time` | `epoch("2026-12-22T00:15:00+01:00")` gives seconds, `stamp(seconds)` the text in UTC |
| `several` | Several questions for one look at a device: `poll{ask = several(request), ...}`. See `immich` |
| `oauth` | A service with keys that last a short time: from an id and a secret, from a key the owner pastes, or approved on the service's own page. See `netatmo` |
| `xml` | Answers in XML or other text: `plain`, `tag`, `each`, `attr`. See `denon_avr`, `roth_touchline` |
| `media` | A speaker, receiver or TV: `player` shows on, volume, source, title and the buttons in the same way for every maker. See `sonos` |
| `message` | A service that sends messages: `messenger`. See `discord` |
| `departures` | The next departures from a stop, whoever tells them |
| `words` | `said("SMART_HUMIDITY")` gives "Smart humidity", and `choice` a list to choose from |
| `stored` | Numbers an add-on counts together and keeps through a restart. See `usage_meter` |
| `contact` | Tells the owner when the device is away, and shows a value the first time there is one. The others use it |

A whole integration for a meter with Modbus:

```lua
--@use registers
registers{who = "The meter", values = {
  {"power", "Power", "W", "power", 12, "f32"},
  {"energy", "Energy", "kWh", "energy", 72, "f32"},
}}
```

An integration that is written for one hub only, by the owner or an AI, can not use `--@use`: copy the part into it instead.

## Many devices, small devices

A package can be added up to nine times, with **Add another** on its card, for a second device or account. Each has its own settings, values and memory, and is updated by itself: the second one is `my_meter-2`. The package needs to do nothing for it. A device that is found on the network and is not the one in the settings is offered as one more.

The hub does one thing at a time for each address, and several addresses side by side. What a person or an automation asks for goes before the routine readings. A package does not have to arrange that itself. For a device that is easily overwhelmed, use `pause` (milliseconds of rest between two questions) and `settle` (after the connection opens) in `modbus`, and read less often.

## Which way to connect

| The device has | Use | An example to start from |
|---|---|---|
| a web address at home or on the internet that answers with JSON | `http` | `homewizard`, `tibber` |
| Modbus over the network | `modbus` | `systemair_save`, `nibe_s_series` |
| Modbus on RS485, with an adapter to the network | `modbus` with `rtu = true` | the same |
| ESPHome | nothing to write: the integration `esphome` shows all its values | `esphome` |
| MQTT, and announces itself the way Home Assistant understands | nothing to write: the integration `mqtt` shows its values | `mqtt` |
| a P1 or HAN port of an electricity meter, passed on over the network | nothing to write: the integration `p1_meter` | `p1_meter` |
| SunSpec, as most solar inverters | nothing to write: the integration `sunspec` | `sunspec` |
| a field where you can write an address that it calls | nothing to write: the integration `webhook`. For a tidier result: `webhook` | `webhook` |
| OCPP 1.6, as most chargers | nothing to write: the integration `ocpp` | `ocpp` |
| KNX | nothing to write: the integration `knx` | `knx` |
| Bluetooth, and calls out its values | `bluetooth` | `bluetooth` |
| its own protocol over TCP, UDP or WebSocket | `connect` | `esphome`, `mqtt`, `p1_meter`, `knx` |

Name the values and choose `unit` and `class` as the Home Assistant integration for the same device does. Then automations, the history and people who come from there find what they expect. Read many registers at once, ask no more often than the value changes, and let a device that tells changes by itself do so.

## test.json

The tests install every package, give it these settings, answer its requests and compare the result. They also check that it stays within three quarters of its memory and leaves nothing behind when removed.

```json
{
  "now": 1798027200,
  "time_zone": "CET-1CEST,M3.5.0,M10.5.0/3",
  "settings": { "address": "192.168.1.10" },
  "answers": [ { "url": "http://192.168.1.10/status", "status": 200, "body": { "power": 350 } } ],
  "expect": { "power": 350 }
}
```

`url` is how the address starts. A Modbus device is described by `registers`, `input_registers`, `coils` and `discrete_inputs`, such as `{ "100": [231, 5] }` for registers 100 and 101; asking for others is refused, as a real device does. `expect_periods` gives the number of periods in a series, `rooms` the room of a device, `seconds` how long to run (40), and `others` the values of other packages that an add-on needs, see `addons/cheapest_hours/test.json`. With a `type`, such as `"other.heater": {"value": false, "type": "switch"}`, it can also be changed. An add-on is then tested by letting other values change: `{"others": {"other.temperature": 18}, "wait": 60, "expect": {...}, "expect_others": {"other.heater": true}}` in `changes`, see `addons/thermostat/test.json`. Use invented addresses and names.

`esphome` says what an ESPHome device answers: `{"9": [[10, "0a03..."]]}` means that message 9 is answered with a message of type 10 and these bytes in hex. In `changes`, `"tells": [33, "0d..."]` is the message the device should get.

`mqtt` is what an MQTT broker keeps, `{"topic": payload}`, and `"publishes": {"topic": payload}` in `changes` is what the package should send to it. `stream` is a text that the other side sends by itself when a connection opens.

An answer in `answers` may have `method`, `headers`, `asks`, a text that must be in the question, for devices with one address for everything, and `hex` instead of `body` for bytes. The first that fits is used, so put the special ones first. `random` is a number from 0 to 255 that every byte of `kopplo.random` gets, so that the same comes out each time.

`knx` is what the groups of a KNX interface answer: `{"1/0/1": "1", "3/0/1": "0c1a"}`, one digit for a short value, otherwise bytes in hex. `"groups"` in `changes` is what should be sent, in the same way.

`visitor` is a device that calls the hub and speaks OCPP: its `path`, what it `says` when it has connected, its `answers` by action and what it says `after` an action. `"publishes": {"Action": {...}}` in `changes` is what the hub should ask.

`calls` are calls to the package's webhook: `[{"method": "POST", "query": "", "body": {...}}]`. `bluetooth` is what is in the air: `[{"address": "a4c138112233", "rssi": -60, "service": 64722, "data": "40..."}]`, or `company` instead of `service`.

After that the test makes trouble by itself: no answer, error 500, a web page, `{}`, `[]`, error 401 and `null`, and for Modbus no answer, a device failure and a busy device. The package has to tell it with `kopplo.status`, must not call the device up more than every other second, and all its values have to come back without help. If such an answer can be right, name it: `"fine": ["{}"]`.

`talk` is what a device answers over a connection of its own, `{"what it hears begins like this": "what it says"}`, and `text` in `changes` a part of what should be sent. With `"hex": true` both are bytes in hex.

`says` in `changes` is JSON that should go out over a connection of its own, and `tells` with `esphome` a message: `"tells": [type, "hex"]`.

Everything that can be changed needs a line in `changes`, with what has to go to the device then. Any other writing fails the test:

```json
"changes": [
  { "set": "target", "to": 21, "sends": { "method": "POST", "url": "http://192.168.1.10/set", "body": { "target": 21 } } },
  { "set": "boost", "to": true, "writes": { "100": [1] } }
]
```

`sends` is a request (the address may start like this, the body may have more in it), `writes` the Modbus registers or coils afterwards, `seconds` how long to wait (6).

### Without the device: three more ways to try it

- `python3 tools/recorded.py --only shelly` tries packages against answers that were **recorded from real devices**: 183 devices of 82 integrations, from the tests of Home Assistant (Apache 2.0), which it downloads. `tests/recorded.json` says which recordings, and what the hub shall make of them. For Modbus, `tests/registers.json` describes 46 devices after the maps of [evcc](https://github.com/evcc-io/evcc) (MIT), a second source beside the one the package was written from.
- `python3 tools/devices.py --check --only shelly,deye` makes the simulated devices **real on the network**: HTTP with and without a password, Modbus TCP and RTU over TCP, TCP, UDP, WebSocket, ESPHome, MQTT, OCPP and Bluetooth signals. The hub's own software in the simulator installs the packages through its web interface, reads the devices, changes them, and tells how much memory it took. It needs Linux and root, because each device gets an address of its own on that computer. The Bluetooth signals are given to the hub's Bluetooth code; nothing is sent on the radio.
- `python3 tools/devices.py --at 192.168.1.10 shelly` lets your computer **be the device**, for a hub on a real board.

Build the tests first, `cmake -S tests -B build-tests && cmake --build build-tests -j4`. They also hold *a whole home*: a house with solar panels, a battery, a heater, a car and a price, run by real packages, automations and two Lua programs for some days, with a break in the network and a power cut. `HOME_DAYS=30 USAGE=1 ./build-tests/kopplo_tests "whole home"` runs a month and shows the memory of each package.

A simulated device can only be as right as what is known about the real one. Say *Tried on a real device* only when somebody has.

## README.md

The page has the same parts as the pages of Home Assistant's own integrations, always in the same order, and `tools/docs.py` writes most of it. You write only:

- the name, what it is called **In Home Assistant** with a link (or `no counterpart`), which version yours was **Compared with**, and whether it was **Tried on a real device** (`not yet`, or the model),
- *Prerequisites*: what the owner has to turn on in the device, and where to find the address or the key,
- *Good to know*, when there is something: limits, safety, what differs between models,
- *Differences from Home Assistant*: what is the same, what Home Assistant has more, and why it was left out.

The rest is made from the manifest, the code and the test: *Supported devices* (what stands before the colon in the description), *Configuration* with every setting, *Supported functionality* with every value, *Examples* of automations, *Data updates*, *Troubleshooting* and *Removing*. Change those in the manifest or in the tool, never in the README. The owner reads the parts that help to choose on the hub before adding, and the whole page on the website.

```sh
VALUES=/tmp/values.txt ./build-tests/kopplo_tests package
python3 tools/docs.py --values /tmp/values.txt
```

**Compared with** is `Home Assistant 2026.12.3`, or for a community integration its version and the commit, ``version 1.4.0 (`1a2b3c4`)``. Once a week `tools/upstream.py` looks for integrations that have changed since then, and keeps the list in an issue. When you have looked at the changes, `python3 tools/upstream.py --seen my_meter` notes the new version.

## Translations

`translations/<language>.json` has the English text and then the translation, for texts in the manifest, names of values and `status` texts:

```json
{ "Electricity price": "Elpris", "No prices: %s": "Inga priser: %s" }
```

A text that is missing is shown in English. The check says so when a text has changed and its translation is out of date.

## Rules of the house

- One run may take at most 0.4 seconds. Longer, and the package is stopped and started again later.
- Say so when something is unavailable. An old value that looks new is worse than none.
- Ask services politely: no more often than their data changes, and wait longer after each failure.
- Never write a password to the log.
- To see what your package asks its device, and what comes back, open Settings, Log, *Find a fault* on the hub's page. It writes down every request for half an hour, without what stands after a question mark, and the whole log can be saved as a file. An AI sees the same with `get_log`.
- Names of brands only to say what the package works with.
- If you use knowledge from another project, name it in `source` and respect its license.
