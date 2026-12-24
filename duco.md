**In Home Assistant:** [Duco](https://www.home-assistant.io/integrations/duco/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Ventilation  
**Reached:** At home, read now and then

## Supported devices

Duco ventilation boxes with a Connectivity board.

## Prerequisites

The box needs Duco's *Connectivity Board 2.0* and must be on the home network. No password is needed. The board counts how often it is written to and refuses after a few hundred times a day, so let automations change it only when needed.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Temperature** (°C)
- **Humidity** (%)
- **Air quality by humidity** (%)
- **Flow** (%)
- **Time left** (min)
- **Carbon dioxide** (ppm)
- **Air quality by CO2** (%)
- **Outdoor air** (°C)
- **Supply air** (°C)
- **Extract air** (°C)
- **Exhaust air** (°C)
- **Days left for the filter** (d)

**Selects**

- **Runs**: Automatic, Away, Low, Medium, High, Low for a while, Medium for a while, High for a while

## Differences from Home Assistant

The same local service as Home Assistant's *Duco*.
