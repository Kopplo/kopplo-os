**In Home Assistant:** [Open-Meteo](https://www.home-assistant.io/integrations/open_meteo/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** yes  
**Category:** Weather and air  
**Reached:** Internet, read now and then

## Prerequisites

Nothing to do. The place comes from your home in the settings.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Outdoor temperature** (°C)
- **Wind speed** (m/s)
- **Weather**
- **Temperature forecast** (°C). It also holds the hours to come.
- **Solar radiation forecast** (W/m²). It also holds the hours to come.

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

The same service as Home Assistant's *Open-Meteo* integration, with the forecast hour by hour so that automations can look ahead. Free for homes, without an account.
