**In Home Assistant:** [Zeversolar](https://www.home-assistant.io/integrations/zeversolar/)  
**Compared with:** Home Assistant 2026.12.3  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Supported devices

Inverters from ZeverSolar with a built-in web page.

## Prerequisites

Give the inverter a fixed address in your router. It sleeps at night, and its values are then shown as unavailable.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Power** (W)
- **Energy today** (kWh)

**Binary sensors**

- **Fault**: on when something is wrong
- **Connected to ZeverCloud**: on while connected

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

The same values. Limiting the power is left out.
