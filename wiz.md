**In Home Assistant:** [WiZ](https://www.home-assistant.io/integrations/wiz/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Lights  
**Reached:** At home, read now and then

## Supported devices

WiZ, Philips Smart LED and other Wi-Fi lights and plugs with WiZ.

## Prerequisites

In the WiZ app, turn on *Allow local communication* in the settings of the home. Give the light a fixed address in the router.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Wi-Fi signal** (dBm)
- **Power** (W)

**Switches**

- **On**

**Numbers**

- **Brightness**: 10 to 100 %
- **Colour temperature**: 2200 to 6500 K

## Differences from Home Assistant

The same local protocol as Home Assistant's *WiZ* integration. Colours and scenes are left out: choose them in the app.
