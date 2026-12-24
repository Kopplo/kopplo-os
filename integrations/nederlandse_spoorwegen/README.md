# NS (Dutch railways)

**In Home Assistant:** [Nederlandse Spoorwegen (NS)](https://www.home-assistant.io/integrations/nederlandse_spoorwegen/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Stop, Next, leaves in (min), Next, leaves at, Next, line, Next, towards, Next, platform, Next, delay (min), Departure 2 to 4, The next train is cancelled, Next, changes, Next, arrives.

It only reads; nothing can be changed.

**An idea:** See on the wall when it is time to leave.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Make a free account at apiportal.ns.nl and subscribe to *Ns-App*; copy the primary key. The code of each station, such as ASD for Amsterdam Centraal, is in the station list of ns.nl and Wikipedia.

## Compared with Home Assistant

The next departure with its delay and platform, and the three after it. Departures you cannot reach in time are left out. Home Assistant's *Nederlandse Spoorwegen* can also look at one fixed time and via a third station.
