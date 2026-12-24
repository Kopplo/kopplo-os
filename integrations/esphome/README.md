# ESPHome

**In Home Assistant:** [ESPHome](https://www.home-assistant.io/integrations/esphome/)  
**Tried on a real device:** not yet

## Before you start

1. The device needs `api:` in its YAML, with an encryption key. Copy the key.
2. A device can be connected to this hub and to Home Assistant at the same time.

## Compared with Home Assistant

The same native API as Home Assistant's *ESPHome* integration, encrypted, so devices that you already have work unchanged: sensors, switches, numbers, selects, buttons, lights and climate. Cameras, voice assistants, media players and updating the devices are left out. An ESPHome device can also pass on Bluetooth sensors that the hub is too far away from, as ordinary values.
