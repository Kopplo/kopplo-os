# Västtrafik

**In Home Assistant:** [Västtrafik](https://www.home-assistant.io/integrations/vasttrafik/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** Stop, Next, leaves in (min), Next, leaves at, Next, line, Next, towards, Next, platform, Next, delay (min), Departure 2 to 4.

It only reads; nothing can be changed.

**An idea:** See on the wall when it is time to leave.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

1. Make a free account at developer.vasttrafik.se and create an application.
2. Subscribe to *Planera Resa v4*.
3. Copy the client ID and the client secret.

## Compared with Home Assistant

The next departure with its delay and platform, and the three after it. Departures you cannot reach in time are left out. Home Assistant's *Västtrafik* is set up in a file; here there is a form.
