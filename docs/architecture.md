# How it works inside

- **One thread runs everything** in the core: packages, settings, the web interface. Others (web server, network) hand over work with `Core::post()`. No locks elsewhere, so no deadlocks.
- **Entities** live in memory, named `package.key`. They disappear with their package.
- **A package is one file**, `<id>.kpkg`: a line with the signature, then JSON with the manifest and the code. Installing writes a new file and renames it; the previous version stays beside it as `.prev`. A power cut leaves the old or the new version, never half of one.
- **Each package has its own Lua state.** Its memory comes from a limited pool in the external RAM. An instruction counter stops code that runs too long, also when it tries to catch the error. One whose memory stays full is stopped after five times. Both start again after a minute, then after longer and longer times, at most an hour.
- **Lua is compiled as C++**, so a Lua error is an exception and C++ objects are cleaned up. Changes to Lua itself are listed in `components/lua/README.md`.
- **Automations are data, not code.** The core looks at a trigger only when one of its values changes or a minute begins, so a hundred of them cost next to nothing. An automation with an "afterwards" describes a state, so a device that did not answer is told again when it is back, or after 2, 4, 8 and then every 10 minutes for about two hours, as long as the automation still wants it and nobody else has set it. "Afterwards" is remembered in the flash: a power cut does not leave a heater on. One that runs more than 20 times in a minute is turned off.
- **The page asks for changes only.** `/api/live?<number>` gives the values that are newer than the number, about 70 bytes when nothing happened, every other second and only while somebody looks. The page and the package list are sent once and then answered with "not changed".
- **Lua gives memory back early.** After a run that made a package half as large again, its garbage is collected at once.
- **Network rights are checked by the core**, not by the package. Addresses that could be read in two ways are refused.
- **English is the key.** Texts are looked up by their English wording, in the page and in packages, so a missing translation shows English. Ids and keys are never translated.
- **The page** asks the browser, not the hub, to download packages. The hub checks the signature. That saves memory on the hub.

## Devices, names and rooms

As in Home Assistant, a package has devices and a device has values. The id of a value is `<package>.<key>` and never changes. The owner's own names, the room of a device and what the home page leaves out are kept beside it, in `set/<package>.look`: updates do not touch them, automations keep working, and they go when the package is removed.

`Core::finder` asks the home network (mDNS) for the services that packages name in their manifest, when somebody opens the Integrations page and at most once a minute. The core itself knows no brand. When the owner asks for it, `sweep()` also asks all 254 addresses, eight at a time, on a thread of its own.

`Core::updates` compares what is installed with the catalog every six hours. The owner updates one package or all of them, or skips a version. If the owner wants, the hub does it at three at night, but only with packages that came from Kopplo and that do not ask for more rights than before.

Several automations and programs may control the same value, and the last one wins. The hub tells on their cards who else does, and warns when two of them set a value to different things within a minute. What the owner does by hand is never a conflict.

## Questions to devices

`Lanes` holds the work for the network: one thing at a time for each device, three web requests and three with Modbus side by side, and orders before routine readings. A device that is slow or gone holds up nobody but itself. When too much waits, a reading is refused and the package tries again at its next round; there is extra room for orders.

`Journal` keeps what went wrong over a restart: the last 120 faults, the same one only counted, and for each package how many answers came in the last 24 hours and how long they took. It is shown under Settings, Log, and an AI can read it. It goes to the flash at most every ten minutes.

## Memory

An ESP32-P4 has two kinds: a small, fast one inside the chip and a large one beside it. Wi-Fi and the screen can only use the fast one, and when it is full the network falls silent. So the rule is: **everything goes to the large memory, unless hardware demands otherwise.** Only requests of up to 32 bytes may use the fast one. Settings, Resources shows both. A package never takes from the fast one: its limit, `memory_kb`, is a part of the large one.

## Energy

`energy.cpp` keeps nothing but the owner's choice of values. Until there is one, it looks for the keys that all integrations share: `solar_power`, `grid_power`, `bought_total`, `sold_total`, `battery_power` and so on, see [Write a package](packages.md). In its answers plus on the grid means buying and plus on the battery means discharging, whatever the device says. The days and months are those of the calendar, made from the history. The cost is that of each hour with the price of that hour, for the five weeks that hours are kept, and before that of each day with its mean price.

## History

Every ten seconds the core looks at all numbers and switches, at most 250. It keeps the mean, the least and the most of every five minutes for two days, of every hour for five weeks and of every day for about a year. An hour is made from its five minutes and a day from its hours. That takes about 22 KB of the external RAM for each value. For energy, gas and water it keeps what was used, also when the meter begins again from zero.

A thread of its own, less urgent than the core and the screen, writes hours and days to the flash (at most 2 MB, the oldest go first) and everything to the memory card. The core never waits for a card. Files are only added to: `KOPPLO/M/20261223.BIN` has the five minutes of one day, `H/` the hours, `D/2026.BIN` the days of a year, and `NAMES.TXT` says which value each number stands for. A record is `KH`, the number of values (16 bits), which period since 1970 (32 bits; for `D` a day at home), a CRC-32, and for each value its number (16 bits) and three floats, all little-endian. A reader skips what has no right checksum.

A card is tested before it is used. One that makes the hub restart is left alone until the owner asks for it again, and the hub erases a card only when the owner says so.

## What the limits do not cover

A single call into one of Lua's built-in functions cannot be interrupted in the middle. Pattern matching has its own limit, and the memory limit stops the rest in practice. If something still hangs, the watchdog restarts the hub after 20 seconds, and after three restarts packages stay off.

The web page uses plain http, like most devices on a home network. The password is stored as a slow hash (PBKDF2), but someone who can listen on your network could read it. Do not open the hub to the internet. As in Home Assistant, the first visitor on the home network chooses the password of a new hub, so do that right after installing. Before that, the Wi-Fi can only be changed over the hub's own setup network.
Package settings, including secrets, are stored unencrypted in the hub's flash: someone who holds the hub in their hands can read them.

## The hub's own screen

`components/kopplo_screen` draws it with LVGL for any size; `main/screen.cpp` is the board's side: picture, backlight and touch. A board without a screen leaves both out.

- The screen has its own thread. It asks the core with `Core::post()` at most once a second, gets one finished `ScreenData` with only what is on the page, or nothing when nothing has changed, and never waits. If the screen fails, the hub does everything else as usual.
- A task, such as adding an integration, is a panel over the page (`panels.cpp`, `tasks.cpp`, `rules.cpp`). It uses the same requests as the web page, given straight to `Api::handle()` on the core's thread with `on_screen` set. That flag stands in for a login and can never come from the network. Removing things, Wi-Fi and passwords ask for the hub's password first, which is then remembered for five minutes or until the clock shows. Packages written by an AI can only be approved on the web page.
- `Core::catalog` is the list of packages to add. It comes from the firmware and from the internet like on the web page, is read one package at a time, and its memory is given back when the page is left.
- When the finger lets go, `Glide` moves the page on by the clock, so the movement is the same however fast pictures are drawn. New values wait until the page stands still, at most ten seconds.
- While a page moves, every picture is begun at a refresh of the glass (`next_picture()`) and moves no further than can be drawn before the next one (`reach()`). So a very fast page is a little behind the finger, but does not jump.
- What has not changed is not drawn. When the clock shows, it asks every fifth second; when the screen is off, it only looks for a finger.
- Texts are written `t_("English")` in the code and are translated in `web/lang/*.json` with those of the web page.
- `python tools/build.py <board> -DKOPPLO_SCREEN_TEST=1` builds a firmware that scrolls by itself after 20 seconds and writes pictures per second and memory to the serial log. Build with `=0` afterwards.
