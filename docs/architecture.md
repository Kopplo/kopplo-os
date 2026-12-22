# How it works inside

- **One thread runs everything** in the core: packages, settings, the web interface. Others (web server, network) hand over work with `Core::post()`. No locks elsewhere, so no deadlocks.
- **Entities** live in memory, named `package.key`. They disappear with their package.
- **A package is one file**, `<id>.kpkg`: a line with the signature, then JSON with the manifest and the code. Installing writes a new file and renames it; the previous version stays beside it as `.prev`. A power cut leaves the old or the new version, never half of one.
- **Each package has its own Lua state.** Its memory comes from a limited pool in the external RAM. An instruction counter stops code that runs too long, also when it tries to catch the error.
- **Lua is compiled as C++**, so a Lua error is an exception and C++ objects are cleaned up. Changes to Lua itself are listed in `components/lua/README.md`.
- **Network rights are checked by the core**, not by the package. Addresses that could be read in two ways are refused.
- **English is the key.** Texts are looked up by their English wording, in the page and in packages, so a missing translation shows English. Ids and keys are never translated.
- **The page** asks the browser, not the hub, to download packages. The hub checks the signature. That saves memory on the hub.

## What the limits do not cover

A single call into one of Lua's built-in functions cannot be interrupted in the middle. Pattern matching has its own limit, and the memory limit stops the rest in practice. If something still hangs, the watchdog restarts the hub after 20 seconds, and after three restarts packages stay off.

The web page uses plain http, like most devices on a home network. The password is stored as a slow hash (PBKDF2), but someone who can listen on your network could read it. Do not open the hub to the internet. As in Home Assistant, the first visitor on the home network chooses the password of a new hub, so do that right after installing. Before that, the Wi-Fi can only be changed over the hub's own setup network.
Package settings, including secrets, are stored unencrypted in the hub's flash: someone who holds the hub in their hands can read them.
