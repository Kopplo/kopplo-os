**In Home Assistant:** [Awair](https://www.home-assistant.io/integrations/awair/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Air conditioning and indoor air  
**Reached:** At home, read now and then

## Supported devices

Awair Element, Omni, Mint, Glow C and 2nd Edition.

## Prerequisites

In the Awair app: the device, *Awair+*, *Awair APIs*, and turn on *Local API*.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Awair score** (%)
- **Temperature** (°C)
- **Humidity** (%)
- **Carbon dioxide** (ppm)
- **VOC** (ppb)
- **Particles PM2.5** (µg/m³)
- **Particles PM10, estimated** (µg/m³)
- **Dew point** (°C)

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Home Assistant's *Awair* can also ask Awair's cloud, which older models without the local interface need. Here only the local one is used.
