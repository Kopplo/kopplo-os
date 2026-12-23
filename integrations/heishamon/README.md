# HeishaMon (Panasonic Aquarea)

## Before you start

You need the HeishaMon board (open source) in the heat pump. Its page must be reachable without a password.

## Compared with Home Assistant

The community integration *HeishaMon* reads the same values through MQTT; here no MQTT broker is needed, the board is asked over the home network. The curves, zone 2 and the settings for the installer are left out: change them on the board's own page. This integration follows the published register list and is tested against a simulated device. It has not been tried on a real one yet: tell us how it went.
