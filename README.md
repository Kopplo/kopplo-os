# Kopplo OS

A small, neutral hub for heating, charging, solar and electricity prices. It runs directly on an ESP32 with external RAM: no Linux, no server, no cloud account.

The core knows no device, brand or country. Everything else is a package that you install, set up and remove on the hub's own web page:

- **Integrations** talk to a device or a service, such as a weather forecast.
- **Add-ons** use the values from your integrations, such as "when is electricity cheapest today?".

![The home page](docs/images/home.png)

> **Early version.** The core, the web page and three packages work. Not there yet: automations, the screen, device protocols other than HTTP, access for AI assistants (MCP) and Tailscale.

## What it promises

- **Packages stay in their box.** Each has its own memory limit and time limit, may only contact the addresses it lists, and only sees other packages' values if you agreed to it at installation.
- **Removing means removed.** Values, settings, passwords and memory are all given back. The tests check this down to the last byte.
- **You see what it costs.** Memory, processor time and requests are shown for every package.
- **It survives mistakes.** An update that does not start is undone. After three restarts in a row the hub starts without packages, so you can remove the one that caused it.

## Boards

| Board | Status |
|---|---|
| M5Stack Tab5 (ESP32-P4 chip version 1.x) | In development |

Another board needs one file in [`boards/`](boards) and sometimes a few lines in `main/board.cpp`.

## Try it without a board

You need CMake, a C++ compiler, OpenSSL's development files and Python 3 (Linux, macOS or WSL).

```
python3 simulator/simulator.py
```

Then open http://localhost:8080. Packages are made with `python3 tools/pack.py integrations/open_meteo` and installed with "Install from file".

## Build the firmware

In an [ESP-IDF 5.5](https://docs.espressif.com/projects/esp-idf/en/v5.5.7/esp32p4/get-started/) terminal:

```
python tools/build.py m5stack_tab5
python -m esptool --chip esp32p4 write_flash 0x0 dist/kopplo-os-0.1.0-m5stack_tab5-full.bin
```

This erases what was on the board. Afterwards, join the Wi-Fi network "Kopplo setup" and open http://192.168.4.1.

## What is where

| Folder | What |
|---|---|
| `components/kopplo_core/` | The core, in plain C++ without any ESP code, so it also runs in the tests and the simulator |
| `components/lua/`, `components/arduinojson/` | Libraries the core uses |
| `main/` | What ties the core to an ESP32: network, web server, storage |
| `boards/` | One settings file per board |
| `web/` | The hub's web page, one file |
| `integrations/`, `addons/` | The packages, one folder each |
| `simulator/`, `tests/`, `tools/` | For developers |
| `docs/` | [How to write a package](docs/packages.md), [how it works inside](docs/architecture.md), [releases](docs/releases.md) |

## License

[Apache 2.0](LICENSE). Lua and ArduinoJson are under the MIT license. Kopplo is a name of Mexior AB. Kopplo OS is not affiliated with the brands its packages work with.

Kopplo OS is provided as is. Never let it be the only thing between you and a frozen house: keep your equipment's own controls and protections on.
