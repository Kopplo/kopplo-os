# Kopplo OS

A small, neutral hub for heating, charging, solar and electricity prices. It runs directly on an ESP32 with external RAM: no Linux, no server, no cloud account.

The core knows no device, brand or country. Everything else is a package that you install, set up and remove on the hub's own web page, or on its own screen if it has one:

- **Integrations** talk to a device or a service, such as a weather forecast.
- **Add-ons** use the values from your integrations, such as "when is electricity cheapest today?".
- **Automations** do things by themselves: *when* it gets dark, *only if* somebody is home, *then* turn on the light, and *afterwards* turn it off again. No code. Ten of them are ready-made, such as charging in the cheapest hours or with spare sun.
- **Energy** shows where your energy comes from and what it costs, now and for each day, month and year. The hub finds the values itself.
- **The Lab** is for what automations cannot say: small Lua programs, written on the hub's page by you or by your own AI.

![The home page](docs/images/home.png)

![The hub's own screen](docs/images/screen.png)

The M5Stack Tab5 has the same pages with the same buttons on its own screen, with touch and a keyboard, and a clock as screen saver. Only the Lab, backups and other things that need a computer are left to the web page. Whoever stands by the screen can use it; to remove something, or to change Wi-Fi or passwords, it asks for the hub's password.

![An automation, the Lab and the use of resources, on a phone](docs/images/automations.png)

![History](docs/images/history.png)

![Energy: what flows now, and what a day used and cost](docs/images/energy.png)

> **Early version.** The core, the web page and the first packages work. Several integrations were written from the manufacturers' descriptions and not yet tried on a real device; [the list](docs/integrations.md) says which.

## What it promises

- **Packages stay in their box.** Each has its own memory limit and time limit, may only contact the addresses it lists, and only sees other packages' values if you agreed to it at installation.
- **Removing means removed.** Values, settings, passwords and memory are all given back. Only what was recorded for the History page stays in its files until it is old. The tests check this down to the last byte.
- **You see what it costs.** Settings, Resources shows processor and memory in percent, in total and for every package.
- **It survives mistakes.** An update that does not start is undone. After three restarts in a row the hub starts without packages, so you can remove the one that caused it.

- **It finds your devices.** What announces itself on the home network, such as Shelly, Philips Hue, HomeWizard and Daikin, is offered on the Integrations page and added with two taps. Give devices your own names and rooms, and choose which values you want to see.
- **It tells you what went wrong.** Faults are kept over a restart, with how often each device answered, and automations can send a message to your phone.
- **It remembers.** The History page shows what your values were, for a day up to a year, on the web and on the hub's own screen. The hub keeps it by itself; a memory card (FAT32) keeps every five minutes for years.
- **Your own AI can help.** Claude, Gemini and others on your computer can read the hub through MCP and write a package for you. It runs only after you have approved it on the hub's page. See [AI access](docs/ai.md).
- **Reach it from outside** through your own [Tailscale](https://tailscale.com) network. Nothing goes through Kopplo.

## What it works with

**[More than 350 integrations](docs/integrations.md)**, each with a page that says what you need before you start and how it compares with the one in Home Assistant:

| | For example |
|---|---|
| Heat pumps and heating | NIBE, Thermia, CTC, Mitsubishi Ecodan, Panasonic, Daikin, Bosch and IVT, LK floor heating, Heatit, Mill, Adax, Nobø |
| Ventilation | Östberg HERU, Systemair, Swegon, Flexit, Komfovent, Nilan |
| Solar and batteries | Huawei, SolarEdge, Fronius, Sungrow, SMA, Growatt, Deye, GoodWe, Ferroamp, Victron, Enphase |
| Cars | Tesla (Teslemetry or Tessie), Renault and Dacia, and others through evcc |
| Car chargers | Easee, Zaptec, go-e, Charge Amps, Garo, Wallbox, KEBA, Tesla, and any with OCPP |
| Meters and prices | P1 and HAN ports, HomeWizard, Eastron, Nord Pool, Tibber, Energy-Charts |
| Lights, covers, plugs and sensors | Shelly, IKEA, Philips Hue, LIFX, Tapo, Twinkly, Somfy, Sonoff, Tasmota, WLED, deCONZ, Bluetooth sensors |
| Locks and garage doors | Nuki, Tedee, OpenGarage, Tailwind. Unlocking and opening are off until you allow them |
| Music and TV | Sonos, Denon and Marantz, HEOS, MusicCast, Bluesound, Kodi, Roku, Sony Bravia |
| Weather, water, garden and travel | Open-Meteo, MET Norway, Netatmo, Gardena, buses and trains, robot mowers |
| Network and home servers | Pi-hole, AdGuard, UniFi, Synology, Proxmox, Plex, Jellyfin, Sonarr, Nextcloud |
| Almost everything else | ESPHome, MQTT with Zigbee2MQTT, KNX, SunSpec, Webhook, and Home Assistant itself |
| Messages | ntfy, Telegram, Pushover, Discord, Slack, Matrix, Signal, SMS |
| Helpers | Thermostat, use per day and month, cost of energy, cheapest hours, spare sun, power peaks, sun and moon |

Two devices of the same kind? Press **Add another** on the integration's card. They follow the ones in Home Assistant: the same names, units and limits. Many can also be controlled, by you, by automations and by an AI you allow it. Most have only been tested against simulated devices, so watch the first change you make, and [tell us how it went](https://github.com/Kopplo/kopplo-os/issues/new/choose).

## Made for every country

The hub itself is neutral: you choose country, time zone and language, and nothing is installed from the start. A package that only makes sense in some countries says so, and is offered there first. English is the base language; [the page](web/lang/README.md) and [each package](docs/packages.md#translations) can be translated by adding one file.

## Boards

| Board | Status |
|---|---|
| M5Stack Tab5 (ESP32-P4 chip version 1.x) | In development |

Another board needs one file in [`boards/`](boards) and sometimes a few lines in `main/board.cpp`.

## Try it without a board

You need CMake, a C++ compiler, OpenSSL's development files and Python 3 (Linux, macOS or WSL).

```
python3 simulator/simulator.py            # add --screen for the hub's own screen, at /screen
```

Then open http://localhost:8080. `python3 tools/pack.py` puts all packages in `dist/`; install them with "Install from a file".

## Build the firmware

In an [ESP-IDF 5.5](https://docs.espressif.com/projects/esp-idf/en/v5.5.7/esp32p4/get-started/) terminal:

```
python tools/build.py m5stack_tab5
python -m esptool --chip esp32p4 write_flash 0x0 dist/kopplo-os-*-m5stack_tab5-full.bin
```

This erases what was on the board.

## First start

1. Join the Wi-Fi network "Kopplo setup" with your phone. The page opens by itself; otherwise go to http://192.168.4.1.
2. Choose your Wi-Fi from the list. The setup network closes, the phone goes back to your Wi-Fi and the page continues at the hub's new address, or http://kopplo.local.
3. Choose a password, say where you live, and add your first integrations. The packages come with the firmware, so the list is there without a catalogue on the internet.

If the hub is without Wi-Fi for three minutes, for example after a change of router, "Kopplo setup" opens again. A new Wi-Fi that does not work is undone.

## What is where

| Folder | What |
|---|---|
| `components/kopplo_core/` | The core, in plain C++ without any ESP code, so it also runs in the tests and the simulator |
| `components/lua/`, `components/arduinojson/` | Libraries the core uses |
| `main/` | What ties the core to an ESP32: network, web server, storage |
| `boards/` | One settings file per board |
| `web/` | The hub's web page, one file, and its languages in `web/lang/` |
| `integrations/`, `addons/` | The packages: one folder each, with its own code, test and translations |
| `shared/` | Pieces of Lua that many packages use |
| `site/` | The look of the website; its content comes from the packages and `docs/` |
| `simulator/`, `tests/`, `tools/` | For developers |
| `docs/` | [Get started](docs/start.md), [integrations](docs/integrations.md), [how to write a package](docs/packages.md), [how it works inside](docs/architecture.md), [AI access](docs/ai.md), [releases](docs/releases.md), [what comes later](docs/roadmap.md) |

## Take part

Saying how an integration works on your device helps the most, and needs no code. [How to contribute](CONTRIBUTING.md).

## License

[Apache 2.0](LICENSE). Lua, ArduinoJson and [LVGL](https://github.com/lvgl/lvgl) are under the MIT license. The start-up values for the Tab5's screens come from [esp-bsp](https://github.com/espressif/esp-bsp) (Apache 2.0). The letters on the screen are [Inter](https://github.com/rsms/inter) (SIL Open Font License). Tailscale access uses [microlink](https://github.com/Csontikka/esphome-tailscale) (MIT) and wireguard-lwip (BSD). Tailscale is a trademark of Tailscale Inc. Kopplo is a name of Mexior AB. Kopplo OS is not affiliated with the brands its packages work with.

Kopplo OS is provided as is. Never let it be the only thing between you and a frozen house: keep your equipment's own controls and protections on.
