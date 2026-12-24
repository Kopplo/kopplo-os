**In Home Assistant:** [SMLIGHT SLZB](https://www.home-assistant.io/integrations/smlight/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Network and computers  
**Reached:** At home, read now and then

## Supported devices

SMLIGHT SLZB Zigbee adapters.

## Prerequisites

Switch off "Disable web server when socket is connected" in the adapter, or it cannot be read while it is in use.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Temperature** (°C)
- **Temperature of the Zigbee chip** (°C)
- **Temperature of the second chip** (°C)
- **Memory used** (kB)
- **Storage used** (kB)
- **Running for** (h)
- **Connected to the program for** (h)

**Binary sensors**

- **Cable**: on while connected
- **Wi-Fi**: on while connected
- **VPN**: on while connected
- **Used by a program**: on while connected

**Buttons**

- **Restart**
- **Restart the Zigbee chip**

## Differences from Home Assistant

Temperatures, memory, connections and restarts. Updates and the lamps are left out. The Zigbee devices themselves come in with Zigbee2MQTT and the integration *MQTT*.
