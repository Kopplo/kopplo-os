# Traccar

**In Home Assistant:** [Traccar Server](https://www.home-assistant.io/integrations/traccar_server/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet

## What you get

**You can read:** At home, Distance from home (km), Speed (km/h), In contact, Battery (%), Moving.

It only reads; nothing can be changed.

**An idea:** Charge until the car has what it needs, at the cheapest time.

The list comes from a test with an example. Yours may show more or less, depending on the model.

## Before you start

In Traccar: *Settings, Account*, make a token. Port 8082 is used unless you write another one. The hub keeps the distance, not the position.

## Compared with Home Assistant

Home Assistant's *Traccar Server* puts the trackers on a map, knows Traccar's own areas and tells events. Here is what an automation needs: at home or not, and how far away.
