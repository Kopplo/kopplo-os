**In Home Assistant:** [Netatmo](https://www.home-assistant.io/integrations/netatmo/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Weather and air  
**Reached:** Internet, read now and then

## Prerequisites

1. Sign in at dev.netatmo.com, choose *My apps* and *Create*.
2. Copy the client ID and the client secret.
3. On the same page, under *Token generator*, choose *read_station* and *read_homecoach*, press *Generate token*, and copy the **refresh token**.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Temperature** (°C)
- **Humidity** (%)
- **Carbon dioxide** (ppm)
- **Noise** (dB)
- **Air pressure** (hPa)
- **Battery** (%)
- **Wind** (km/h)
- **Gusts** (km/h)
- **Wind direction** (°)
- **Rain now** (mm)
- **Rain, last hour** (mm)
- **Rain today** (mm)

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Home Assistant's *Netatmo* also has the brand's thermostats, valves, cameras, blinds and the public weather map. Here only the weather stations and air monitors.
