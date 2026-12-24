# ResRobot (all of Sweden)

**In Home Assistant:** [integration](https://github.com/hasl-sensor/integration), from the community  
**Compared with:** version 4.0.1 (`6cdfdb9`)  
**Tried on a real device:** not yet

## What you get

**You can read:** Stop, Next, leaves in (min), Next, leaves at, Next, line, Next, towards, Next, platform, Next, delay (min), Departure 2 to 4.

It only reads; nothing can be changed.

**An idea:** See on the wall when it is time to leave.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Make a free key at trafiklab.se: create a project and add *ResRobot v2.1*. The free level allows 30 000 questions a month, which is one every 90 seconds.

Write the name of the stop, and look at the value *Stop* afterwards to see that the right one was found.

## Compared with Home Assistant

The next departure with its delay and platform, and the three after it. Departures you cannot reach in time are left out. The community integration *HASL* uses the same service for whole journeys.
