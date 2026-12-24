# SMLIGHT SLZB

**In Home Assistant:** [SMLIGHT SLZB](https://www.home-assistant.io/integrations/smlight/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Temperature (°C), Temperature of the Zigbee chip (°C), Temperature of the second chip (°C), Memory used (kB), Storage used (kB), Running for (h), Connected to the program for (h), Cable, Wi-Fi, VPN, Used by a program.

**You can change:** Restart (press), Restart the Zigbee chip (press).

**An idea:** Get a message when something is down.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Switch off "Disable web server when socket is connected" in the adapter, or it cannot be read while it is in use.

## Compared with Home Assistant

Temperatures, memory, connections and restarts. Updates and the lamps are left out. The Zigbee devices themselves come in with Zigbee2MQTT and the integration *MQTT*.
