**In Home Assistant:** [Deutscher Wetterdienst (DWD) Weather Warnings](https://www.home-assistant.io/integrations/dwd_weather_warnings/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Weather and air  
**Reached:** Internet, read now and then

## Prerequisites

Look up your warning cell in the list *Warncell-IDs* of the DWD. A town's number begins with 8, a district's with 1, a lake's with 2 and the coast's with 5.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Now: level**
- **Now: kind**
- **Now: event**
- **Now: headline**
- **Now: begins**
- **Now: ends**
- **Coming: level**
- **Coming: kind**
- **Coming: event**
- **Coming: headline**
- **Coming: begins**

**Binary sensors**

- **Now: warning**: on when it is not safe
- **Coming: warning**: on when it is not safe

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

The same values for one cell. Finding the cell from your place or its name, and the long texts, are left out.
