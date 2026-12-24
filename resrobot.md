**In Home Assistant:** [integration](https://github.com/hasl-sensor/integration), from the community  
**Compared with:** version 4.0.1 (`6cdfdb9`)  
**Tried on a real device:** not yet  
**Category:** Travel  
**Reached:** Internet, read now and then

## Prerequisites

Make a free key at trafiklab.se: create a project and add *ResRobot v2.1*. The free level allows 30 000 questions a month, which is one every 90 seconds.

Write the name of the stop, and look at the value *Stop* afterwards to see that the right one was found.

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

The next departure with its delay and platform, and the three after it. Departures you cannot reach in time are left out. The community integration *HASL* uses the same service for whole journeys.
