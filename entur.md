**In Home Assistant:** [Entur](https://www.home-assistant.io/integrations/entur_public_transport/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Travel  
**Reached:** Internet, read now and then

## Prerequisites

Nothing to sign up for. Write the name of the stop, and look at the value *Stop* afterwards to see that the right one was found. A number such as NSR:StopPlace:58381 from stoppested.entur.org also works.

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

The next departure with its delay and platform, and the three after it. Departures you cannot reach in time are left out. Home Assistant's *Entur* can also follow single platforms.
