# How it works inside

- **One thread runs everything** in the core: packages, settings, the web interface. Others (web server, network) hand over work with `Core::post()`. No locks elsewhere, so no deadlocks.
- **Entities** live in memory, named `package.key`. They disappear with their package.
- **A package is one file**, `<id>.kpkg`: a line with the signature, then JSON with the manifest and the code. Installing writes a new file and renames it; the previous version stays beside it as `.prev`. A power cut leaves the old or the new version, never half of one.
- **Each package has its own Lua state.** Its memory comes from a limited pool in the external RAM. An instruction counter stops code that runs too long, also when it tries to catch the error.
- **Lua is compiled as C++**, so a Lua error is an exception and C++ objects are cleaned up. Changes to Lua itself are listed in `components/lua/README.md`.
- **Automations are data, not code.** The core looks at a trigger only when one of its values changes or a minute begins, so a hundred of them cost next to nothing. "Afterwards" is remembered in the flash: a power cut does not leave a heater on. One that runs more than 20 times in a minute is turned off.
- **The page asks for changes only.** `/api/live?<number>` gives the values that are newer than the number, about 70 bytes when nothing happened, every other second and only while somebody looks. The page and the package list are sent once and then answered with "not changed".
- **Lua gives memory back early.** After a run that made a package half as large again, its garbage is collected at once.
- **Network rights are checked by the core**, not by the package. Addresses that could be read in two ways are refused.
- **English is the key.** Texts are looked up by their English wording, in the page and in packages, so a missing translation shows English. Ids and keys are never translated.
- **The page** asks the browser, not the hub, to download packages. The hub checks the signature. That saves memory on the hub.

## What the limits do not cover

A single call into one of Lua's built-in functions cannot be interrupted in the middle. Pattern matching has its own limit, and the memory limit stops the rest in practice. If something still hangs, the watchdog restarts the hub after 20 seconds, and after three restarts packages stay off.

The web page uses plain http, like most devices on a home network. The password is stored as a slow hash (PBKDF2), but someone who can listen on your network could read it. Do not open the hub to the internet. As in Home Assistant, the first visitor on the home network chooses the password of a new hub, so do that right after installing. Before that, the Wi-Fi can only be changed over the hub's own setup network.
Package settings, including secrets, are stored unencrypted in the hub's flash: someone who holds the hub in their hands can read them.

## The hub's own screen

`components/kopplo_screen` draws it with LVGL for any size; `main/screen.cpp` is the board's side: picture, backlight and touch. A board without a screen leaves both out.

- The screen has its own thread. It asks the core with `Core::post()` at most once a second, gets one finished `ScreenData` with only what is on the page, or nothing when nothing has changed, and never waits. If the screen fails, the hub does everything else as usual.
- What has not changed is not drawn. When the clock shows, it asks every fifth second; when the screen is off, it only looks for a finger.
- Texts are written `t_("English")` in the code and are translated in `web/lang/*.json` with those of the web page.
- `python tools/build.py <board> -DKOPPLO_SCREEN_TEST=1` builds a firmware that scrolls by itself after 20 seconds and writes pictures per second and memory to the serial log. Build with `=0` afterwards.
