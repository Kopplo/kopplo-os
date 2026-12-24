**In Home Assistant:** [Traccar Server](https://www.home-assistant.io/integrations/traccar_server/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Cars and fuel  
**Reached:** At home, read now and then

## Supported devices

Trackers in cars, boats, trailers and pets through your own Traccar server.

## Prerequisites

In Traccar: *Settings, Account*, make a token. Port 8082 is used unless you write another one. The hub keeps the distance, not the position.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Distance from home** (km)
- **Speed** (km/h)
- **Battery** (%)

**Binary sensors**

- **At home**: on when at home
- **In contact**: on while connected
- **Moving**: on when something moves

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

Home Assistant's *Traccar Server* puts the trackers on a map, knows Traccar's own areas and tells events. Here is what an automation needs: at home or not, and how far away.
