**In Home Assistant:** [ESPHome](https://www.home-assistant.io/integrations/esphome/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Other  
**Reached:** At home, read now and then

## Prerequisites

1. The device needs `api:` in its YAML, with an encryption key. Copy the key.
2. A device can be connected to this hub and to Home Assistant at the same time.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Supply temperature** (°C)
- **Outdoor** (°C)
- **State**
- **Room temperature** (°C)

**Binary sensors**

- **Door**: on when open

**Switches**

- **Fan**
- **Lamp**
- **Pump**

**Numbers**

- **Blind position**: 0 to 100 %
- **Fan speed**: 1 to 3
- **Lamp brightness**: 1 to 100 %
- **Room set to**: 5 to 30 °C
- **Curve**: -10 to 10

**Selects**

- **Blind**: Open, Close, Stop
- **Room mode**: Off, Heat
- **Program**: Auto, Away

**Buttons**

- **Restart**

## Differences from Home Assistant

The same native API as Home Assistant's *ESPHome* integration, encrypted, so devices that you already have work unchanged: sensors, switches, numbers, selects, buttons, lights and climate. Cameras, voice assistants, media players and updating the devices are left out. An ESPHome device can also pass on Bluetooth sensors that the hub is too far away from, as ordinary values.
