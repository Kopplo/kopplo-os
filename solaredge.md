**In Home Assistant:** [SolarEdge](https://www.home-assistant.io/integrations/solaredge/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** Internet, read now and then

## Prerequisites

You need the site ID and an API key, from *Admin, Site access* on the monitoring site. The installer must sometimes switch it on.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Solar power** (W)
- **Power to the house** (W)
- **Power from the grid** (W)
- **Power from the battery** (W)
- **Battery** (%)
- **Solar energy today** (kWh)
- **Solar energy in total** (kWh). It counts up, for the use of a day or a month.

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

The same cloud service as Home Assistant's *SolarEdge* integration, which allows 300 questions a day. For values every few seconds, use *SunSpec*, which asks the inverter itself at home.
