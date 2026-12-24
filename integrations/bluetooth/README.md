# Bluetooth

**In Home Assistant:** [BTHome](https://www.home-assistant.io/integrations/bthome/)  
**Tried on a real device:** not yet

## Before you start

1. Put the hub within some metres of the sensors. Farther away, an ESPHome device can read them and pass them on.
2. Let the sensor send once (press its button), so that it can be chosen from the list.
3. Xiaomi thermometers need the free ATC or pvvx software, because their own sends encrypted.

## Compared with Home Assistant

One package for what Home Assistant splits into *BTHome*, *Shelly* (BLU), *Ruuvi*, *Govee Bluetooth* and *SwitchBot Bluetooth*. The hub only listens and never connects, which spares the batteries. Devices that must be connected to, such as locks and curtains, and devices that encrypt what they send, are left out.
