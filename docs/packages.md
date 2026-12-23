# Write a package

A package is a folder in `integrations/` or `addons/`, with the same name as the package's id. Nothing else in the repository has to change: the tests, the release and the list on the hub's page find it by themselves.

```
integrations/my_meter/
  manifest.json        what it is, what it may do, its settings
  main.lua             the code
  test.json            how it is tested without the device
  translations/sv.json optional, one file per language
  README.md            optional, for the owner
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
- `category`: `energy_price`, `weather`, `heating`, `ventilation`, `charging`, `solar_battery`, `meter`, `energy`, `climate`, `notification` or `other`.
- `countries`: two letter codes when it only works in some countries. Empty means everywhere.
- All texts are in English. `id` and `key` never change, because other packages and the owner's rules depend on them.
- `discover`: how the hub recognises the device on the home network, by the mDNS service it announces: `_hue._tcp`, or `_http._tcp:shelly` when only the ones whose name begins so belong to you. The owner then sees it under "Found on your network". One setting needs `suggest` with `address`, or `addresses` for a list with commas. For devices that announce nothing there is `GET /shelly mac`: when the owner presses "Search the network", the hub asks every address for `/shelly`, and whoever answers with JSON that has `mac` in it is yours.
- `api`: 4 when it uses `rtu` of `modbus`, or `connect`, 3 when it uses `device` in `entity`, 2 when it uses `bits = "coil"` with `write`, or `many`, of `modbus`; older versions of Kopplo OS then refuse it. Otherwise 1, or left out.
- `memory_kb`: 48 to 1024. The simulator shows how much is really used; leave a third free.
- `hosts`: exact names on the internet, https only. `lan`: private addresses on the home network.
- `read` and `control`: values of other packages, as `package.key`, `package.*` or `*`. Control includes read.
- Setting types: `text`, `secret`, `number`, `bool`, `select` (with `options`) and `entity` (another package's value; `class` limits the list, such as `monetary`). The hub makes the form.
- `suggest`: `latitude`, `longitude`, `country`, `address` or `addresses`. The hub fills it in from the owner's home or from what it has found on the network. When the hub can fill in everything, the owner is not asked at all. For a `select` with `country`, the options that contain the country's code come first. A secret can never be read back on the page.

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
| `entity{key, name, device, type, unit, class, min, max, step, options, on_set}` | Declares a value. When the package handles several devices, `device = {id, name, model}` says which one it belongs to. Each gets its own card, room and name, so the value's own name is only "Power". The `id` never changes; use the serial number, not the address. With `on_set = function(value)` the owner can change it. `unit` and `class` follow Home Assistant's names. |
| `update(key, value)` | Sets it: number, text, true or false. `nil` means unavailable. |
| `series(key, {{start, end, value}, ...})` | Prices or a forecast. Times are in seconds since 1970, in order. |
| `setting(key)` | The owner's setting, or its default |
| `status(text, ...)` | Shows a problem to the owner; each `%s` is filled in with the next value. Without text: all is well. |
| `http({url, method, headers, body, timeout, max_body}, function(res))` | `res.status`, `res.body`. Status 0 means no answer, see `res.error`. At most 2 at a time and 60 a minute. Redirects are not followed. |
| `modbus({host, port, unit, start, count, input, bits, timeout, settle}, function(res))` | Reads registers with Modbus TCP, with permission `lan`. `res.data` is a text for `string.unpack`, two bytes for each register; otherwise `res.error`, and `res.exception` when the device refused. `input = true` reads input registers, `bits = "coil"` or `"input"` single bits. `write = {1, 2}` writes from `start`, with `bits = "coil"` single bits; `many = true` uses the function for several registers for one as well. The connection stays open and is shared. `settle` is a pause after connecting. `rtu = true` is for an RS485 adapter that passes on the bytes as they are, which Home Assistant calls "RTU over TCP"; such adapters often use port 8899 or 502. |
| `connect({host, port, esphome, key}, function(event, data, type))` | Opens a connection that stays open, with permission `lan`, and gives its number. `event` is `"open"`, `"data"` or `"closed"`, then with the reason in `data`. It is not opened again by itself: wait longer each time. Bytes come as they come, in pieces of any size. `esphome = true` speaks ESPHome's native API: whole messages with a `type`, encrypted when there is a `key`; pings are answered for you. At most 8 at a time. |
| `send(number, data, type)`, `disconnect(number)` | `send` gives `false` when it is not open. |
| `keep(key, text)`, `kept(key)` | Remembers something small through a restart, such as the key a device gave when pairing. Not shown, not in a backup, gone when the package is removed. |
| `base64(text)` | For a login with `Authorization: Basic` |
| `every(seconds, fn)`, `after(seconds, fn)`, `cancel(id)` | Timers |
| `now()`, `time([seconds])` | The time, and as local `year, month, day, hour, min, sec, wday` (1 is Monday) with `midnight` and `tomorrow`. Both are `nil` until the clock is set. |
| `json_decode(text)`, `json_encode(value)`, `log(...)` | |
| `get(id)`, `get_series(id)`, `on_change(id, fn)` | Another package's value, with permission `read` |
| `set(id, value)` | Changes it, with permission `control`. Gives `true`, or `false` and the reason. |

All are in the table `kopplo`. The standard `string`, `table`, `math` and `utf8` are there; files, the operating system, `require` and `load` are not.

## Which way to connect

| The device has | Use | An example to start from |
|---|---|---|
| a web address at home or on the internet that answers with JSON | `http` | `homewizard`, `tibber` |
| Modbus over the network | `modbus` | `systemair_save`, `nibe_s_series` |
| Modbus on RS485, with an adapter to the network | `modbus` with `rtu = true` | the same |
| ESPHome | nothing to write: the integration `esphome` shows all its values | `esphome` |
| MQTT, and announces itself the way Home Assistant understands | nothing to write: the integration `mqtt` shows its values | `mqtt` |
| a P1 or HAN port of an electricity meter, passed on over the network | nothing to write: the integration `p1_meter` | `p1_meter` |
| its own protocol over TCP | `connect` | `esphome`, `mqtt`, `p1_meter` |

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

`url` is how the address starts. A Modbus device is described by `registers`, `input_registers`, `coils` and `discrete_inputs`, such as `{ "100": [231, 5] }` for registers 100 and 101; asking for others is refused, as a real device does. `expect_periods` gives the number of periods in a series, `seconds` how long to run (40), and `others` the values of other packages that an add-on needs, see `addons/cheapest_hours/test.json`. Use invented addresses and names.

`esphome` says what an ESPHome device answers: `{"9": [[10, "0a03..."]]}` means that message 9 is answered with a message of type 10 and these bytes in hex. In `changes`, `"tells": [33, "0d..."]` is the message the device should get.

`mqtt` is what an MQTT broker keeps, `{"topic": payload}`, and `"publishes": {"topic": payload}` in `changes` is what the package should send to it. `stream` is a text that the other side sends by itself when a connection opens.

After that the test makes trouble by itself: no answer, error 500, a web page, `{}`, `[]`, error 401 and `null`, and for Modbus no answer, a device failure and a busy device. The package has to tell it with `kopplo.status`, must not call the device up more than every other second, and all its values have to come back without help. If such an answer can be right, name it: `"fine": ["{}"]`.

Everything that can be changed needs a line in `changes`, with what has to go to the device then. Any other writing fails the test:

```json
"changes": [
  { "set": "target", "to": 21, "sends": { "method": "POST", "url": "http://192.168.1.10/set", "body": { "target": 21 } } },
  { "set": "boost", "to": true, "writes": { "100": [1] } }
]
```

`sends` is a request (the address may start like this, the body may have more in it), `writes` the Modbus registers or coils afterwards, `seconds` how long to wait (6).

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
- Names of brands only to say what the package works with.
- If you use knowledge from another project, name it in `source` and respect its license.
