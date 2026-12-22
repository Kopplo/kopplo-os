# Write a package

A package is a folder with two files, in `integrations/` or `addons/`. The folder has the same name as the package's id.

## manifest.json

```json
{
  "id": "my_meter",
  "type": "integration",
  "name": "My meter",
  "version": "1.0.0",
  "description": "One or two sentences for the owner.",
  "license": "Apache-2.0",
  "source": "Where the protocol is described",
  "memory_kb": 128,
  "permissions": { "hosts": ["api.example.com"], "lan": true, "read": ["open_meteo.*"], "control": [] },
  "settings": [
    { "key": "address", "label": "Address of the meter", "type": "text", "required": true },
    { "key": "token", "label": "Token", "type": "secret" },
    { "key": "limit", "label": "Limit (A)", "type": "number", "min": 6, "max": 32, "default": 16 }
  ]
}
```

- `memory_kb`: 48 to 1024. The simulator shows how much is really used; leave a third free.
- `hosts`: exact names on the internet, https only. `lan`: private addresses on the home network.
- `read` and `control`: values of other packages, as `package.key`, `package.*` or `*`. Control includes read.
- Setting types: `text`, `secret`, `number`, `bool`, `select` (with `options`). The hub makes the form. A secret can never be read back on the page.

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
| `entity{key, name, type, unit, class, min, max, step, options, on_set}` | Declares a value. With `on_set = function(value)` the owner can change it. `unit` and `class` follow Home Assistant's names. |
| `update(key, value)` | Sets it: number, text, true or false. `nil` means unavailable. |
| `series(key, {{start, end, value}, ...})` | Prices or a forecast. Times are in seconds since 1970, in order. |
| `setting(key)` | The owner's setting, or its default |
| `status(text)` | Shows a problem to the owner. Without text: all is well. |
| `http({url, method, headers, body, timeout, max_body}, function(res))` | `res.status`, `res.body`. Status 0 means no answer, see `res.error`. At most 2 at a time and 60 a minute. Redirects are not followed. |
| `every(seconds, fn)`, `after(seconds, fn)`, `cancel(id)` | Timers |
| `now()`, `time([seconds])` | The time, and as local `year, month, day, hour, min, sec, wday` (1 is Monday) with `midnight` and `tomorrow`. Both are `nil` until the clock is set. |
| `json_decode(text)`, `json_encode(value)`, `log(...)` | |
| `get(id)`, `get_series(id)`, `on_change(id, fn)` | Another package's value, with permission `read` |
| `set(id, value)` | Changes it, with permission `control`. Gives `true`, or `false` and the reason. |

All are in the table `kopplo`. The standard `string`, `table`, `math` and `utf8` are there; files, the operating system, `require` and `load` are not.

## Rules of the house

- One run may take at most 0.4 seconds. Longer, and the package is stopped and started again later.
- Say so when something is unavailable. An old value that looks new is worse than none.
- Ask services politely: no more often than their data changes, and wait longer after each failure.
- Never write a password to the log.
- Names of brands only to say what the package works with.
- If you use knowledge from another project, name it in `source` and respect its license.
