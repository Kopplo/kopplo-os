**In Home Assistant:** [BTHome](https://www.home-assistant.io/integrations/bthome/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Other  
**Reached:** At home, changes come at once

## Supported devices

Thermometers, door, motion and water sensors and buttons that call out their values over Bluetooth.

## Prerequisites

1. Put the hub within some metres of the sensors. Farther away, an ESPHome device can read them and pass them on.
2. Let the sensor send once (press its button), so that it can be chosen from the list.
3. Xiaomi thermometers need the free ATC or pvvx software, because their own sends encrypted.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Battery** (%)
- **Temperature** (°C)
- **Humidity** (%)
- **Button**
- **Presses**
- **Light** (lx)
- **Rotation** (°)
- **Pressure** (hPa)
- **Voltage** (V)

**Binary sensors**

- **Window**: on when open

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

One package for what Home Assistant splits into *BTHome*, *Shelly* (BLU), *Ruuvi*, *Govee Bluetooth* and *SwitchBot Bluetooth*. The hub only listens and never connects, which spares the batteries. Devices that must be connected to, such as locks and curtains, and devices that encrypt what they send, are left out.
