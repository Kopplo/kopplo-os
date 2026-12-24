# HeishaMon (Panasonic Aquarea)

**In Home Assistant:** [heishamon-homeassistant](https://github.com/kamaradclimber/heishamon-homeassistant), from the community  
**Tried on a real device:** not yet

## Before you start

You need the HeishaMon board (open source) in the heat pump. Its page must be reachable without a password.

## Compared with Home Assistant

The community integration *HeishaMon* reads the same values through MQTT; here no MQTT broker is needed, the board is asked over the home network. The curves, zone 2 and the settings for the installer are left out: change them on the board's own page.
