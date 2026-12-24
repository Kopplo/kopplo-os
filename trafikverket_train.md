**In Home Assistant:** [Trafikverket Train](https://www.home-assistant.io/integrations/trafikverket_train/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Travel  
**Reached:** Internet, read now and then

## Prerequisites

Make a free key at data.trafikverket.se. Write the names of the stations as on the timetable, for example *Lund C* and *Göteborg C*.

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
- **What Trafikverket says**

**Binary sensors**

- **The next planned train is cancelled**: on when something is wrong

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

The next departure with its delay and platform, and the three after it. Departures you cannot reach in time are left out. The same source as Home Assistant's *Trafikverket Train*, with the track and three later trains as well.
