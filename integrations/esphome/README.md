# ESPHome

**In Home Assistant:** [ESPHome](https://www.home-assistant.io/integrations/esphome/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Door, Supply temperature (°C), Outdoor (°C), State, Room temperature (°C).

**You can change:** Blind (Open, Close, Stop), Blind position (0 to 100 %), Fan (on and off), Fan speed (1 to 3), Lamp (on and off), Lamp brightness (1 to 100 %), Pump (on and off), Room set to (5 to 30 °C), Room mode (Off, Heat), Curve (-10 to 10), Program (Auto, Away), Restart (press).

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

1. The device needs `api:` in its YAML, with an encryption key. Copy the key.
2. A device can be connected to this hub and to Home Assistant at the same time.

## Compared with Home Assistant

The same native API as Home Assistant's *ESPHome* integration, encrypted, so devices that you already have work unchanged: sensors, switches, numbers, selects, buttons, lights and climate. Cameras, voice assistants, media players and updating the devices are left out. An ESPHome device can also pass on Bluetooth sensors that the hub is too far away from, as ordinary values.
