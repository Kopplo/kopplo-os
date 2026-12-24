**In Home Assistant:** [Watergate](https://www.home-assistant.io/integrations/watergate/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Water  
**Reached:** At home, read now and then

## Supported devices

Watergate Sonic water shut-off.

## Prerequisites

In the Watergate app, turn on the *local API* for the Sonic. Its address is shown there.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Valve**
- **Water in total** (m³)
- **Flow** (L/min)
- **Pressure** (bar)
- **Water temperature** (°C)

**Binary sensors**

- **Water runs**: on while it runs

**Switches**

- **Water on**

## Differences from Home Assistant

Home Assistant's *Watergate* is also told by the Sonic when something happens, and has the automatic shut-off with its limits, the buzzer and the battery. The automatic shut-off goes on working by itself; set it in the app.
