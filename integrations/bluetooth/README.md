# Bluetooth

**In Home Assistant:** [BTHome](https://www.home-assistant.io/integrations/bthome/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Battery (%), Temperature (°C), Humidity (%), Button, Presses, Light (lx), Window, Rotation (°), Pressure (hPa), Voltage (V).

It only reads; nothing can be changed.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

1. Put the hub within some metres of the sensors. Farther away, an ESPHome device can read them and pass them on.
2. Let the sensor send once (press its button), so that it can be chosen from the list.
3. Xiaomi thermometers need the free ATC or pvvx software, because their own sends encrypted.

## Compared with Home Assistant

One package for what Home Assistant splits into *BTHome*, *Shelly* (BLU), *Ruuvi*, *Govee Bluetooth* and *SwitchBot Bluetooth*. The hub only listens and never connects, which spares the batteries. Devices that must be connected to, such as locks and curtains, and devices that encrypt what they send, are left out.
