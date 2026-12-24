**In Home Assistant:** [ha-senec-v3](https://github.com/marq24/ha-senec-v3), from the community  
**Compared with:** version 2026.12.0 (`6a6c549`)  
**Tried on a real device:** not yet  
**Category:** Solar and batteries  
**Reached:** At home, read now and then

## Supported devices

SENEC battery systems (V2.1, V3 and Home 4 with a local page).

## Prerequisites

Give the SENEC a fixed address in the router. Open that address in a browser: if a page with the power flow is shown, it works. The newest *Home.4* systems have no page and are not reached.

## Supported functionality

What you get depends on the model and on what you have set up. This comes from a test with an example.

**Sensors**

- **Battery** (%)
- **Battery power, plus is discharging** (W)
- **Power used at home** (W)
- **Solar power** (W)
- **Grid, plus is buying** (W)
- **Voltage of the battery** (V)
- **State**
- **Temperature of the battery** (°C)

This integration only reads. Nothing can be changed with it.

## Differences from Home Assistant

The *SENEC.Home* integration from the community reads several hundred values, and also through SENEC's web service. Here the ones you use every day.
