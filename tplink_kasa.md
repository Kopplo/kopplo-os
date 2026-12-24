**In Home Assistant:** [TP-Link Smart Home](https://www.home-assistant.io/integrations/tplink/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Plugs, sensors and bridges  
**Reached:** At home, read now and then

## Supported devices

TP-Link Kasa plugs, power strips and switches over the home network.

## Prerequisites

Set the plug up with the Kasa app. This is for plugs that answer on port 9999, such as HS100, HS110, HS300 and KP115 with older firmware.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Power** (W)
- **Energy** (kWh). It counts up, for the use of a day or a month.
- **Voltage** (V)
- **Current** (A)
- **Wi-Fi signal** (dBm)

**Switches**

- **On**

## Differences from Home Assistant

Home Assistant's *TP-Link Smart Home* integration also covers Tapo and newer Kasa devices, which need a TP-Link login and another protocol. This one covers the plugs with the open local protocol. Bulbs are left out.
