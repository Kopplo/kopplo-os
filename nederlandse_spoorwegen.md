**In Home Assistant:** [Nederlandse Spoorwegen (NS)](https://www.home-assistant.io/integrations/nederlandse_spoorwegen/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Travel  
**Reached:** Internet, read now and then

## Prerequisites

Make a free account at apiportal.ns.nl and subscribe to *Ns-App*; copy the primary key. The code of each station, such as ASD for Amsterdam Centraal, is in the station list of ns.nl and Wikipedia.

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
- **Next, changes**
- **Next, arrives**

**Binary sensors**

- **The next train is cancelled**: on when something is wrong

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

The next departure with its delay and platform, and the three after it. Departures you cannot reach in time are left out. Home Assistant's *Nederlandse Spoorwegen* can also look at one fixed time and via a third station.
