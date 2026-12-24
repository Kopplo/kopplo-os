**In Home Assistant:** [Yeelight](https://www.home-assistant.io/integrations/yeelight/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Lights  
**Reached:** At home, read now and then

## Supported devices

Yeelight bulbs, strips and ceiling lights over the home network.

## Prerequisites

In the Yeelight app, open the light's settings and turn on *LAN Control*. Newer lights without that switch cannot be used.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Switches**

- **On**

**Numbers**

- **Brightness**: 1 to 100 %
- **Colour temperature**: 1700 to 6500 K

## Differences from Home Assistant

The same local protocol as Home Assistant's *Yeelight* integration, and like there the light tells changes by itself. Colours, flows and the night light are left out.
