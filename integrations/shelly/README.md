# Shelly

**In Home Assistant:** [Shelly](https://www.home-assistant.io/integrations/shelly/)  
**Tried on a real device:** RGBW2

## Before you start

1. Usually the hub finds the devices by itself. Otherwise write their addresses, with commas between them.
2. A device with a password cannot be read yet.
3. Battery devices sleep and do not answer: let them call the integration *Webhook*, or use *Bluetooth* for Shelly BLU.

## Compared with Home Assistant

The same local interfaces as Home Assistant's *Shelly* integration, first generation (HTTP) and later ones (RPC). Home Assistant keeps a connection open and hears changes at once; this one asks at intervals. Covers show their position but are not moved from here. Colours, scripts, firmware updates and presses on buttons are left out.
