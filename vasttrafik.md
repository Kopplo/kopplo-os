**In Home Assistant:** [Västtrafik](https://www.home-assistant.io/integrations/vasttrafik/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Travel  
**Reached:** Internet, read now and then

## Prerequisites

1. Make a free account at developer.vasttrafik.se and create an application.
2. Subscribe to *Planera Resa v4*.
3. Copy the client ID and the client secret.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Stop**
- **Next, leaves in** (min)
- **Next, leaves at**
- **Next, line**
- **Next, towards**
- **Next, platform**
- **Next, delay** (min)
- **Departure 2 to 4**

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

The next departure with its delay and platform, and the three after it. Departures you cannot reach in time are left out. Home Assistant's *Västtrafik* is set up in a file; here there is a form.
