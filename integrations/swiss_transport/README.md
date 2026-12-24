# Swiss public transport

**In Home Assistant:** [Swiss public transport](https://www.home-assistant.io/integrations/swiss_public_transport/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Stop, Next, leaves in (min), Next, leaves at, Next, line, Next, towards, Next, platform, Next, delay (min), Departure 2 to 4.

It only reads; nothing can be changed.

**An idea:** See on the wall when it is time to leave.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

Nothing to sign up for. Write the name of the stop as on the timetable. The service allows about a thousand questions a day, so keep the interval at 120 seconds or more if you use several.

## Compared with Home Assistant

The next departure with its delay and platform, and the three after it. Departures you cannot reach in time are left out. Home Assistant's *Swiss public transport* shows journeys from one stop to another; here it is the departures from one stop, with a filter for line and direction.
