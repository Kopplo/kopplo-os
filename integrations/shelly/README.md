# Shelly

**In Home Assistant:** [Shelly](https://www.home-assistant.io/integrations/shelly/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** RGBW2

## What you get

**You can read:** Power (W), Energy (kWh), Power, phase A (W), Power 1 to 2 (W), Energy 1 to 2 (kWh), Temperature (°C).

**You can change:** Switch (on and off), Switch 1 to 2 (on and off).

**An idea:** Turn things on by time, price or another value.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

1. Usually the hub finds the devices by itself. Otherwise write their addresses, with commas between them.
2. A device with a password cannot be read yet.
3. Battery devices sleep and do not answer: let them call the integration *Webhook*, or use *Bluetooth* for Shelly BLU.

## Compared with Home Assistant

The same local interfaces as Home Assistant's *Shelly* integration, first generation (HTTP) and later ones (RPC). Home Assistant keeps a connection open and hears changes at once; this one asks at intervals. Covers show their position but are not moved from here. Colours, scripts, firmware updates and presses on buttons are left out.
