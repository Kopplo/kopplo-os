**In Home Assistant:** [PurpleAir](https://www.home-assistant.io/integrations/purpleair/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Weather and air  
**Reached:** At home, read now and then

## Supported devices

PurpleAir sensors on your own network.

## Prerequisites

The sensor must be on your own network. Give it a fixed address in the router.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Particles PM1** (µg/m³)
- **Particles PM2.5** (µg/m³)
- **Particles PM10** (µg/m³)
- **Air quality index (US)**
- **Temperature** (°C)
- **Humidity** (%)
- **Dew point** (°C)
- **Air pressure** (hPa)
- **Signal** (dBm)

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Home Assistant's *PurpleAir* asks PurpleAir's paid service about any sensor in the world. This one asks your own sensor directly, for free. The sensor's own warmth makes its temperature a few degrees too high.
